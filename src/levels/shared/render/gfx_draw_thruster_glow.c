#include "common.h"
#include "structs/moby.h"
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
    char *vars = object->pvars;
    TI128 offset;
    char *source;
    int color_a;
    int color_b;

    *(float *)(vars + 0x60) = FastAddRotations(*(float *)(vars + 0x60), 0.01f);
    *(float *)(vars + 0x64) = FastAddRotations(*(float *)(vars + 0x64), -0.007f);
    *(float *)(vars + 0x68) = FastAddRotations(*(float *)(vars + 0x68), 0.007f);
    *(float *)(vars + 0x6C) = FastAddRotations(*(float *)(vars + 0x6C), *(float *)(vars + 0x38) * 0.02f);
    source = object->rot_rows[2];
    qcopy(&offset, source);
    color_a = 0;
    vec_scale_to_length((char *)&offset, (char *)&offset, 0.05f);
    color_b = 0;
    FastVecAdd((char *)&offset, object->position, (char *)&offset);
    if (g_thruster_glow_enabled != 0) {
        *(int *)(vars + 0xA0) = 7;
    } else {
        color_a = 0x0FC85A5A;
        color_b = 0x28FF3232;
    }
    if (fast_dec_word_timer(vars + 0xA0) == 0) {
        int step = *(int *)(vars + 0xA0) * 5;
        int low_bits = (0x6E - step) | 0x1E000000;

        color_a = ((step + 0x6E) << 16) | low_bits;
        color_b = ((step + 0x96) << 16) | low_bits;
    }
    gfx_l04_draw_billboard_sprite((char *)&offset, *(int *)(vars + 0x58), color_a, 1, 0.27f, 0.35f, *(float *)(vars + 0x60), 0.0f);
    gfx_l04_draw_billboard_sprite((char *)&offset, *(int *)(vars + 0x58), color_a, 1, 0.27f, 0.35f, *(float *)(vars + 0x64), 0.0f);
    gfx_l04_draw_billboard_sprite((char *)&offset, 0x36, color_b, 1, 0.22f, 0.35f, *(float *)(vars + 0x68), 0.0f);
}
