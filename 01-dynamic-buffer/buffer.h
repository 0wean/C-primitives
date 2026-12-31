#ifndef BUFFER_H
#define BUFFER_H
#include <stddef.h>

typedef struct {
  unsigned char *items;
  size_t count;
  size_t capacity;
} Buffer;

typedef enum {
  PASS = 0,
  ERR_ALLOC_FAILED,
  ERR_OVERFLOW_BUFFERSIZE,
  ERR_BUFFER_INVALID,
  ERR_INVALID_BUF_PTR,
} Status;

Status buffer_grow (Buffer *buf, size_t length);

Status buffer_append (Buffer *buf, const void *data, size_t length);

void buffer_clear(Buffer *buf);

void buffer_free (Buffer *buf);

void buffer_init (Buffer *buf);

#endif
