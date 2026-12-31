#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
#include "buffer_prac_gpt1.h"
#define BUFFER_INITIAL_CAPACITY 16

Status buffer_grow (Buffer *buf, size_t length) {
  if (SIZE_MAX - buf->count < length) {
    return ERR_OVERFLOW_BUFFERSIZE;
  }
  if (length == 0) {
    return PASS;
  }
  size_t capacity_cpy     = buf->capacity;
  unsigned char *temp_ptr = buf->items;

  while (capacity_cpy < buf->count + length) {
    if (capacity_cpy >= BUFFER_INITIAL_CAPACITY) {
      if (capacity_cpy > SIZE_MAX/2) { //Reasonable expectation for maximum memory for practical programs
	return ERR_OVERFLOW_BUFFERSIZE;
      }
      capacity_cpy *= 2;

    } else {
      capacity_cpy = BUFFER_INITIAL_CAPACITY;
      if (temp_ptr != NULL) {
	return ERR_INVALID_BUF_PTR;
      }
    }
  }
  if (capacity_cpy > buf->capacity) {
    temp_ptr = realloc(temp_ptr, capacity_cpy);
    if (temp_ptr == NULL) {
      return ERR_ALLOC_FAILED;
    }
    buf->capacity = capacity_cpy;
    buf->items    = temp_ptr;
  }
  return PASS;
}

Status buffer_append (Buffer *buf, const void *data, size_t length) {

  if (data == NULL) {
    if (length != 0) {
      return ERR_BUFFER_INVALID;
    }
  }
  if (length == 0) {
    return PASS;
  }
  
  Status status = buffer_grow(buf, length);
  if (status != PASS) {
    return status;
  }
  const unsigned char *char_data = data;
  memcpy(buf->items + buf->count, char_data, length);
  buf->count += length;
  return PASS;
}

void buffer_init (Buffer *buf) {
  buf->items = NULL;
  buf->capacity = 0;
  buf->count = 0;
  return;
}

 void buffer_clear (Buffer *buf) {
   buf->count = 0;
   return;
}

void buffer_free (Buffer *buf) {
  free(buf->items);
  buf->items = NULL;
  buf->count = 0;
  buf->capacity = 0;
  return;
}
