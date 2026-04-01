#include "buffer.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include <raylib.h>

void buf_init(Buffer *buf) {
    buf->data = malloc(sizeof(*buf->data) * BUFFER_DEFAULT_SIZE);
    buf->data_size = 0;
    buf->line_count = 0;
    
    buf->gap_start = 0;
    buf->gap_end = BUFFER_DEFAULT_SIZE;

    buf->capacity = BUFFER_DEFAULT_SIZE;

    buf->cursor = (Cursor) {0};
}

void buf_destroy(Buffer *buf) {
    free(buf->data);
    *buf = (Buffer) {0};
}

size_t buf_get_gap_size(Buffer buf) {
    return buf.gap_end - buf.gap_start;
}

void buf_move_cursor(Buffer *buf, size_t dest) {
    if (dest < 0 || dest > buf->data_size || dest == buf->gap_start) return;
    bool is_before = dest < buf->gap_start ? true : false;

    if (is_before) {
        // size_t i <=== unsigned int. i cannot be negative. so it doesn't stop.fsdfsdf
        for (int i = buf->gap_start - 1; i >= (int) dest; --i) {
            buf->data[--buf->gap_end] = buf->data[i];
            buf->data[i] = 0;
        }
        buf->gap_start = dest;
    } else {
        size_t amount = dest - buf->gap_start;
        for (size_t i = buf->gap_end; i < buf->gap_end + amount; ++i) {
            buf->data[buf->gap_start++] = buf->data[i];
            buf->data[i] = 0;
        }
        buf->gap_end += amount;
    }
}

void buf_resize(Buffer *buf) {
    size_t origin_cap = buf->capacity;
    size_t origin_end = buf->gap_end;
    
    buf->capacity = buf->data_size + BUFFER_DEFAULT_GAP_SIZE;
    buf->data = realloc(buf->data, buf->capacity);
    
    buf->gap_end = buf->capacity;
    for (size_t i = origin_cap - 1; i >= origin_end; --i) {
        buf->data[--buf->gap_end] = buf->data[i];
        buf->data[i] = 0;
    }
}

void buf_read_file(Buffer *buf, const char *file) {
}

void buf_insert(Buffer *buf, char c) {
    if (buf_get_gap_size(*buf) <= 0) buf_resize(buf);
    
    buf->data[buf->gap_start++] = c;
    buf->data_size += 1;
    // if (c == 'enter') buf->cursor.line += 1; buf->cursor.col = 0;
    buf->cursor.pos = buf->gap_start;
    buf->cursor.col += 1;
}

void buf_delete(Buffer *buf) {
    if (buf->gap_start <= 0) return;
    buf->data[--buf->gap_start] = 0;
    buf->data_size -= 1;
    buf->cursor.pos = buf->gap_start;
    buf->cursor.col -= 1;
}

void buf_draw(Buffer buf) {
    const int FONT_SIZE = 25;

    int col = 0;
    for (size_t i = 0; i < buf.data_size + buf_get_gap_size(buf); ++i) {
        if (i >= buf.gap_start && i < buf.gap_end) continue;
        char c = buf.data[i];
        col += 1;
        DrawTextCodepoint(GetFontDefault(), c, (Vector2) { col * FONT_SIZE, 0 }, FONT_SIZE, BLACK);
    }
}
