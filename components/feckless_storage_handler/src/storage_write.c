/*
 * storage_write.c -- see storage_write.h. Raw FatFs f_write from an
 * internal, DMA-capable buffer, under the storage_io lease, bypassing the
 * stdio write path that caps at ~0.70 MB/s. (u-feckless-0092)
 *
 * SPDX-License-Identifier: MIT
 */
#include "storage_write.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "esp_heap_caps.h"
#include "esp_log.h"
#include "ff.h"

#include "storage.h"      /* storage_of_path, storage_ff_drive, storage_mount_path */
#include "storage_io.h"   /* storage_io_acquire/release */

static const char *TAG = "tab5_io";

#define WBUF_BYTES   (64 * 1024)   /* 128 KB was no faster than 64 KB (probe) */
#define WBUF_SMALL   (16 * 1024)   /* fallback if 64 KB internal is not free */
#define WBUF_ALIGN   (64)          /* the P4's cache line wants 64/128; 64 is enough */

struct storage_writer {
    FIL                fil;
    uint8_t           *buf;
    size_t             bufsz;
    size_t             fill;        /* bytes in buf */
    uint64_t           buf_off;     /* file offset buf[0] maps to */
    uint64_t           fpos;        /* where the FatFs pointer is */
    uint64_t           end;         /* highest offset handed to us (logical size) */
    storage_io_class_t cls;
    bool               psram_buf;   /* buf is PSRAM (slower) -- logged once */
    bool               err;
};

/* "/sd/a/b" + drive 0 -> "0:/a/b". Pure; the one fiddly part. */
static bool ff_path(int drive, const char *mount, const char *vpath,
                    char *out, size_t outsz)
{
    const size_t mlen = mount ? strlen(mount) : 0;
    const char *sub = vpath;
    if (mlen && strncmp(vpath, mount, mlen) == 0) sub = vpath + mlen;   /* drop "/sd" */
    int k = (sub[0] == '/') ? snprintf(out, outsz, "%d:%s", drive, sub)
                            : snprintf(out, outsz, "%d:/%s", drive, sub);
    return k > 0 && (size_t)k < outsz;
}

/* Push the buffer to the card, seeking first only if the pointer moved. */
static bool sw_flush(storage_writer_t *w)
{
    if (!w->fill) return !w->err;
    bool ok = true;

    storage_io_acquire(w->cls);
    if (w->fpos != w->buf_off) {
        if (f_lseek(&w->fil, (FSIZE_t)w->buf_off) != FR_OK) ok = false;
        else w->fpos = w->buf_off;
    }
    if (ok) {
        UINT bw = 0;
        FRESULT r = f_write(&w->fil, w->buf, (UINT)w->fill, &bw);
        if (r != FR_OK || bw != w->fill) ok = false;
        else { w->fpos += w->fill; w->buf_off += w->fill; w->fill = 0; }
    }
    storage_io_release();

    if (!ok) w->err = true;
    return ok;
}

size_t storage_writer_pwrite(storage_writer_t *w, const void *data, size_t len, uint64_t off)
{
    if (!w || w->err || !data) return 0;
    const uint8_t *src = (const uint8_t *)data;
    size_t done = 0;

    /* A jump that is not the next byte flushes what is buffered first. */
    if (w->fill && off != w->buf_off + w->fill) { if (!sw_flush(w)) return 0; }
    if (!w->fill) w->buf_off = off;

    while (len) {
        const size_t space = w->bufsz - w->fill;
        const size_t n = len < space ? len : space;
        memcpy(w->buf + w->fill, src, n);
        w->fill += n; src += n; len -= n; done += n;
        if (w->fill == w->bufsz && !sw_flush(w)) break;
    }
    if (w->buf_off + w->fill > w->end) w->end = w->buf_off + w->fill;
    return done;
}

size_t storage_writer_write(storage_writer_t *w, const void *data, size_t len)
{
    if (!w || w->err) return 0;
    return storage_writer_pwrite(w, data, len, w->end);
}

uint64_t storage_writer_tell(const storage_writer_t *w) { return w ? w->end : 0; }

esp_err_t storage_writer_sync(storage_writer_t *w)
{
    if (!w) return ESP_FAIL;
    if (!sw_flush(w)) return ESP_FAIL;
    bool ok = true;
    storage_io_acquire(w->cls);
    if (f_sync(&w->fil) != FR_OK) ok = false;
    storage_io_release();
    return ok ? ESP_OK : ESP_FAIL;
}

esp_err_t storage_writer_close(storage_writer_t *w)
{
    if (!w) return ESP_OK;          /* nothing to close, as storage_io_close(NULL) */
    bool ok = !w->err;
    if (!sw_flush(w)) ok = false;
    storage_io_acquire(w->cls);
    if (f_sync(&w->fil) != FR_OK) ok = false;
    if (f_close(&w->fil) != FR_OK) ok = false;
    storage_io_release();
    heap_caps_free(w->buf);
    free(w);
    return ok ? ESP_OK : ESP_FAIL;
}

storage_writer_t *storage_writer_open(const char *path, const char *mode, storage_io_class_t cls)
{
    if (!path || !mode) return NULL;

    const storage_id_t id = storage_of_path(path);
    const int drive = storage_ff_drive(id);
    if (drive < 0) { ESP_LOGW(TAG, "storage_writer_open(%s): volume not mounted", path); return NULL; }

    BYTE fl;
    bool append = false;
    if      (!strcmp(mode, "wb"))  fl = FA_CREATE_ALWAYS | FA_WRITE;
    else if (!strcmp(mode, "ab")) { fl = FA_OPEN_ALWAYS   | FA_WRITE; append = true; }
    else if (!strcmp(mode, "r+b")) fl = FA_OPEN_EXISTING | FA_WRITE | FA_READ;
    else { ESP_LOGW(TAG, "storage_writer_open: bad mode '%s'", mode); return NULL; }

    storage_writer_t *w = calloc(1, sizeof(*w));
    if (!w) return NULL;

    /* An internal, DMA-capable buffer is the whole point; fall back a size,
     * then to PSRAM (still ~10x stdio) rather than failing the open. */
    w->bufsz = WBUF_BYTES;
    w->buf = heap_caps_aligned_alloc(WBUF_ALIGN, w->bufsz, MALLOC_CAP_INTERNAL | MALLOC_CAP_DMA | MALLOC_CAP_8BIT);
    if (!w->buf) {
        w->bufsz = WBUF_SMALL;
        w->buf = heap_caps_aligned_alloc(WBUF_ALIGN, w->bufsz, MALLOC_CAP_INTERNAL | MALLOC_CAP_DMA | MALLOC_CAP_8BIT);
    }
    if (!w->buf) {
        w->bufsz = WBUF_BYTES; w->psram_buf = true;
        w->buf = heap_caps_aligned_alloc(WBUF_ALIGN, w->bufsz, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        ESP_LOGW(TAG, "storage_writer_open(%s): no internal DMA buffer; PSRAM (slower)", path);
    }
    if (!w->buf) { free(w); return NULL; }

    /* The FatFs path ("N:" + the path under the mount) is sized to the path
     * itself, not a fixed cap -- FatFs sets no total-path maximum (it parses
     * one component at a time), so the longest path the caller can name is
     * the longest this opens. */
    const size_t ffp_cap = strlen(path) + 16;   /* drive digits + "N:/" + NUL */
    char *ffp = malloc(ffp_cap);
    if (!ffp) { heap_caps_free(w->buf); free(w); return NULL; }
    if (!ff_path(drive, storage_mount_path(id), path, ffp, ffp_cap)) {
        ESP_LOGW(TAG, "storage_writer_open(%s): path mapping failed", path);
        free(ffp); heap_caps_free(w->buf); free(w); return NULL;
    }

    storage_io_acquire(cls);
    FRESULT r = f_open(&w->fil, ffp, fl);
    if (r == FR_OK && append) w->end = (uint64_t)f_size(&w->fil);
    storage_io_release();
    if (r != FR_OK) {
        ESP_LOGW(TAG, "storage_writer_open: f_open(%s) = %d", ffp, r);
        free(ffp);
        heap_caps_free(w->buf);
        free(w);
        return NULL;
    }
    free(ffp);

    w->cls = cls;
    return w;
}
