#ifndef EDITOR_H
#define EDITOR_H

#include "buffer.h"

#define BUFFER_MAX_COUNT 256

typedef struct {
    Buffer buf[BUFFER_MAX_COUNT];
    size_t buf_count;

    Buffer *buf_current;
} Editor;

void editor_init(Editor *editor);
void editor_close(Editor *editor);

void editor_open_file(Editor *editor, const char *file);

#endif // EDITOR_H
