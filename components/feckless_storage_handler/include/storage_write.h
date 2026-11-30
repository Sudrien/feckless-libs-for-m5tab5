/*
 * storage_write.h -- fast writing to a mounted volume, bypassing stdio.
 *
 * WHY (u-feckless-0092)
 *
 * A standalone probe measured, on a Tab5, an 8 MB write to a 256 GB A2
 * card five ways:
 *
 *   raw f_write, PSRAM buffer        6.98 MB/s
 *   raw f_write, internal DMA        14.81 MB/s
 *   raw f_write, internal DMA 128 KB 14.98 MB/s
 *   stdio fwrite, internal-DMA setvbuf 0.70 MB/s
 *
 * The card does ~15 MB/s. stdio does 0.70 -- about 20x slower -- with the
 * same internal, DMA-capable buffer that storage_io_open() gives a reader.
 * newlib's buffered write path on this platform simply does not hand large
 * writes down to FatFs. So storage_io's setvbuf trick, which fixes reads,
 * does nothing for write throughput (and the download writer's long-standing
 * ~600 KB/s is exactly this 0.70). The fix is not a bigger buffer: it is to
 * stop going through stdio for bulk writes and call f_write directly, from
 * an internal DMA-capable buffer. This is the write-side counterpart to
 * storage_io's read side: same lease arbiter, same kind of buffer.
 *
 * WHEN TO USE IT
 *
 * For bulk sequential or stripe writes -- a download, a media copy, a
 * dictionary build, a tile cache. NOT for small or latency-insensitive
 * writes (settings, a waypoint, a log line): plain fopen() is fine there,
 * and a real-time trickle like the recorder's ~90 KB/s FLAC is already well
 * under the stdio ceiling.
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "esp_err.h"
#include "storage_io.h"   /* storage_io_class_t: the lease class */

#ifdef __cplusplus
extern "C" {
#endif

typedef struct storage_writer storage_writer_t;

/*
 * Open `path` (a VFS path, "/sd/..." or "/usb/...") for fast writing.
 *
 * mode: "wb" create/truncate, "ab" open-or-create for append, "r+b" open an
 * existing file for update at arbitrary offsets (the multi-connection
 * download's case). The volume must be mounted.
 *
 * `cls` is the lease class, taken around each flush exactly as
 * storage_io_fread() takes it around each read, so a background write yields
 * the card to playback between buffers. NULL on failure (no such volume, the
 * file could not be opened, or no internal DMA buffer was free).
 */
storage_writer_t *storage_writer_open(const char *path, const char *mode,
                                      storage_io_class_t cls);

/*
 * Append `len` bytes at the writer's current end. Returns bytes accepted
 * (== len, or less on a write error, after which the writer is in error and
 * further writes return 0). Buffered: the bytes may not reach the card until
 * a flush fills, a sync, or close.
 */
size_t storage_writer_write(storage_writer_t *w, const void *data, size_t len);

/*
 * Write `len` bytes at absolute offset `off`. Contiguous offsets extend the
 * current buffer (one seek per buffer, not per call); a jump flushes and
 * seeks. For the download writer's stripes. Returns bytes accepted.
 */
size_t storage_writer_pwrite(storage_writer_t *w, const void *data, size_t len,
                             uint64_t off);

/* Flush the buffer to the card and f_sync() -- a durable checkpoint, for a
 * writer that wants its resume point on the card. ESP_OK if it landed. */
esp_err_t storage_writer_sync(storage_writer_t *w);

/* Bytes handed to the writer so far (written + still buffered). */
uint64_t storage_writer_tell(const storage_writer_t *w);

/*
 * Flush, f_sync, f_close and free. ESP_OK only if every byte landed and the
 * close succeeded. The handle is gone either way; do not touch it after.
 */
esp_err_t storage_writer_close(storage_writer_t *w);

#ifdef __cplusplus
}
#endif
