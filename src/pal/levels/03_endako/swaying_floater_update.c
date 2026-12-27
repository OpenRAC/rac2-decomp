#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/audio.h"
/* swaying_floater_update_pal, the PAL copy of swaying_floater_update: the same C, where rename part_spawn_spark_burst_l01 becomes part_spawn_spark_burst_l01_pal; rename part_explode_object_into_pieces becomes part_explode_object_into_pieces_pal; rename SpawnExplosionEffects becomes SpawnExplosionEffects_pal; expr 0.16666667f becomes 0.20000002f; expr 0.06666667f becomes 0.080000006f; scale math_random_int_range(20, 30); lit 0xf4 becomes 0xcb. */

#include "pvars/swaying_floater.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/impact.h"

extern f32 math_approach_target_with_direction_mode(void *, void *, int, float, float, float, float);
extern void part_spawn_spark_burst_l01_pal(void *, void *, int, int, int, float, float, float);
extern void part_explode_object_into_pieces_pal(char *, void *, void *, void *, int, int, int, int, int, int, int);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float,
                          float, float, int, float, int, int, int, int, int);

/* Paired absolute views of the same small-data floats. */
extern float D_L03_001B0AE0_1[] MACRO_ADDR;
extern float D_L03_001B0AE8_1[] MACRO_ADDR;
extern float D_L03_001B0B30_1[] MACRO_ADDR;
extern float g_floater_sway_range_a __attribute__((sda));
extern float g_floater_sway_range_b __attribute__((sda));
extern float g_floater_tilt_amount_x __attribute__((sda));
extern float g_floater_tilt_amount_y __attribute__((sda));
extern float g_floater_matrix_scale __attribute__((sda));
extern float g_floater_local_offset __attribute__((sda));
extern char g_level_data_block_c_gp[] SDATA(D_L03_001B0B10);
extern char g_level_data_block_b_gp[] SDATA(D_L03_001B0B08);
extern char g_level_data_block_a_gp[] SDATA(D_L03_001B0B00);
extern Vec4 g_zero_vector_l03 __attribute__((sda));
extern int g_floater_effect_arg __attribute__((sda));

/* Swaying floater: drifts and tilts around its start point, turns to face the hero when near, and
   when hit flies off, then explodes into pieces (PAL: 50 Hz timings). */
void swaying_floater_update_pal(Moby *obj)
{
    float tmp_vec[4] __attribute__((aligned(16)));
    float angles[4] __attribute__((aligned(16)));
    char matrix[0x30] __attribute__((aligned(16)));
    SwayingFloaterVars *vars = obj->pvars;
    float angle;
    int state_id;

    state_id = obj->state;
    switch (state_id) {
    case 0:
        qcopy(vars, obj->position);
        obj->anim_speed = 0;
        obj->seq = 0;
        obj->anim_time = 0;
        obj->next_seq = 1;
        vars->angle = math_random_angle();
        vars->angle_2 = math_random_angle();
        *(float *)(((u8 *)vars) + 0x18) =
            math_random_signed_float_range(g_floater_sway_range_a, D_L03_001B0AE0_1[1]) * PAL_SPEED(DEG_PER_SEC(1));
        vars->second_speed =
            math_random_signed_float_range(g_floater_sway_range_b, D_L03_001B0AE8_1[1]) * PAL_SPEED(DEG_PER_SEC(1));
        vars->max_speed = PAL_SPEED(PER_SEC(DEG(360)));
        vars->accel = PAL_ACCEL(DEG_PER_SEC(6));
        moby_set_state(obj, 1, -1);
        break;

    case 1:
        if (!obj->in_view)
            break;
        vars->angle = FastAddRotations(vars->angle, vars->first_speed);
        vars->angle_2 = FastAddRotations(vars->angle_2, vars->second_speed);
        obj->rot[0] = g_floater_tilt_amount_x * FastSin(vars->angle);
        obj->rot[1] = g_floater_tilt_amount_y * FastSin(vars->angle_2);
        *(VecQuad *)angles = 0;
        angles[0] = vars->angle;
        angles[2] = vars->angle_2;
        vec_copy(tmp_vec, angles);
        euler_rotation_basis(matrix, tmp_vec);
        FastVecScale(obj->position, matrix + 0x10, g_floater_matrix_scale);
        FastVecAdd(obj->position, obj->position, vars);
        if (!vars->is_still) {
            Impact *hit = moby_get_hit(obj, 0x4010000, 0);
            if (hit) {
                qcopy(vars->drift, hit->push);
                moby_set_state(obj, 2, -1);
            }
        }
        if (vec_distance_squared_xy(obj->position, g_hero.motion.pos) < 200.0f) {
            Hero *hero = &g_hero;
            angle = FastAddRotations(fast_arc_tan(hero->motion.pos[0] - obj->position[0],
                                            hero->motion.pos[1] - obj->position[1]),
                              (PI / 2));
            math_approach_target_with_direction_mode(&obj->rot[2], &vars->turn_velocity, 0, angle, vars->accel,
                          vars->accel, vars->max_speed);
            angle = fast_arc_tan(vec_distance_xy(g_hero.motion.pos, obj->position),
                              obj->position[2] - hero->motion.pos[2]) * 0.63661975f;
            if (angle > 1.0f)
                angle = 1.0f;
            else if (angle < 0.0f)
                angle = 0.0f;
            obj->anim_time = 1.0f - angle;
            update_moby_animation_state(obj);
        }
        break;

    case 2:
        if (moby_enters_state(obj)) {
            obj->state_time = PAL_FRAMES(math_random_int_range(20, 30));
            obj->rot[0] *= 4.0f;
            obj->rot[1] *= 4.0f;
            vec_scale_to_length(vars->drift, vars->drift, 0.20000002f);
        }
        *(VecQuad *)tmp_vec = 0;
        tmp_vec[2] = 0.080000006f;
        if (!math_random_int_below(2))
            part_spawn_spark_burst_l01_pal(obj->position, tmp_vec, 1, 0x40202020, 1, 0.008f, 0.9f, 1.02f);
        obj->rot[2] = FastAddRotations(obj->rot[2], PAL_SPEED(PER_SEC(DEG(720))));
        FastVecAdd(obj->position, obj->position, vars->drift);
        {
            int timer = obj->state_time;

            state_id = timer - 1;
            obj->state_time = state_id;
            if (!timer)
                moby_set_state(obj, 3, -1);
        }
        break;

    case 3: {
        char *effect;

        PlayMobySound(0, 0, obj);
        effect = moby_spawn_child_l00(obj, 0x113D, obj->update_dist);
        if (effect) {
            part_explode_object_into_pieces_pal(effect, g_level_data_block_c_gp, g_level_data_block_b_gp, g_level_data_block_a_gp, 65535, 1,
                              g_floater_effect_arg, 6, 65535, 255, 0);
            DeleteMoby(effect);
        }
        vec_local_offset_to_world(obj, tmp_vec, g_floater_local_offset, D_L03_001B0B30_1[1], D_L03_001B0B30_1[2]);
        SpawnExplosionEffects_pal(obj, &g_zero_vector_l03, tmp_vec, 0.0f, 0.0f, 10, 5, 15, 0.0f, 0.0f, 9.0f,
                      obj->scale * 30.0f, -1, 0.0f, 0, 0, -1, 0, 0x810001);
        DeleteMoby(obj);
        break;
    }
    }
}
