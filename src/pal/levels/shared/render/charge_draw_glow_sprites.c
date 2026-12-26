#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ChargeVars {
    /* 0x00 */ u8 pad_00[0x1A];
    /* 0x1A */ s16 alpha;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20;
} ChargeVars;

extern float IntToFloat(int);
extern int FloatToInt(float);
extern float FastSin(float);
extern float FastAddRotations(float, float);
extern int object_value_to_grade_pal(char *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void gfx_draw_billboard_quad(void *, int, unsigned int, int, float, float, float);
extern float g_charge_glow_size_start __attribute__((sda));
extern float g_charge_glow_size_end __attribute__((sda));
extern unsigned int g_charge_glow_color __attribute__((sda));
extern float g_charge_glow_offset_table[4][4] __attribute__((sda));
extern int g_weapon_slot __attribute__((nosda));
extern int g_item_ammo_counts[];

/* Draws the object's glow: the level at +0x1A of its state (out of 90) blends the size
   between two tuning values, four times it (at most 96) plus a pulse from the phase at
   +0x20 gives the alpha, and the phase advances by 8 degrees. As many of the four
   offset vectors as the ammo of the item selected by D_0018B068 (capped by the grade from
   func_PAL_L00_00415648) are transformed by the object, and each draws two sprites.
   The global loads pass the float phase store only under -fstrict-aliasing, and
   D_0018B068, far from $gp, is split into %hi/%lo by nosda as retail does. */
void charge_draw_glow_sprites_pal(Moby *object)
{
    float position[4] __attribute__((aligned(16)));
    ChargeVars *state = object->pvars;
    float fraction, size;
    int alpha, count, grade_limit, i;
    unsigned int color;
    fraction = IntToFloat(state->alpha);
    fraction /= IntToFloat(75);
    if (fraction > 1.0f) fraction = 1.0f;
    size = g_charge_glow_size_start + (g_charge_glow_size_end - g_charge_glow_size_start) * fraction;
    alpha = state->alpha << 2;
    if (alpha >= 97) alpha = 96;
    alpha = (unsigned int)(FloatToInt(FastSin(state->unk_20) * 32.0f) + alpha) << 24;
    *(float *)((char *)state + 0x20) = FastAddRotations(state->unk_20, 0.139626354f);
    color = alpha | g_charge_glow_color;
    count = g_item_ammo_counts[g_weapon_slot];
    grade_limit = object_value_to_grade_pal(object);
    if (grade_limit < count) count = grade_limit;
    for (i = 0; i < count; i++) {
        matrix_mul_vec3(position, g_charge_glow_offset_table[i], object->rot_rows);
        FastVecAdd(position, object->position, position);
        gfx_draw_billboard_quad(position, 11, color, 1, size, 0.0f, 0.0f);
        gfx_draw_billboard_quad(position, 11, 0x80808080, 1, size * 0.3f, 0.0f, 0.0f);
    }
}
