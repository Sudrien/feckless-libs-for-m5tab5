/*
 * Host stand-in for feckless_storage_handler's storage_write.h, for
 * fetchtest (u-feckless-0092). The fake writer is a real host file with
 * offset tracking, so the resume/stripe checks exercise the same calls the
 * download writer now makes.
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"
#include "storage_io.h"

typedef struct storage_writer storage_writer_t;

storage_writer_t *storage_writer_open(const char *path, const char *mode, storage_io_class_t cls);
size_t storage_writer_write(storage_writer_t *w, const void *data, size_t len);
size_t storage_writer_pwrite(storage_writer_t *w, const void *data, size_t len, uint64_t off);
esp_err_t storage_writer_sync(storage_writer_t *w);
uint64_t storage_writer_tell(const storage_writer_t *w);
esp_err_t storage_writer_close(storage_writer_t *w);
