/*
 * Effects of level 5: a burst of four groups of points, rings of glows, a ring of sparkles and an explosion. The
 * functions stay together because they are one compiled object.
 */
#include "structs/camera_view.h"
#include "structs/explosion.h"
#include "structs/glow_rings.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "structs/world_quad.h"
#include "vector_math.h"

typedef int Quad __attribute__((mode(TI)));

extern int func_001163B0(void); /* rand */
extern int func_332AB8(int below); /* math_random_int_below (assumed) */
extern int math_fast_float_d(void *timer); /* FastDecTimer for a 32-bit timer */
extern void moby_mark_spawned(void *moby); /* deletes it (assumed) */
extern void func_002A10E8(void *moby); /* called after a moby has moved; what it does is not known */

/* ---- Burst of points ---- */

#define GROUP_COUNT 4
#define POINT_COUNT 137

/* One set for each slot. */
extern float g_emitter_vertex_offsets[][GROUP_COUNT][POINT_COUNT][4];
extern float g_emitter_vertex_speeds[][GROUP_COUNT][POINT_COUNT];
extern float g_emitter_group_positions[][GROUP_COUNT][4];
extern int g_emitter_group_timers[][GROUP_COUNT];
extern int g_emitter_group_alphas[][GROUP_COUNT];
extern int g_emitter_group_fade_rates[][GROUP_COUNT];
extern float g_glow_effect_scales[] __attribute__((sda));
extern float g_glow_effect_sizes[] __attribute__((sda));
extern float g_glow_effect_angles_a[] __attribute__((sda));
extern float g_glow_effect_angles_b[] __attribute__((sda));
extern int g_glow_effect_alphas[] __attribute__((sda));
extern int g_glow_effect_timers[] __attribute__((sda));
extern int g_glow_effect_blends[] __attribute__((sda));

/* Starts the burst of a moby, whose own data begins with its slot: four groups of points, each up to a quarter unit
   off the moby on each axis, and one glow. */
void part_reset_emitter_slot_effect(Moby *moby)
{
    s32 *slot = moby->pvars;
    f32 *position = moby->position;
    int i, j;
    float *group_position;

    for (i = 0; i < GROUP_COUNT; i++) {
        for (j = 0; j < POINT_COUNT; j++) {
            float speed = math_random_float_range(0.5f, 4.0f);

            vec_clear_128(g_emitter_vertex_offsets[*slot][i][j]);
            g_emitter_vertex_speeds[*slot][i][j] = speed;
        }
        qcopy_nc(g_emitter_group_positions[*slot][i], position);
        g_emitter_group_timers[*slot][i] = 6;
        g_emitter_group_alphas[*slot][i] = func_001163B0() % 128 + 128;
        g_emitter_group_fade_rates[*slot][i] = func_001163B0() % 2 + 6;
        /* KEPT: the offsets by hand; indexes compile to another order. */
        {
            float jitter = math_random_float_range(0.0f, 0.5f) + -0.25f;
            int offset = i * 16 + *slot * 64;

            group_position = (float *)((char *)g_emitter_group_positions + offset);
            group_position[0] += jitter;
        }
        {
            float jitter = math_random_float_range(0.0f, 0.5f) + -0.25f;
            int offset = i * 16 + *slot * 64;

            group_position = (float *)((char *)g_emitter_group_positions + offset);
            group_position[1] += jitter;
        }
        {
            float jitter = math_random_float_range(0.0f, 0.5f) + -0.25f;
            int offset = i * 16 + *slot * 64;

            group_position = (float *)((char *)g_emitter_group_positions + offset);
            group_position[2] += jitter;
        }
    }
    g_glow_effect_scales[*slot] = 0.01f;
    g_glow_effect_alphas[*slot] = 128;
    g_glow_effect_sizes[*slot] = 0.1f;
    g_glow_effect_timers[*slot] = 6;
    g_glow_effect_blends[*slot] = 128;
    g_glow_effect_angles_a[*slot] = 0.0f;
    g_glow_effect_angles_b[*slot] = 0.0f;
}

/* Gives a quad its default corners, a square of 2 by 2 around its middle, and its clamp and filter settings. */
void gfx_init_beam_packet(WorldQuad *quad)
{
    quad->clamp = 0;
    quad->corners[0][2] = -1.0f;
    quad->corners[1][2] = 1.0f;
    quad->corners[2][2] = -1.0f;
    quad->corners[3][2] = 1.0f;
    quad->corners[0][1] = -1.0f;
    quad->corners[2][1] = 1.0f;
    quad->corners[3][1] = 1.0f;
    *(int *)&quad->corners[0][0] = 0;
    *(int *)&quad->corners[1][0] = 0;
    *(int *)&quad->corners[2][0] = 0;
    *(int *)&quad->corners[3][0] = 0;
    quad->corners[0][3] = 1.0f;
    quad->corners[1][3] = 1.0f;
    quad->corners[2][3] = 1.0f;
    quad->tex1 = TEX1_SMOOTH;
    quad->corners[1][1] = -1.0f;
    quad->corners[3][3] = 1.0f;
}

/* ---- Mobys of the level ---- */

/* A ball in space, in which mobys of a challenge appear. */
typedef struct {
    /* 0x00 */ f32 radius;
    /* 0x04 */ u8 unk_04[0x2C];
    /* 0x30 */ f32 center[4];
    /* 0x40 */ u8 unk_40[0x40];
} SpawnArea;

/* The parts of a ship's own data that this file reads. */
typedef struct {
    /* 0x000 */ u8 unk_000[0x40];
    /* 0x040 */ Moby *parts_40[4]; /* mobys that move with it, 0: none; the same for the other parts */
    /* 0x050 */ Moby *part_50;
    /* 0x054 */ u8 unk_054[0x58];
    /* 0x0AC */ Moby *part_AC;
    /* 0x0B0 */ u8 unk_0B0[0xD0];
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 unk_184[0x34];
    /* 0x1B8 */ s32 unk_1B8;
    /* 0x1BC */ u8 unk_1BC[4];
    /* 0x1C0 */ s32 unk_1C0;
    /* 0x1C4 */ s32 unk_1C4;
    /* 0x1C8 */ s32 unk_1C8; /* 120: maybe frames */
    /* 0x1CC */ u8 unk_1CC[0x24];
    /* 0x1F0 */ Moby *parts_1F0[7];
    /* 0x20C */ u8 unk_20C[0x68];
    /* 0x274 */ Moby *parts_274[2];
} ShipVars;

extern SpawnArea *g_feltzin_enemy_table __attribute__((sda));
extern int g_feltzin_challenge_state[]; /* the first one is the number of the area */
extern char *moby_get_motion_data(void *moby);
extern void moby_init_spawned_sub_object(void *moby, int);

/* Starts a moby at a random place in the area of the current challenge, very small at first. */
void moby_init_effect_from_table(Moby *moby)
{
    ShipVars *vars = moby->pvars;
    SpawnArea *area;
    float distance, yaw, pitch;

    moby->state = 1;
    moby->flags = moby->flags | 0x100;
    *(int *)(moby_get_motion_data(moby) + 0x148) = 1;
    moby_init_spawned_sub_object(moby, 1);
    area = g_feltzin_enemy_table + g_feltzin_challenge_state[0];
    vars->unk_1C8 = 120;
    vars->unk_1C0 = -1;
    vars->unk_1C4 = -1;
    vars->unk_180 = 1.0f;
    distance = math_random_float_range(0.0f, area->radius);
    yaw = math_random_angle();
    pitch = math_random_angle();
    vec_build_spherical_offset(moby->position, distance, yaw, pitch);
    FastVecAdd(moby->position, area->center, moby->position);
    vars->unk_1B8 = 0;
    moby->scale = 0.02f;
}

extern void equipment_copy_owner_transform(void *owner, void *part);
extern void moby_copy_transform(void *owner, void *part);

/* Moves the fifteen parts of a moby along with it, those that are there. */
void moby_sync_equipment_parts(Moby *moby)
{
    ShipVars *vars;

    vars = moby->pvars;
    if (vars->parts_40[0] != 0) {
        equipment_copy_owner_transform(moby, vars->parts_40[0]);
        func_002A10E8(vars->parts_40[0]);
    }
    if (vars->parts_40[1] != 0) {
        equipment_copy_owner_transform(moby, vars->parts_40[1]);
        func_002A10E8(vars->parts_40[1]);
    }
    if (vars->parts_40[2] != 0) {
        equipment_copy_owner_transform(moby, vars->parts_40[2]);
        func_002A10E8(vars->parts_40[2]);
    }
    if (vars->parts_40[3] != 0) {
        equipment_copy_owner_transform(moby, vars->parts_40[3]);
        func_002A10E8(vars->parts_40[3]);
    }
    if (vars->part_50 != 0) {
        moby_copy_transform(moby, vars->part_50);
        func_002A10E8(vars->part_50);
    }
    if (vars->part_AC != 0) {
        equipment_copy_owner_transform(moby, vars->part_AC);
        func_002A10E8(vars->part_AC);
    }
    if (vars->parts_1F0[0] != 0) {
        equipment_copy_owner_transform(moby, vars->parts_1F0[0]);
        func_002A10E8(vars->parts_1F0[0]);
    }
    if (vars->parts_1F0[1] != 0) {
        equipment_copy_owner_transform(moby, vars->parts_1F0[1]);
        func_002A10E8(vars->parts_1F0[1]);
    }
    if (vars->parts_1F0[2] != 0) {
        equipment_copy_owner_transform(moby, vars->parts_1F0[2]);
        func_002A10E8(vars->parts_1F0[2]);
    }
    if (vars->parts_1F0[3] != 0) {
        equipment_copy_owner_transform(moby, vars->parts_1F0[3]);
        func_002A10E8(vars->parts_1F0[3]);
    }
    if (vars->parts_1F0[4] != 0) {
        equipment_copy_owner_transform(moby, vars->parts_1F0[4]);
        func_002A10E8(vars->parts_1F0[4]);
    }
    if (vars->parts_1F0[5] != 0) {
        equipment_copy_owner_transform(moby, vars->parts_1F0[5]);
        func_002A10E8(vars->parts_1F0[5]);
    }
    if (vars->parts_1F0[6] != 0) {
        equipment_copy_owner_transform(moby, vars->parts_1F0[6]);
        func_002A10E8(vars->parts_1F0[6]);
    }
    if (vars->parts_274[0] != 0) {
        equipment_copy_owner_transform(moby, vars->parts_274[0]);
        func_002A10E8(vars->parts_274[0]);
    }
    if (vars->parts_274[1] != 0) {
        equipment_copy_owner_transform(moby, vars->parts_274[1]);
        func_002A10E8(vars->parts_274[1]);
    }
}

/* Does nothing. */
void stub_l05_empty(void)
{
    char unused[0x20]; /* KEPT: it takes room on the stack */
}

/* ---- Glow rings and ring of sparkles ---- */

/* Sets up the four glows of a moby at random angles; the two in the middle are bigger. */
void glow_l05_ring_init_state(Moby *moby)
{
    GlowRings *rings = moby->pvars;
    f32 *spin = (f32 *)rings;
    s32 *timer;
    int i;
    int j;
    int value;

    for (i = GLOW_RING_COUNT - 1; i >= 0; i--) {
        *spin++ = (float)func_332AB8(255);
    }
    rings->spin_speed[0] = -1.0f;
    rings->spin_speed[1] = -2.25f;
    rings->spin_speed[2] = 1.25f;
    rings->spin_speed[3] = 2.5f;
    j = GLOW_RING_COUNT - 1;
    timer = &rings->timer[GLOW_RING_COUNT - 1];
    value = GLOW_RING_PERIOD;
    for (; j >= 0; j--) {
        *timer = value;
        timer--;
        value -= 64;
    }
    rings->size[0] = 3.0f;
    rings->size[1] = 3.7f;
    rings->size[3] = 3.0f;
    rings->size[2] = 3.7f;
}

/* Sets up the four glows of a moby at random angles; the two in the middle are bigger. */
void glow_l05_ring_init_state_2(Moby *moby)
{
    GlowRings *rings = moby->pvars;
    f32 *spin = (f32 *)rings;
    s32 *timer;
    int i;
    int j;
    int value;

    for (i = GLOW_RING_COUNT - 1; i >= 0; i--) {
        *spin++ = (float)func_332AB8(255);
    }
    rings->spin_speed[0] = -1.0f;
    rings->spin_speed[1] = -2.25f;
    rings->spin_speed[2] = 1.25f;
    rings->spin_speed[3] = 2.5f;
    j = GLOW_RING_COUNT - 1;
    timer = &rings->timer[GLOW_RING_COUNT - 1];
    value = GLOW_RING_PERIOD;
    for (; j >= 0; j--) {
        *timer = value;
        timer--;
        value -= 64;
    }
    rings->size[0] = 2.8f;
    rings->size[1] = 3.5f;
    rings->size[3] = 2.8f;
    rings->size[2] = 3.5f;
}

/* The own data of a moby with a ring of sparkles. */
typedef struct {
    /* 0x00 */ f32 angle;
    /* 0x04 */ f32 turn_speed; /* radians per frame */
    /* 0x08 */ s32 color; /* without alpha */
    /* 0x0C */ s32 enabled; /* 0: not drawn */
} SparkleRing;

#define MOBY_HIDDEN 0x41 /* two bits of Moby.flags: not drawn and not solid (assumed) */
#define SPARKLE_TEXTURE 19

extern void gfx_add_draw_callback_third(void *draw, void *moby);
extern int ref_L05_00424780_00; /* linker name; the function that draws the ring (assumed) */

/* Registers the ring for drawing when it is on, and hides the moby's own model. */
void part_register_draw_if_enabled(Moby *moby)
{
    SparkleRing *ring = moby->pvars;

    if (ring->enabled != 0) {
        gfx_add_draw_callback_third(&ref_L05_00424780_00, moby);
    }
    moby->flags |= MOBY_HIDDEN;
}

/* Aliases that are part of the object; which helpers they are is assumed. */
extern void ref_L05_004247C8_00(void *a, void *b); /* fast_vec_dist or alike: its result is not used */
extern char ref_L05_004247C8_01[]; /* the position of the camera */
extern float ref_L05_004247C8_02(void); /* math_random_angle */
extern float ref_L05_004247C8_03(float angle); /* math_fast_sin_or_cos_a */
extern float ref_L05_004247C8_04(float angle); /* math_fast_sin_or_cos_b */
extern void ref_L05_004247C8_05(void *out, void *vector, void *matrix); /* matrix_mul_vec3 */
extern void ref_L05_004247C8_06(void *out, void *a, void *b); /* FastVecAdd */
extern int ref_L05_004247C8_07(float value); /* FloatToInt */
/* gfx_draw_billboard_quad */
extern void ref_L05_004247C8_08(void *position, int texture, int color, int, float size, float to_camera, float roll);
extern float ref_L05_004247C8_09(float a, float b); /* FastAddRotations */
extern float ref_L05_004247C8_10(float angle); /* a sine or cosine: its result is not used */

/* Draws 30 sparkles at random places on a circle of radius 1 around a moby: each a small white one with a larger and
   fainter one in the ring's colour. */
void part_spawn_ring_sparkles(Moby *moby)
{
    float point[4];
    SparkleRing *ring;
    int color;
    int white;
    int i;
    float full_alpha;

    full_alpha = 128.0f;
    white = 0x808080;
    ring = moby->pvars;
    ref_L05_004247C8_00(moby->position, ref_L05_004247C8_01);
    for (i = 29; i >= 0; i--) {
        float angle = ref_L05_004247C8_02();

        point[0] = 0.0f;
        point[1] = ref_L05_004247C8_03(angle);
        point[2] = -ref_L05_004247C8_04(angle);
        ref_L05_004247C8_05(point, point, moby->rot_rows);
        ref_L05_004247C8_06(point, point, moby->position);
        ref_L05_004247C8_08(point, SPARKLE_TEXTURE, (ref_L05_004247C8_07(full_alpha) << 24) | white, 1, 0.25f, 0.1f,
                            ref_L05_004247C8_02());
        {
            float half = 0.5f;
            int alpha = ref_L05_004247C8_07(full_alpha * half);

            color = ring->color;
            color &= PARTICLE_RGB;
            color |= alpha << 24;
            ref_L05_004247C8_08(point, SPARKLE_TEXTURE, color, 1, half, 0.1f, ref_L05_004247C8_02());
        }
    }
    ring->turn_speed = 0.1338086f;
    ring->angle = ref_L05_004247C8_09(ring->angle, 0.1338086f);
    ref_L05_004247C8_10(ring->angle);
}

/* Sets the colour of the ring. */
void effect_set_color(Moby *moby, int color)
{
    SparkleRing *ring = moby->pvars;

    ring->color = color;
}

/* Turns the ring on or off. */
void effect_set_enabled(Moby *moby, int enabled)
{
    SparkleRing *ring = moby->pvars;

    ring->enabled = enabled;
}

/* ---- Explosion ---- */

#define EXPLOSION_CLASS 4458

extern char g_origin_vec[]; /* the position of the camera */
extern void cam_compute_view_direction(void *position, void *out, int);
extern int math_fast_helper_a(void *sphere, float distance); /* 1: it is wholly in view and near enough (assumed) */
extern float math_fast_angle_helper(float cosine); /* gives the arc sine */
/* KEPT: called with two arguments; the function itself takes only the moby. */
extern void part_spawn_large_explosion(void *moby, void *up);

#define CAMERA ((CameraState *)(g_origin_vec - 0x140))

/* Makes an explosion that faces the camera, with a flash when it is in view within 128 units. With shake the camera
   shakes within 48 units. Returns the moby, or 0 when there is none left. */
Moby *part_spawn_shockwave_burst(void *position, int shake, int puff_count, int puff_count_2, int puff_count_3,
                                 int glow_count, int trail_count, int unused, int has_shockwave, int unk_1C, int unk_38,
                                 float scale)
{
    float to_camera[4], up[4], sphere[4], from_camera[4];
    Moby *moby = CreateMoby(EXPLOSION_CLASS);
    ExplosionVars *vars;

    if (moby) {
        vars = moby->pvars;
        moby->update_dist = 255;
        *(u16 *)&moby->draw_dist = 255;
        moby->state = 0;
        qcopy(moby->position, position);
        moby->position[3] = 1.0f;
        FastVecSub(to_camera, g_origin_vec, moby->position);
        vec_scale_to_length(to_camera, to_camera, 1.0f);
        cam_compute_view_direction(moby->position, up, 1);
        qcopy(moby->rot_rows[0], to_camera);
        FastVecCross(moby->rot_rows[1], moby->rot_rows[0], up);
        vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], 1.0f);
        FastVecCross(moby->rot_rows[2], moby->rot_rows[1], moby->rot_rows[0]);
        moby->rot_rows[0][3] = moby->rot_rows[1][3] = moby->rot_rows[2][3] = 0.0f;
        vars->life = 60;
        vars->timer = 60;
        vars->double_scale = scale + scale;
        vars->quadruple_scale = scale * 4.0f;
        vars->puff_count = puff_count;
        vars->puff_count_2 = puff_count_2;
        vars->puff_count_3 = puff_count_3;
        vars->glow_count = glow_count;
        vars->trail_count = trail_count;
        vars->has_shockwave = has_shockwave;
        vars->unk_1C = unk_1C;
        vars->unk_38 = unk_38;
        vars->scale = scale;
        vars->has_flash = 0;
        qcopy(sphere, moby->position);
        sphere[3] = scale * 3.0f;
        if (math_fast_helper_a(sphere, 128.0f) == 1) {
            vars->flash_frames = 10;
            vars->flash_step = 0.1f;
            if ((fast_vec_dist(position, g_origin_vec) < 48.0f) && shake) {
                CameraState *camera = CAMERA;

                camera->view.shake_timer = 0;
                camera->view.shake_duration = 40;
                camera->view.shake = 0.075f;
            }
            /* BUG: has_flash was set to 0 just above, so this never runs. */
            if (vars->has_flash) {
                FastVecSub(from_camera, moby->position, g_origin_vec);
                vec_scale_to_length(from_camera, from_camera, 1.0f);
                /* Whether it is within 26 degrees of the middle of the screen. */
                if (1.5707964f - math_fast_angle_helper(FastVecDot(from_camera, CAMERA->forward)) < 0.45378566f) {
                    vars->has_flash = 1;
                } else {
                    vars->has_flash = 0;
                }
            }
        } else {
            vars->flash_frames = 0;
            vars->has_flash = 0;
        }
        part_spawn_large_explosion(moby, up);
    }
    return moby;
}

/* The own data of an effect that is drawn for a while. */
typedef struct {
    /* 0x00 */ s16 timer;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 timer_2;
} TimedEffect;

extern int ref_L05_00424C88_00; /* linker name; the function that draws the effect (assumed) */
extern void ref_L05_00424C88_01(void *draw, void *moby); /* linker name; a gfx_add_draw_callback function */

/* Counts two timers down and draws the effect. When the first one has run out the moby is deleted. */
void timed_effect_update(Moby *moby)
{
    TimedEffect *effect = moby->pvars;

    if (FastDecTimer(&effect->timer) == 0) {
        FastDecTimer(&effect->timer_2);
        ref_L05_00424C88_01(&ref_L05_00424C88_00, moby);
    } else {
        moby_mark_spawned(moby);
    }
}

/* ---- More glow rings ---- */

/* Linker names; the position of the camera (assumed). */
extern f32 ref_L05_00426348_00[];
extern f32 ref_L05_004268E8_00[];
/* KEPT: the float last: retail sets up the arguments in that order. */
extern Particle *part_spawn_fading(void *position, u32 color, int spin, int texture_type, int blends, int life,
                                   int follows_hero, float size);

/* Sets up the four glows of a moby at random angles; the two in the middle are bigger. */
void glow_l05_ring_init_state_3(Moby *moby)
{
    GlowRings *rings = moby->pvars;
    f32 *spin = (f32 *)rings;
    s32 *timer;
    int i;
    int j;
    int value;

    for (i = GLOW_RING_COUNT - 1; i >= 0; i--) {
        *spin++ = (float)func_332AB8(255);
    }
    rings->spin_speed[0] = -1.0f;
    rings->spin_speed[1] = -2.25f;
    rings->spin_speed[2] = 1.25f;
    rings->spin_speed[3] = 2.5f;
    j = GLOW_RING_COUNT - 1;
    timer = &rings->timer[GLOW_RING_COUNT - 1];
    value = GLOW_RING_PERIOD;
    for (; j >= 0; j--) {
        *timer = value;
        timer--;
        value -= 64;
    }
    rings->size[0] = 2.4f;
    rings->size[1] = 3.0f;
    rings->size[3] = 2.4f;
    rings->size[2] = 3.0f;
}

/* Draws the four red glows of a moby, in a short line that starts just above it and goes away from the camera. */
void glow_ring_draw_sprites(Moby *moby)
{
    GlowRings *rings = moby->pvars;
    float position[4];
    float step[4];
    float start[4];
    int i;

    *(Quad *)start = *(Quad *)moby->position;
    start[2] += 0.25f;
    FastVecSub(position, ref_L05_00426348_00, start);
    vec_scale_to_length(position, position, -0.3f);
    vec_scale_to_length(step, position, 0.1f);
    FastVecAdd(position, position, start);

    for (i = 0; i < GLOW_RING_COUNT; i++) {
        float value = rings->spin[i] + rings->spin_speed[i];
        u32 color;
        Particle *glow;

        rings->spin[i] = value;
        if (value >= GLOW_RING_TURN) {
            rings->spin[i] = value - GLOW_RING_TURN;
        } else if (value <= 0.0f) {
            rings->spin[i] = value + GLOW_RING_TURN;
        }
        if (math_fast_float_d(&rings->timer[i])) {
            rings->timer[i] = GLOW_RING_PERIOD;
        }
        /* From 0.5 down to 0 and back again. */
        value = math_fabs(0.5f - IntToFloat(GLOW_RING_PERIOD - rings->timer[i]) * 0.003921569f /* 1 / 255 */);
        color = FastTweenColor(0x502020FF, 0x102020FF, value);
        glow = part_spawn_fading(position, color, FloatToInt(rings->spin[i]) & 0xFF, PARTICLE_SIZE_ALPHA_TWEEN, 1, 2, 0,
                                 rings->size[i]);
        if (glow) {
            glow->draw_range = FloatToInt(1.0f) + 0x60;
        }
        FastVecAdd(position, position, step);
    }
}

/* Sets up the four glows of a moby at random angles; the two in the middle are bigger. */
void glow_l05_ring_init(Moby *moby)
{
    GlowRings *rings = moby->pvars;
    f32 *spin = (f32 *)rings;
    s32 *timer;
    int i;
    int j;
    int value;

    for (i = GLOW_RING_COUNT - 1; i >= 0; i--) {
        *spin++ = (float)func_332AB8(255);
    }
    rings->spin_speed[0] = -1.0f;
    rings->spin_speed[1] = -2.25f;
    rings->spin_speed[2] = 1.25f;
    rings->spin_speed[3] = 2.5f;
    j = GLOW_RING_COUNT - 1;
    timer = &rings->timer[GLOW_RING_COUNT - 1];
    value = GLOW_RING_PERIOD;
    for (; j >= 0; j--) {
        *timer = value;
        timer--;
        value -= 64;
    }
    rings->size[0] = 2.0f;
    rings->size[1] = 2.5f;
    rings->size[3] = 2.0f;
    rings->size[2] = 2.5f;
}

/* Draws the four orange glows of a moby, in a short line that starts just above it and goes away from the camera. */
void glow_l05_ring_draw(Moby *moby)
{
    GlowRings *rings = moby->pvars;
    float position[4];
    float step[4];
    float start[4];
    int i;

    *(Quad *)start = *(Quad *)moby->position;
    start[2] += 0.25f;
    FastVecSub(position, ref_L05_004268E8_00, start);
    vec_scale_to_length(position, position, -0.3f);
    vec_scale_to_length(step, position, 0.1f);
    FastVecAdd(position, position, start);

    for (i = 0; i < GLOW_RING_COUNT; i++) {
        float value = rings->spin[i] + rings->spin_speed[i];
        u32 color;
        Particle *glow;

        rings->spin[i] = value;
        if (value >= GLOW_RING_TURN) {
            rings->spin[i] = value - GLOW_RING_TURN;
        } else if (value <= 0.0f) {
            rings->spin[i] = value + GLOW_RING_TURN;
        }
        if (math_fast_float_d(&rings->timer[i])) {
            rings->timer[i] = GLOW_RING_PERIOD;
        }
        /* From 0.5 down to 0 and back again. */
        value = math_fabs(0.5f - IntToFloat(GLOW_RING_PERIOD - rings->timer[i]) * 0.003921569f /* 1 / 255 */);
        color = FastTweenColor(0x50207FFF, 0x10207FFF, value);
        glow = part_spawn_fading(position, color, FloatToInt(rings->spin[i]) & 0xFF, PARTICLE_SIZE_ALPHA_TWEEN, 1, 2, 0,
                                 rings->size[i]);
        if (glow) {
            glow->draw_range = FloatToInt(1.0f) + 0x60;
        }
        FastVecAdd(position, position, step);
    }
}

/* Sets up the four glows of a moby at random angles; the two in the middle are bigger. */
void glow_l05_ring_init_2(Moby *moby)
{
    GlowRings *rings = moby->pvars;
    f32 *spin = (f32 *)rings;
    s32 *timer;
    int i;
    int j;
    int value;

    for (i = GLOW_RING_COUNT - 1; i >= 0; i--) {
        *spin++ = (float)func_332AB8(255);
    }
    rings->spin_speed[0] = -1.0f;
    rings->spin_speed[1] = -2.25f;
    rings->spin_speed[2] = 1.25f;
    rings->spin_speed[3] = 2.5f;
    j = GLOW_RING_COUNT - 1;
    timer = &rings->timer[GLOW_RING_COUNT - 1];
    value = GLOW_RING_PERIOD;
    for (; j >= 0; j--) {
        *timer = value;
        timer--;
        value -= 64;
    }
    rings->size[0] = 2.5f;
    rings->size[1] = 3.2f;
    rings->size[3] = 2.5f;
    rings->size[2] = 3.2f;
}
