#ifndef BUFFER_H
#define BUFFER_H

#include <stddef.h>
#include "cursor.h"

#define BUFFER_DEFAULT_SIZE 256
#define BUFFER_DEFAULT_GAP_SIZE 32

typedef struct {
    char *data;
    size_t data_size;
    size_t line_count;
    
    size_t gap_start;
    size_t gap_end;

    size_t capacity;
    Cursor cursor;
} Buffer;

void buf_init(Buffer *buf);
void buf_destroy(Buffer *buf);

size_t buf_get_gap_size(Buffer buf);
void buf_move_cursor(Buffer *buf, size_t dest);
void buf_resize(Buffer *buf);
void buf_read_file(Buffer *buf, const char *file);

void buf_insert(Buffer *buf, char c);
void buf_delete(Buffer *buf);

void buf_draw(Buffer buf);

#endif // BUFFER_H
