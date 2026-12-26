#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/world_quad.h"
#include "structs/vector.h"
#include "enums/item_id.h"


/* The parts of a moby that func_L00_004208C8 reads. */

/* The hero fields func_L00_004208C8 reads; ground is the moby the hero stands on. */


#ifndef RAC2_T_CAMERAPOSITION
#define RAC2_T_CAMERAPOSITION
/* The level's camera at D_L00_001B8C80 (its address differs per level); only its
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
/* func_L00_0041B1B8 is in L00_0041ABB8-trail-g8.c. */

/* func_L00_0041B840 is in L00_0041ABB8-ring-g8.c. */

/* func_L00_0041BCC8 is in L00_0041ABB8-beam-g8.c. */

extern unsigned char *level_get_slot_body(int id, int index);

extern void table_clear_entry_flag(int index);

extern void DeleteMoby(void *object);

extern int *level_get_slot_header(int id, int index);

extern float math_random_float_range(float a, float b);

extern int FloatToInt(float value);

extern void DrawTwoLayerPolylineRibbon(int a0, int a1, int a2, int a3, int a4, int a5,
                              float f12, float f13, float f14);

extern void rocket_draw_ribbon_strip(void *self, int flags, int mode);

extern u8 g_item_slot_to_record[];

extern WeaponRow g_weapon_l00_table[];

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
        table_clear_entry_flag(*(int *)(vars + 0x6C));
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


/* func_L00_0041EB38 is in L00_0041ABB8-shot-g8.c. */

/* func_L00_0041EE58 is in L00_0041ABB8-homing.c. */


/* func_L00_0041FC20 is defined in L00_0041FC20.c. */


extern float math_random_float_range(float a, float b);


extern int FloatToInt(float a);


/* func_L00_00420C38 is built from L00_0041ABB8-anim-g8.c. */

/* func_L00_00422268 is in L00_0041ABB8-g8.c. */
