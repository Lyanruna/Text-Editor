#include "input.h"

#include <stdio.h>

#include <raylib.h>

void input_handle_key(Input *input, int key) {
    Buffer *buf = input->editor->buf_current;

    if (key >= KEY_APOSTROPHE && key <= KEY_GRAVE) {
        buf_insert(buf, (char) key);
    } else if (key == KEY_BACKSPACE) {
        buf_delete(buf);
    } else if (key == KEY_LEFT) {
        buf_move_cursor(buf, buf->gap_start - 1);
    } else if (key == KEY_RIGHT) {
        buf_move_cursor(buf, buf->gap_start + 1);
    }
}
