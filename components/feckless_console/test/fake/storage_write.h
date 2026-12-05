/* Host test stand-in for feckless_storage_handler's storage_write.h: the
 * writer ymodem.c calls, on stdio (fakewriter.c). */
#pragma once
#include <stddef.h>
#include "esp_err.h"
typedef enum { STORAGE_IO_PLAYBACK, STORAGE_IO_PREFETCH, STORAGE_IO_BACKGROUND } storage_io_class_t;
typedef struct storage_writer storage_writer_t;
storage_writer_t *storage_writer_open(const char *path, const char *mode, storage_io_class_t cls);
size_t storage_writer_write(storage_writer_t *w, const void *data, size_t len);
esp_err_t storage_writer_close(storage_writer_t *w);
