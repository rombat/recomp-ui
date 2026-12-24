/* A host resets the keys by deleting keybinds.ini, then opens the launcher again in
 * the same process: the defaults must come back, not the keys still in memory. */
#undef NDEBUG
#include "keybinds.h"

#include <assert.h>
#include <stdio.h>

enum { BUTTON_A = 0 };

int main(int argc, char **argv) {
    assert(argc == 2);
    remove(argv[1]);
    recompui_keybinds_init_path(argv[1]);
    const SDL_Scancode initial = recompui_keybinds_default_button(1, BUTTON_A);
    recompui_keybinds_set_button(1, BUTTON_A, SDL_SCANCODE_Q);
    recompui_keybinds_save();
    recompui_keybinds_init_path(argv[1]);
    assert(recompui_keybinds_get_button(1, BUTTON_A) == SDL_SCANCODE_Q);

    remove(argv[1]);
    recompui_keybinds_init_path(argv[1]);
    assert(recompui_keybinds_get_button(1, BUTTON_A) == initial);
    recompui_keybinds_init_path(argv[1]); /* and the file it wrote says the same */
    assert(recompui_keybinds_get_button(1, BUTTON_A) == initial);
    remove(argv[1]);
    puts("PASS: deleting keybinds.ini resets the keys");
    return 0;
}
