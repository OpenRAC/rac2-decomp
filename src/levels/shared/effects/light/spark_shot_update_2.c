#include "common.h"
#include "pvars/spark_shot4707.h"
#include "structs/collision.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"

extern float g_frame_time_scale_l18 MACRO_ADDR;
extern float g_draw_frame_time_ratio_l18 MACRO_ADDR;
extern int g_level_frame_count_l18 __attribute__((sda));
extern SparkShotTrail g_spark_params;
extern CollisionHit g_collision_hit_l18 NOT_SDA;
extern Vec4 g_zero_vector_l18 MACRO_ADDR;
extern void *part_spawn_cloud(void *,void *,int,int,int,int,float,float,float,float,float);
extern void *part_spawn_trailing_spark(void *,void *,int,int,float,int,int);
extern int CollLine(void *,void *,int,int,void *);
extern int coll_test_point(float,void *,int,int);
extern int coll_process_hit(void *, float, int, int, void *);
/* Per-frame update for moby class 4707 (a spark shot). */
/* Drifts a spark shot, spawns its effects, and explodes it on contact or timeout unless the hit is its owner. */
void spark_shot_update_l18(Moby *moby) {
    float next_pos[4] __attribute__((aligned(16)));
    SparkShot4707Vars *pvars = moby->pvars;
    int throttle_effects;
    FastVecAdd(next_pos,moby->position,pvars->velocity);
    throttle_effects = 0;
    if (g_frame_time_scale_l18 > 0.9f || g_draw_frame_time_ratio_l18 > 0.9f) throttle_effects = 1;
    /* When either of the two values is above 0.9 (probably a load measure), effects are emitted
       only on even frames. */
    if (!throttle_effects || !(g_level_frame_count_l18 & 1)) {
        float speed = FastVecLength(pvars->velocity);
        {
        float path_point[4], particle_velocity[4], spark_dir[4], local_offset[4];
        *(VecQuad *)spark_dir = 0;
        spark_dir[0] = math_random_float_range(-1.0f,1.0f);
        spark_dir[1] = math_random_float_range(-1.0f,1.0f);
        spark_dir[2] = math_random_float_range(-1.0f,1.0f);
        vec_copy(particle_velocity, spark_dir);
        vec_scale_to_length(particle_velocity,particle_velocity,math_random_float_range(g_spark_params.cloud_speed[0],g_spark_params.cloud_speed[1]) * (1.0f/60.0f));
        FastVecScale(path_point,pvars->velocity,math_random_float_range(g_spark_params.follow[0],g_spark_params.follow[1]));
        FastVecAdd(particle_velocity,particle_velocity,path_point);
        vec_scale_to_length(path_point,pvars->velocity,math_random_float_range(0.0f,1.0f)*speed);
        FastVecAdd(path_point,path_point,moby->position);
        part_spawn_cloud(moby->position,particle_velocity,g_spark_params.cloud_life,g_spark_params.cloud_alpha,g_spark_params.cloud_color,g_spark_params.cloud_spin_speed,g_spark_params.cloud_size,g_spark_params.cloud_size_step,g_spark_params.cloud_velocity_scale,g_spark_params.cloud_up_speed,0.0f);
        *(VecQuad *)local_offset = 0;
        local_offset[2] = g_spark_params.spark_speed;
        vec_copy(spark_dir, local_offset);
        matrix_mul_vec3(spark_dir,spark_dir,moby->rot_rows);
        math_apply_axis_rotation_to_quat(spark_dir,spark_dir,moby->rot_rows,math_random_angle());
        if (rand() & 1)
            part_spawn_trailing_spark(path_point,spark_dir,g_spark_params.spark_color,g_spark_params.spark_color_end,(float)g_spark_params.spark_life,g_spark_params.spark_has_trail,g_spark_params.spark_last);
        }
    }
    {
    HitInfo hit __attribute__((aligned(16)));
    hit.source = moby;
    hit.flags = 0x10001;
    hit.damage = pvars->damage;
    hit.has_push = 1;
    qcopy(&hit,pvars->velocity);
    vec_scale_to_length(&hit,&hit,pvars->push);
    hit.push.f[3] = HIT_PUSH_MARK;
    hit.kind = pvars->hit_kind;
    hit.strength = pvars->hit_strength;
    hit.source_class = (u16)moby->oclass;
    if (CollLine(moby->position,next_pos,0,pvars->owner,&hit) || coll_test_point(0.2f,next_pos,0,pvars->owner) || fast_dec_word_timer(&pvars->lifetime)) {
        if (g_collision_hit_l18.moby) {
            if (g_collision_hit_l18.moby != pvars->owner) {
                coll_process_hit(moby->position, 0.5f, 0, pvars->owner, &hit);
                SpawnExplosionEffects(moby,&g_zero_vector_l18,0,0.0f,0.0f,0,2,10,0.0f,0.0f,9.0f,0.666f,0,0.0f,0,1,-1,0,0x810001);
                DeleteMoby(moby);
                return;
            }
        } else {
            SpawnExplosionEffects(moby,&g_zero_vector_l18,0,0.0f,0.0f,0,2,8,0.0f,0.0f,9.0f,0.5f,0,0.0f,0,1,-1,0,0x810001);
            DeleteMoby(moby);
            return;
        }
    }
    }
    qcopy(moby->position,next_pos);
}
