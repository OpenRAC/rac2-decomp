#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/museum.h"
#include "game/text.h"

extern char g_museum_entry_vec[];
extern char g_museum_exhibit_models[];
extern void level_forward_draw_args_pal(void *, unsigned int, int, int, int, int, int, int, int, int);
typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    float w;
} Vec6;

/* Draws the currently picked entry on the screen with a fixed color (PAL version). */
void museum_draw_selected_exhibit_entry_pal(Moby *obj) {
    MuseumVars *st = obj->pvars;
    Vec6 buf;
    int model;

    g_hero.move_lock_timer = 5;
    g_hero.item_use_locked = 1;
    buf = *(Vec6 *)g_museum_entry_vec;
    model = GetLocalizedString(*(int *)(g_museum_exhibit_models + st->unk_144 * 4));
    level_forward_draw_args_pal(&buf, 0x80F0F0F0, model, 1, 0, -1, 0, 0, 0, 0);
}
