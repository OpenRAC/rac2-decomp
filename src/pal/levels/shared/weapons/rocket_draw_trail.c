#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/world_quad.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/render.h"


/* The parts of a moby that TranslateObjectAndView reads. */

/* The hero fields TranslateObjectAndView reads; ground is the moby the hero stands on. */


#ifndef RAC2_T_CAMERAPOSITION
#define RAC2_T_CAMERAPOSITION
/* The level's camera at g_camera_l00_state (its address differs per level); only its
   position at +0x140 is read here. */
#endif


#ifndef RAC2_T_BLOCK_F043C77A5
#define RAC2_T_BLOCK_F043C77A5
#endif

#ifndef RAC2_T_LOC_F043C77A5
#define RAC2_T_LOC_F043C77A5
#endif


/* shared native body of family 5a97ab89858c */
/* shared native body of family 9a8a2404 */
extern unsigned char *level_get_slot_body(int id, int index);


extern int *level_get_slot_header(int id, int index);


extern void rocket_draw_ribbon_strip(void *self, int flags, int mode);


#ifndef RAC2_T_ENTRY_262570
#define RAC2_T_ENTRY_262570
#endif

/* Draws the guided rocket's trail ribbon in colors that depend on whether the weapon is upgraded
   (probably what the flag at +4 of its record means); when it is, also draws a flickering
   two-layer ribbon. Removes the rocket if its trail data is gone. */
void rocket_draw_trail_pal(void *moby)
{
    Moby *self = moby;
    unsigned char *vars;
    int trail_data;
    int color;
    int alpha;
    int points;
    float flicker;
    unsigned int inner_color;
    unsigned int outer_color;

    vars = self->pvars;
    trail_data = level_get_slot_body(*(int *)(vars + 0x50), *(int *)(vars + 0x3C));
    if (trail_data == 0) {
        effect_slot_free(*(int *)(vars + 0x6C));
        DeleteMoby(self);
    } else {
        if (g_weapon_l00_table[g_item_slot_to_record[ITEM_CHOPPER]].level != 0) {
            color = 0x802080;
            if (*(int *)(vars + 0x68) != 0)
                color = 0x802020;
            alpha = 0x7F;
        } else {
            color = 0x202080;
            alpha = 0x50;
        }
        rocket_draw_ribbon_strip(self, color, alpha);
        if (g_weapon_l00_table[g_item_slot_to_record[ITEM_CHOPPER]].level == 0)
            return;
        points = trail_data + level_get_slot_header(*(int *)(vars + 0x50), *(int *)(vars + 0x3C))[2];
        flicker = math_random_float_range(0.5f, 1.0f);
        inner_color = (unsigned int)FloatToInt(flicker * 127.0f) << 24;
        outer_color = (unsigned int)FloatToInt(flicker * 48.0f) << 24;
        DrawTwoLayerPolylineRibbon(*(int *)((char *)points + *(int *)(vars + 0x30) * 4),
                          0x17, 0xE, 0x7,
                          0xFF5050 | inner_color, 0xFF1010 | outer_color,
                          0.0f, 3.0f, 0.0f);
    }
}
