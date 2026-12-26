#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"

extern char g_museum_entry_vec[];
extern char g_museum_exhibit_models[];
extern int func_2FB3C8(int);
extern void func_3132D8(void *, unsigned int, int, int, int, int, int, int, int, int);
typedef struct {
    float x;
    float y;
    float z;
    float u;
    float model_handle;
    float w;
} Vec6;

/* Draws the currently picked entry on the screen with a fixed color. */
void museum_draw_selected_exhibit_entry_us2(char *selector) {
    char *st = *(char **)(selector + 0x68);
    Vec6 buf;
    int model_handle;

    g_hero.move_lock_timer = 5;
    g_hero.item_use_locked = 1;
    buf = *(Vec6 *)g_museum_entry_vec;
    model_handle = func_2FB3C8(*(int *)(g_museum_exhibit_models + *(int *)(st + 0x144) * 4));
    func_3132D8(&buf, 0x80F0F0F0, model_handle, 1, 0, -1, 0, 0, 0, 0);
}

