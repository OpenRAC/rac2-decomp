#include "names.h"
/* Two bursts of particles, some moby and camera helpers, and the widgets that menus are made of. */
#include "common.h"
#include "structs/ui_pal.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"


/* ---- Bursts ---- */


/* ---- Mobys ---- */


/* The part of a moby's own data that its spinning squares need. */
typedef struct {
    u8 unk_00[0x10];
    /* 0x10 */ f32 origin[4];
    /* 0x20 */ f32 direction[4];
    u8 unk_30[0x10];
    /* 0x40 */ s32 is_active; /* (assumed) */
} BillboardVars;

extern void part_draw_spinning_billboard_pair(void *origin, void *direction, int colors, float scale);

/* Draws the spinning squares of a moby in state 2 or 3, when it has them. */
void moby_update_attached_effect_by_state_pal(Moby *moby)
{
    BillboardVars *vars = moby->pvars;
    unsigned int state = moby->state;

    if ((state - 2 < 2) && (vars->is_active != 0)) {
        part_draw_spinning_billboard_pair(vars->origin, vars->direction, 0, 1.0f);
    }
}


/* ---- Camera ---- */


/* What cam_set_mode_state is asked for. */
enum {
    CAMERA_RESETS = 0, /* it goes behind the hero at once */
    CAMERA_MODE_3 = 1,
    CAMERA_MODE_2 = 2,
    CAMERA_MODE_5 = 4
};


/* ---- Widgets ---- */


/* ---- Sprites: two more cells, and a shape of the image table ---- */


/* ---- Bars ---- */

/* ---- Icons: one more cell ---- */


