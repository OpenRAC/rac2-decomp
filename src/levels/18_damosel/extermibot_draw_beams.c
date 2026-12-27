#include "common.h"
#include "structs/moby.h"
#include "pvars/extermibot.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"


extern void gfx_draw_lightning_ribbon_l18(void *, int, int, int, int, float, float);
/* EE register-bank argument order is unchanged by the FP interleaving. */

/* Draws the crackling lightning on both sides of the Extermibot beam, with extra branches when the beam is strong, plus glows at both ends. */
void extermibot_draw_beams(Moby *obj) {
    WobbleCurve control __attribute__((aligned(16)));
    float branch[6][4] __attribute__((aligned(16)));
    ExtermibotVars *vars = obj->pvars;
    float width  =  0.02f;
    int active  =  (u16)(vars->cable_phase - 2) < 3;
    int strong  =  (u16)(vars->cable_phase - 2) < 2;
    int count;
    float (*path)[4];
    int life;
    float size, speed, scale, half;
    if (active) width  =  0.08f;
    count  =  active ? 12 : 8;
    path  =  __builtin_alloca(count * 16);
    life  =  strong ? math_random_int_range(48, 128) : math_random_int_range(48, 80);
    size  =  strong ? math_random_float_range(0.02f, 0.12f) : math_random_float_range(0.02f, 0.07f);
    speed  =  strong ? math_random_float_range(2.0f, 6.0f) : math_random_float_range(2.0f, 3.0f);
    curve_build_jittered_points_alt(path, count, &vars->beams[0], width);
    gfx_draw_lightning_ribbon_l18(path, count, life, 0x60FFFFFF, 0x30FF0000, size, speed);
    if ((unsigned)((u16)vars->cable_phase - 2) < 2) {
        qcopy(control.start, path[math_random_int_range(count - 6, count - 3)]);
        qcopy(control.end, path[count - 2]);
        vec_add_random_offset(control.end, 1.0f);
        vec_random_direction(control.bend[0], 1.0f, 2.0f);
        vec_random_direction(control.bend[1], 1.0f, 2.0f);
        life = math_random_int_range(48, 96);
        size = math_random_float_range(0.02f, 0.08f);
        speed = math_random_float_range(2.0f, 3.0f);
        curve_build_jittered_points_alt(branch, 6, &control, 0.05f);
        gfx_draw_lightning_ribbon_l18(branch, 6, life, 0x60FF3030, 0x30FF0000, size, speed);
    }
    life  =  strong ? math_random_int_range(48, 128) : math_random_int_range(48, 80);
    size  =  strong ? math_random_float_range(0.02f, 0.12f) : math_random_float_range(0.02f, 0.07f);
    speed  =  strong ? math_random_float_range(2.0f, 6.0f) : math_random_float_range(2.0f, 3.0f);
    curve_build_jittered_points_alt(path, count, &vars->beams[1], width);
    gfx_draw_lightning_ribbon_l18(path, count, life, 0x60FFFFFF, 0x30FF0000, size, speed);
    if ((unsigned)((u16)vars->cable_phase - 2) < 2) {
        qcopy(control.start, path[math_random_int_range(count - 6, count - 3)]);
        qcopy(control.end, path[count - 2]);
        vec_add_random_offset(control.end, 1.0f);
        vec_random_direction(control.bend[0], 1.0f, 2.0f);
        vec_random_direction(control.bend[1], 1.0f, 2.0f);
        life = math_random_int_range(48, 96);
        size = math_random_float_range(0.02f, 0.08f);
        speed = math_random_float_range(2.0f, 3.0f);
        curve_build_jittered_points_alt(branch, 6, &control, 0.05f);
        gfx_draw_lightning_ribbon_l18(branch, 6, life, 0x60FF3030, 0x30FF0000, size, speed);
    }
    scale  =  vars->cable_progress * 2.0f + 1.0f;
    moby_transform_joint_to_world(vars->child_7C8, 0, control.start);
    moby_transform_joint_to_world(vars->child_7C8, 1, control.end);
    half = scale * 0.5f;
    {
        int glowLife = math_random_int_range(80, 96);
        float angle = math_random_angle();
        gfx_draw_aimed_effect_packet(control.start, 0x807070, half, glowLife, angle, 49, 2);
    }
    scale = scale * 0.7f;
    {
        int glowLife = math_random_int_range(8, 22);
        float angle = math_random_angle();
        gfx_draw_aimed_effect_packet(control.start, 0x802020, scale, glowLife, angle, 11, 2);
    }
    {
        int glowLife = math_random_int_range(80, 96);
        float angle = math_random_angle();
        gfx_draw_aimed_effect_packet(control.end, 0x807070, half, glowLife, angle, 49, 2);
    }
    {
        int glowLife = math_random_int_range(8, 22);
        float angle = math_random_angle();
        gfx_draw_aimed_effect_packet(control.end, 0x802020, scale, glowLife, angle, 11, 2);
    }
}
