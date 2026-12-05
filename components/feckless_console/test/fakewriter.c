/* fakewriter.c -- storage_writer_* on stdio, and storage_of_path() on
 * two made-up mounts, for the host test.
 *
 * SPDX-License-Identifier: MIT
 */
#include <stdio.h>
#include <string.h>
#include "storage.h"
#include "storage_write.h"

storage_writer_t *storage_writer_open(const char *path, const char *mode, storage_io_class_t cls)
{
    (void)cls;
    return (storage_writer_t *)fopen(path, mode);
}

size_t storage_writer_write(storage_writer_t *w, const void *data, size_t len)
{
    return fwrite(data, 1, len, (FILE *)w);
}

esp_err_t storage_writer_close(storage_writer_t *w)
{
    if (!w) return ESP_OK;
    return fclose((FILE *)w) == 0 ? ESP_OK : ESP_FAIL;
}

storage_id_t storage_of_path(const char *path)
{
    static const char *const m[] = { "/sd", "/usb" };
    for (int i = 0; i < 2; i++) {
        size_t n = strlen(m[i]);
        if (!strncmp(path, m[i], n) && (path[n] == '\0' || path[n] == '/')) return (storage_id_t)i;
    }
    return STORAGE_COUNT;
}
