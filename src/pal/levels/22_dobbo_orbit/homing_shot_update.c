#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "vector_math.h"

#include "pvars/dobbo_orbit_homing_shot.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/collision.h"

extern float g_homing_shot_turn_a __attribute__((sda));
extern float g_homing_shot_turn_b __attribute__((sda));
extern float g_homing_shot_limit_a __attribute__((sda));
extern float g_homing_shot_limit_b __attribute__((sda));
extern float g_homing_shot_quat_scale_l22 __attribute__((sda));
extern float g_homing_shot_offset_scale __attribute__((sda));
extern float g_homing_shot_params[] __attribute__((sda));
extern u8 g_effect_position_params[] __attribute__((sda));
extern CollisionHit g_collision_result_l22;
typedef struct {
    float v[4] __attribute__((aligned(16)));
    u8 *obj;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    float f1C;
    s32 f20;
} L22Rec;
extern void SpawnExplosionEffects_pal(u8 *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                          float, float, float, float, float, float, float);
extern int coll_process_hit(void *, s32, s32, void *, float);

/* Updates a homing shot: speeds up, steers toward its target, trails particles and explodes on a hit or when its timer ends. (PAL) */
void homing_shot_update_l22_pal(Moby *moby) {
    float up[4] __attribute__((aligned(16)));
    float vel[4] __attribute__((aligned(16)));
    float rotation_matrix[12] __attribute__((aligned(16)));
    float align_quat[4] __attribute__((aligned(16)));
    float unit_up[4] __attribute__((aligned(16)));
    float a[4] __attribute__((aligned(16)));
    float b[4] __attribute__((aligned(16)));
    float c[4] __attribute__((aligned(16)));
    L22Rec damage;
    DobboOrbitHomingShotVars *vars;
    Moby *hit_moby;
    Moby *struck_moby;
    float quat_length;
    float spark_size;
    s32 n;
    s32 played_special_sound;
    u16 struck_class;

    moby->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
    vars = moby->pvars;
    gravity_get_up_direction(moby->position, up, 0);
    ApproachValue(&vars->speed, PAL_SPEED(PER_SEC(140)), PAL_ACCEL(PER_SEC_SQ(200)));
    vec_scale_to_length(vel, moby->rot_rows, vars->speed);
    vec_scale_to_length(unit_up, up, 1.0f);
    FastVecCross(align_quat, moby->rot_rows[2], unit_up);
    FastVecScale(align_quat, align_quat, g_homing_shot_quat_scale_l22 * 0.5f);
    quat_length = FastVecLength(align_quat);
    align_quat[3] = -square_root(1.0f - quat_length * quat_length);
    quaternion_to_rotation_basis(align_quat, rotation_matrix);
    multiply_matrix3x3(moby->rot_rows, rotation_matrix, moby->rot_rows);
    if ((void *)vars->target_18 != 0) {
        if (vars->track_flag != 0) {
            FastVecScale(c, vars->target_18->rot_rows[2], g_homing_shot_offset_scale);
            FastVecAdd(b, vars->target_18->position, c);
            vec_turn_toward_target(moby->position, moby->rot_rows, b, &vars->turn_speed, up, a,
                              g_homing_shot_turn_a, g_homing_shot_turn_b, 0.0f, g_homing_shot_limit_b);
            vec_scale_to_length(moby->rot_rows, moby->rot_rows, 1.0f);
            FastVecScale(vel, moby->rot_rows, vars->speed);
        } else if (vars->chase_flag != 0) {
            if (vars->timer < 0x79) {
                FastVecSub(a, moby->position, vars->target_2C);
                if (FastVecDot(a, vel) < 0.0f) {
                    vec_turn_toward_target(moby->position, moby->rot_rows, vars->target_2C, &vars->turn_speed, up, b,
                                      g_homing_shot_turn_a, g_homing_shot_turn_b, 0.0f, g_homing_shot_limit_a);
                    vec_scale_to_length(moby->rot_rows, moby->rot_rows, 1.0f);
                    FastVecScale(vel, moby->rot_rows, vars->speed);
                }
            }
        } else {
            FastVecScale(vel, vars->direction, vars->speed);
            vec_scale_to_length(a, vel, 1.0f);
            qcopy(moby->rot_rows, a);
        }
    }
    qcopy(b, moby->position);
    FastVecScale(c, vel, 0.7f);
    spark_size = math_random_float_range(0.1f, 0.3f);
    n = math_random_int_below(0xFF);
    vec_random_direction(a, 0.0f, 0.1f);
    FastVecAdd(a, a, b);
    part_spawn_gravity_fade(a, g_effect_position_params, 0xC, 0x808080, n, 0x20, 0, spark_size * 210000.0f, spark_size * 42000.0f, 0.0f, 0);
    FastVecAdd(b, b, c);
    qcopy(a, moby->position);
    FastVecAdd(moby->position, moby->position, vel);
    if (moby->position[0] < 0.0f || moby->position[1] < 0.0f || moby->position[2] < 0.0f) {
        DeleteMoby(moby);
        return;
    }
    damage.obj = moby;
    damage.flags = 0x8B0003;
    damage.f1C = g_homing_shot_params[0];
    damage.f20 = 0;
    damage.b18 = 3;
    damage.b19 = 3;
    damage.h1A = (u16)moby->oclass;
    if (moby->command == 0 && CollLine(a, moby->position, 0x10, vars->owner, &damage) != 0) {
        hit_moby = g_collision_result_l22.moby;
        if (hit_moby != 0) {
            if (hit_moby != moby->parent) {
                moby->command = 2;
                qcopy(moby->position, &g_collision_result_l22.point.q);
            }
        } else if (g_collision_result_l22.surface > 0) {
            moby->command = 1;
            qcopy(moby->position, &g_collision_result_l22.point.q);
        }
        played_special_sound = 0;
        struck_moby = g_collision_result_l22.moby;
        if (struck_moby != 0) {
            struck_class = struck_moby->oclass;
            if (struck_class == 0xF7E || struck_class == MOBY_CLASS_MOTHERSHIP_BOSS_PART || (s16)struck_class == 0x120F) {
                PlayMobySound(2, 0, moby);
                played_special_sound = 1;
            }
        }
        if (played_special_sound == 0) {
            PlayMobySound(0, 0, moby);
        }
    } else if (fast_dec_word_timer(&vars->timer) != 0) {
        DeleteMoby(moby);
        return;
    }
    if (moby->command != 0) {
        SpawnExplosionEffects_pal(moby, g_effect_position_params, 0, 2, 1, 4, -1, 0, 0, -1, 0, 0x810001,
                      0.0f, 0.0f, 1.5f, 1.0f, 9.0f, 1.0f, 15.0f);
        coll_process_hit(moby->position, 0, vars->owner, &damage, 2.0f);
        DeleteMoby(moby);
    }
}
