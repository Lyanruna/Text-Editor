#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>

#include "editor.h"

typedef struct {
    Editor *editor;
} Input;

void input_handle_key(Input *input, int key);

#endif // INPUT_H
