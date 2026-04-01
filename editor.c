#include "editor.h"

void editor_init(Editor *editor) {
    editor->buf[editor->buf_count++] = (Buffer) {0};
    editor->buf_current = &editor->buf[0];

    buf_init(editor->buf_current);
}

void editor_close(Editor *editor) {
    for (int i = 0; i < editor->buf_count; ++i) {
        buf_destroy(&editor->buf[i]);
    }
}

void editor_open_file(Editor *editor, const char *file) {
    if (editor->buf_count >= BUFFER_MAX_COUNT) return;
    editor->buf[editor->buf_count++] = (Buffer) {
    };
}
