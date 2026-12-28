#include "common.h"
#include "moby_classes.h"
#include "units.h"
#include "enums/level.h"
#include "structs/collision.h"
#include "pvars/museum_exhibit_selector.h"
#include "pvars/museum_trigger.h"
#include "structs/music.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/museum_info.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "structs/pad.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/animation.h"
#include "game/camera.h"
#include "game/text.h"
#include "game/save.h"
#include "pvars/bomb_glove_shot.h"

extern void level_forward_draw_args_kr(void *box, int style, int text, int mode, int center, int length, int single, int first, void *second, void *third);

extern char g_museum_entry_vec[];
extern char g_museum_exhibit_models[];

typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    float w;
} Vec6;

/* Draws the currently picked entry on the screen with a fixed color. */
void museum_draw_selected_exhibit_entry_kr(Moby *obj) {
    MuseumExhibitSelectorVars *vars = obj->pvars;
    Vec6 buf;
    int model;

    g_hero.move_lock_timer = 5;
    g_hero.item_use_locked = 1;
    buf = *(Vec6 *)g_museum_entry_vec;
    model = GetLocalizedString(*(int *)(g_museum_exhibit_models + vars->slot * 4));
    level_forward_draw_args_kr(&buf, 0x80F0F0F0, model, 1, 0, -1, 0, 0, 0, 0);
}
