#include "raylib.h"
#include "interface.h"
#include "state.h"
#include <stdlib.h>

int main() {
    interface_init();

    State state = state_create();
    KeyState keys = malloc(sizeof(*keys));

    while (!WindowShouldClose()) {
        //reading the states of the keys
        keys->up = IsKeyDown(KEY_UP);
        keys->down = IsKeyDown(KEY_DOWN);
        keys->left = IsKeyDown(KEY_LEFT);
        keys->right = IsKeyDown(KEY_RIGHT);
        keys->enter = IsKeyPressed(KEY_ENTER);
        keys->p = IsKeyPressed(KEY_P);
        keys->n = IsKeyPressed(KEY_N);

        state_update(state, keys);
        interface_draw_frame(state);
    }

    free(keys);
    state_destroy(state);
    interface_close();
    return 0;
}
