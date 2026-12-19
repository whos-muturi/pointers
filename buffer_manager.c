/*
 * buffer_manager.c - a simple growable (and shrinkable) byte buffer.
 *
 * Build:  gcc -Wall -Wextra -o buffer_manager buffer_manager.c
 * Run:    ./buffer_manager
 */

#include <stdio.h>
#include <stdlib.h>

#define MIN_CAPACITY 4 /* the buffer never shrinks below this */

/* The buffer keeps track of three things:
 *   data     - pointer to the memory we allocated
 *   length   - how many bytes are really stored
 *   capacity - how many bytes we have room for */
typedef struct {
  unsigned char *data;
  int length;
  int capacity;
} Buffer;

/* 1. Create a buffer with an initial capacity.
 *    Returns a pointer to the new buffer, or NULL if something failed. */
Buffer *buffer_create(int capacity) {
  Buffer *buf;

  if (capacity < 1) {
    return NULL;
  }

  buf = malloc(sizeof(Buffer));
  if (buf == NULL) {
    return NULL;
  }

  buf->data = malloc(capacity);
  if (buf->data == NULL) {
    free(buf); /* don't leak the struct if the data failed */
    return NULL;
  }

  buf->length = 0;
  buf->capacity = capacity;
  return buf;
}

/* 2 + 3. Append one byte. If the buffer is full, double its capacity.
 *        Returns 0 on success, -1 on failure. */
int buffer_append(Buffer *buf, unsigned char value) {
  if (buf == NULL) {
    return -1;
  }

  if (buf->length == buf->capacity) {
    int new_capacity = buf->capacity * 2;

    /* Save the result in a temporary pointer first. If realloc fails
     * it returns NULL, and we must not lose the old pointer. */
    unsigned char *temp = realloc(buf->data, new_capacity);
    if (temp == NULL) {
      return -1; /* old data is still valid */
    }

    buf->data = temp;
    buf->capacity = new_capacity;
  }

  buf->data[buf->length] = value;
  buf->length++;
  return 0;
}

/* 4. Remove the last byte. The removed value is sent back through 'removed'.
 *    If the buffer is mostly empty afterwards, shrink it (stretch goal).
 *    Returns 0 on success, -1 if the buffer is empty. */
int buffer_remove_last(Buffer *buf, unsigned char *removed) {
  if (buf == NULL || buf->length == 0) {
    return -1;
  }

  buf->length--;
  if (removed != NULL) {
    *removed = buf->data[buf->length];
  }

  /* Automatic shrink: if only a quarter is used, halve the capacity. */
  if (buf->capacity > MIN_CAPACITY && buf->length <= buf->capacity / 4) {
    int new_capacity = buf->capacity / 2;
    unsigned char *temp = realloc(buf->data, new_capacity);

    if (temp != NULL) { /* if shrinking fails, just keep going */
      buf->data = temp;
      buf->capacity = new_capacity;
    }
  }

  return 0;
}

/* 5. Read the byte at 'position'. The value is sent back through 'value'.
 *    Returns 0 on success, -1 if the position is outside the data. */
int buffer_get(Buffer *buf, int position, unsigned char *value) {
  if (buf == NULL || value == NULL) {
    return -1;
  }
  if (position < 0 || position >= buf->length) {
    return -1;
  }

  *value = buf->data[position];
  return 0;
}

/* 6. Change the byte at 'position'.
 *    Returns 0 on success, -1 if the position is outside the data. */
int buffer_set(Buffer *buf, int position, unsigned char value) {
  if (buf == NULL) {
    return -1;
  }
  if (position < 0 || position >= buf->length) {
    return -1;
  }

  buf->data[position] = value;
  return 0;
}

/* 7. Clear the buffer. The memory is kept, but the length goes back to 0. */
void buffer_clear(Buffer *buf) {
  if (buf != NULL) {
    buf->length = 0;
  }
}

/* 8. Destroy the buffer and free all its memory.
 *    We take a pointer to the caller's pointer (Buffer **) so we can set the
 *    caller's pointer to NULL afterwards. That prevents a dangling pointer. */
void buffer_destroy(Buffer **buf) {
  if (buf == NULL || *buf == NULL) {
    return;
  }

  free((*buf)->data); /* free the bytes first... */
  free(*buf);         /* ...then the struct that pointed to them */
  *buf = NULL;
}

/* Helper: show the buffer's contents and state. */
void buffer_print(Buffer *buf) {
  int i;

  printf("length=%d capacity=%d data=[", buf->length, buf->capacity);
  for (i = 0; i < buf->length; i++) {
    printf("%d", buf->data[i]);
    if (i < buf->length - 1) {
      printf(", ");
    }
  }
  printf("]\n");
}

int main(void) {
  Buffer *buf;
  unsigned char value;
  int i;

  /* Create a small buffer so we can watch it grow. */
  buf = buffer_create(2);
  if (buf == NULL) {
    printf("Could not create buffer.\n");
    return 1;
  }
  printf("Created:\n  ");
  buffer_print(buf);

  /* Append 9 bytes: capacity grows 2 -> 4 -> 8 -> 16 */
  printf("\nAppending 10, 20, ... 90:\n");
  for (i = 1; i <= 9; i++) {
    if (buffer_append(buf, i * 10) != 0) {
      printf("Append failed.\n");
      buffer_destroy(&buf);
      return 1;
    }
    printf("  ");
    buffer_print(buf);
  }

  /* Read and modify by position. */
  printf("\nReading and modifying:\n");
  if (buffer_get(buf, 3, &value) == 0) {
    printf("  Byte at position 3 is %d\n", value);
  }
  buffer_set(buf, 3, 255);
  buffer_get(buf, 3, &value);
  printf("  After set, byte at position 3 is %d\n", value);

  /* Out-of-range access is rejected safely. */
  if (buffer_get(buf, 50, &value) != 0) {
    printf("  Position 50 rejected (outside the buffer)\n");
  }

  /* Remove bytes from the end: watch the capacity shrink. */
  printf("\nRemoving bytes from the end:\n");
  while (buf->length > 1) {
    buffer_remove_last(buf, &value);
    printf("  removed %d -> ", value);
    buffer_print(buf);
  }

  /* Clear, then destroy. */
  printf("\nClearing:\n  ");
  buffer_clear(buf);
  buffer_print(buf);

  buffer_destroy(&buf);
  if (buf == NULL) {
    printf("\nBuffer destroyed, pointer is now NULL.\n");
  }

  return 0;
}
