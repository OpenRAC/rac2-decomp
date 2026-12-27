#include "common.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"


#include "pvars/yeedil_homing_shot.h"
#include "structs/moby.h"

extern int g_current_game_mode_l20;
extern CollisionHit g_collision_hit_l20 NOT_SDA;
extern float g_homing_shot_radius __attribute__((sda));
extern int g_spark_puff_color_l20 __attribute__((sda));
extern void *part_spawn_gravity_fade(void *, void *, float, float, float, int, int, int, int, int,
                           int);
extern int coll_sweep_from_object(char *, char *, int, int, float, float, float, int, int);
extern char *SpawnExplosion_pal(void *a0, int a1, int a2, int a3, int a4, int a5, int a6,
                          int a7, float f12, float f13, int s1, int s2, int s3,
                          int s4);
extern void part_spawn_two_glow_effects(void *);

/* Update handler for moby class 4855, a homing shot: it steers and moves each frame, leaves a particle trail, and explodes when it hits something. */
void homing_shot_update_l20_pal(Moby *moby) {
    YeedilHomingShotVars *state = moby->pvars;
    float new_pos[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    float spark_velocity[4] __attribute__((aligned(16)));
    float spark_scratch[4] __attribute__((aligned(16)));
    u8 mode;

    if (g_current_game_mode_l20 == 2) {
        DeleteMoby(moby);
        return;
    }
    mode = moby->state;
    switch (mode) {
    case 0: {
        char *base;
        float v = state->speed;
        float start_size;
        float end_size;

        base = moby->position;
        moby->rot[0] =
            FastAddRotations(moby->rot[0], v * 0.7f);
        moby->rot[1] = FastAddRotations(
            moby->rot[1], state->speed * 0.5f);
        moby->rot[2] = FastAddRotations(
            moby->rot[2], state->speed);
        lerp_vector(step, state, state->direction,
                      state->homing);
        ApproachValue(&state->homing, 1.0f, state->homing_step);
        FastVecAdd(new_pos, base, step);
        if (coll_test_point(new_pos, 0, moby, g_homing_shot_radius) != 0) {
            int id = g_collision_hit_l20.moby;

            if (id != 0 && id != (int)moby->parent) {
                moby_set_state(moby, 1, -1);
                break;
            }
        }
        qcopy(moby->position, new_pos);
        FastVecScale(spark_velocity, state, -0.5f);
        vec_clear_128(spark_scratch);
        start_size = math_random_float_range(2.5f, 3.0f) * 210000.0f;
        end_size = math_random_float_range(0.2f, 0.4f) * 210000.0f;
        part_spawn_gravity_fade(moby->position, spark_velocity, start_size, end_size, 0.0f, 0xF,
                      g_spark_puff_color_l20, 3, 0x50, 0, 0);
    } break;
    case 1: {
        char *base;
        base = moby->position;
        coll_sweep_from_object(moby, base, 0x10001, 0, 3.0f, state->power,
                      1.0f, 1, 0);
        SpawnExplosion_pal(base, 1, 0xA, 0xA, 0xA, 0xA, 0xA, 0, 2.0f, 20.0f, mode,
                      mode, 0, 0);
        DeleteMoby(moby);
        return;
    }
    }
    gfx_add_draw_callback_third(&part_spawn_two_glow_effects, moby);
}
