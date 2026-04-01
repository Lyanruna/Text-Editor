#include <stdio.h>
#include <stdbool.h>

#include <raylib.h>

#include "editor.h"
#include "input.h"

typedef struct {
    int cmd_key;
    int key;
} Command;

Command quit_cmd = {
    .cmd_key = KEY_LEFT_CONTROL,
    .key = KEY_Q,
};

bool cmd_pressed(Command cmd) {
    if (IsKeyDown(cmd.cmd_key) && IsKeyPressed(cmd.key)) return true;
    return false;
}

static Editor editor;
static Input input = {
    .editor = &editor,
};

int main() {
    editor_init(&editor);
    InitWindow(800, 600, "Text Editor");

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        int key = GetKeyPressed();
        if (key != 0) {
            input_handle_key(&input, key);
        }

        buf_draw(*editor.buf_current);

        EndDrawing();
    }

    CloseWindow();
    editor_close(&editor);
    return 0;
}
