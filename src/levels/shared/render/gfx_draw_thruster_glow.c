#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw18Vars {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ u8 pad_3C[0x1C];
    /* 0x58 */ s32 texture;
    /* 0x5C */ u8 pad_5C[0x4];
    /* 0x60 */ f32 angle_60;
    /* 0x64 */ f32 angle_64;
    /* 0x68 */ f32 angle_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ u8 pad_70[0x30];
    /* 0xA0 */ s32 timer;
} GfxDraw18Vars;

typedef int TI128 __attribute__((mode(TI)));

extern short g_thruster_glow_enabled;
extern void FastVecAdd(char *, char *, char *);
extern void vec_scale_to_length(char *, char *, float);
extern int fast_dec_word_timer(char *);
extern float FastAddRotations(float, float);
extern void gfx_l04_draw_billboard_sprite(char *, int, int, int, float, float, float, float);

/* Draws glowing sprites at the back of the object. Their colour changes while a timer runs. */
void gfx_draw_thruster_glow(Moby *object)
{
    GfxDraw18Vars *vars = object->pvars;
    TI128 offset;
    char *source;
    int color_a;
    int color_b;

    vars->angle_60 = FastAddRotations(vars->angle_60, 0.01f);
    vars->angle_64 = FastAddRotations(vars->angle_64, -0.007f);
    vars->angle_68 = FastAddRotations(vars->angle_68, 0.007f);
    vars->unk_6C = FastAddRotations(vars->unk_6C, vars->unk_38 * 0.02f);
    source = object->rot_rows[2];
    qcopy(&offset, source);
    color_a = 0;
    vec_scale_to_length((char *)&offset, (char *)&offset, 0.05f);
    color_b = 0;
    FastVecAdd((char *)&offset, object->position, (char *)&offset);
    if (g_thruster_glow_enabled != 0) {
        vars->timer = 7;
    } else {
        color_a = 0x0FC85A5A;
        color_b = 0x28FF3232;
    }
    if (fast_dec_word_timer(&vars->timer) == 0) {
        int step = vars->timer * 5;
        int low_bits = (0x6E - step) | 0x1E000000;

        color_a = ((step + 0x6E) << 16) | low_bits;
        color_b = ((step + 0x96) << 16) | low_bits;
    }
    gfx_l04_draw_billboard_sprite((char *)&offset, vars->texture, color_a, 1, 0.27f, 0.35f, vars->angle_60, 0.0f);
    gfx_l04_draw_billboard_sprite((char *)&offset, vars->texture, color_a, 1, 0.27f, 0.35f, vars->angle_64, 0.0f);
    gfx_l04_draw_billboard_sprite((char *)&offset, 0x36, color_b, 1, 0.22f, 0.35f, vars->angle_68, 0.0f);
}
