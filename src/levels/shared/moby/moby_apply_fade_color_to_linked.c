#include "common.h"
#include "structs/particle.h"
#include "pvars/spark_burst2.h"
#include "pvars/triggered_effect.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"

extern void part_spawn_scaled_bolts(struct Moby *moby, int multiplier, float height);


/* Applies the fade size and colour of a linked object to the object it follows. */
void moby_apply_fade_color_to_linked(Moby *moby)
{
    SparkBurst2Vars *vars = moby->pvars;
    char *linked;
    char *linked2;
    char *linked3;
    char *linked4;
    float scale;
    s32 color;

    linked = vars->linked;
    *(u16 *)(linked + 0x34) &= 0xFFFE;
    *(u8 *)(((char *)vars->linked) + 0x31) = 1;
    linked2 = vars->linked;
    *(s32 *)(linked2 + 0x98) = *(s32 *)(*(s32 *)(linked2 + 0x24) + 0x10);
    linked3 = vars->linked;
    euler_rotation_basis(linked3 + 0xC0, linked3 + 0xF0);
    linked4 = vars->linked;
    scale = vars->fade;
    FastVecScale(linked4 + 0xE0, linked4 + 0xE0, scale);
    scale = vars->fade;
    color = FastTweenColor(0x800000FF, *(s32 *)&vars->color_red, scale);
    set_moby_color(vars->linked, color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF);
    refresh_moby_spatial_bounds_from_basis(vars->linked);
}

extern char g_camera_l04_position[];
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Emits paired particles with opposite spin and randomized velocities. */
void part_l04_spawn_spinning_pairs(float *pos, int count) {
    float velocity[4], origin[4], direction[4], axis[4], offset[4];
    float size, angle;
    int i;
    int sign;
    Particle *particle;
    FastVecSub(direction, (float *)g_camera_l04_position, pos);
    vec_scale_to_length((char *)offset, (char *)direction, 0.3f);
    direction[2] = 0;
    axis[0] = 0;
    axis[1] = 0;
    axis[2] = 1.0f;
    axis[3] = 1.0f;
    for (i = 0; i < count; i++) {
        size = math_random_float_range(0.5f, 2.0f);
        sign = math_random_int_below(2);
        if (!sign) sign--;
        angle = math_random_float_range(-1.0471977f, 1.0471977f);
        math_apply_axis_rotation_to_quat(velocity, direction, axis, angle);
        vec_scale_to_length((char *)velocity, (char *)velocity, math_random_float_range(0.05f, 3.0f) * 0.0166666675f);
        velocity[2] = math_random_float_range(1.0f, 5.0f) * 0.0166666675f;
        FastVecAdd(origin, pos, offset);
        pos[0] += math_random_signed_float_range(0, 0.15f);
        pos[1] += math_random_signed_float_range(0, 0.15f);
        pos[2] += math_random_signed_float_range(0, 0.15f);
        particle = part_spawn_ground_effect(origin, 60, size * 0.1f, size, 0x7F207F7F, 0, sign, velocity, 0.002f, 0);
        if (particle) particle->draw_range = FloatToInt(4.0f) + 0x70;
        particle = part_spawn_ground_effect(origin, 60, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0.002f, 0);
        if (particle) particle->draw_range = FloatToInt(4.0f) + 0x70;
    }
}

/* Smooth step: eases a value from 0 to 1 (3x^2 - 2x^3). */
/* evaluates the ordered scalar cubic value squared times negative two times value plus three */
f32 math_smooth_step(f32 value) {
    f32 squared = value * value;
    value = value * -2.0f;
    value = value + 3.0f;
    return squared * value;
}


extern void debris_spawn_ring(char *a0, int a1, float f12, float f13, float f14, float f15);


/* Waits for a trigger, then plays a short effect sequence once it has fired. */
void triggered_effect_update(Moby *moby)
{
    TriggeredEffectVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0) != 0 && vars->stays_on == 0)
            moby_set_state(moby, 2, -1);
        moby->hit_slot = 0xFF;
        break;
    case 2:
        part_spawn_scaled_bolts(moby, 1, 0.0f);
        PlayMobySound(0, 0, moby);
        debris_spawn_ring(moby, 0x1E, 0.4f, 4.4f, 1.0f, 0.083333333f);
        DeleteMoby(moby);
        break;
    }
}

/* rac1-decomp src/game/stub.c: func_001E97C8 */
/* Takes an argument (callers pass one, e.g. r1_func_001EC210) and ignores
   it -- the unused parameter costs no codegen, still 0/8. */
int stub_l04_return_zero(void *unused) {
    return 0;
}

extern s32 g_moby_definition_table __attribute__((sda));

extern s32 g_moby_l04_pool __attribute__((sda));

/* Tells whether the object linked to this one is in state 2 or 3. */
int moby_is_linked_in_state_two_or_three(u8 *moby)
{
    s32 entryAddr = (*(s16 *)(moby + 0x84) << 5) + g_moby_definition_table;
    u8 *linked = (u8 *)(g_moby_l04_pool + (*(s32 *)(*(s32 *)(entryAddr + 0x1C) + 0x60) << 8));
    return (u32)(*(u8 *)(linked + 0x20) - 2) < 2;
}

/* Empty handler that does nothing. */
void moby_l04_empty_handler(void)
{
}

/* Empty handler that does nothing. */
void moby_l04_empty_handler_2(void)
{
}

/* Empty handler that does nothing. */
void moby_l04_empty_handler_3(void)
{
}

/* Empty handler that does nothing. */
void moby_l04_empty_handler_4(void)
{
}

/* Empty handler that does nothing. */
void moby_l04_empty_handler_5(void)
{
}
