#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
typedef union { u8 b[0x30]; u16 h[0x18]; int i[0xC]; float f[0xC]; void *p[0xC]; } View;
typedef union { u8 b[0x40]; float f[0x10]; int i[0x10]; } State;
extern float g_spark_hit_value_a MACRO_ADDR;
extern float g_spark_hit_value_b MACRO_ADDR;
extern int g_frame_l18_counter __attribute__((sda));
typedef union { u8 b[0x48]; int i[0x12]; float f[0x12]; } Params;
extern Params g_spark_params;
extern int g_tether_l18_hit_result NOT_SDA;
extern u8 g_explosion_effect_desc[] MACRO_ADDR;
extern void FastVecAdd(void *,void *,void *);
extern float FastVecLength(void *);
extern float math_random_float_range(float,float);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecScale(void *,void *,float);
extern void *part_spawn_cloud(void *,void *,int,int,int,int,float,float,float,float,float);
extern void matrix_mul_vec3(void *,void *,void *);
extern float math_random_angle(void);
extern void math_apply_axis_rotation_to_quat(void *,void *,void *,float);
extern int func_001163B0(void);
extern void *part_spawn_trailing_spark(void *,void *,int,int,float,int,int);
extern int CollLine(void *,void *,int,int,void *);
extern int coll_test_point(float,void *,int,int);
extern int fast_dec_word_timer(void *);
extern int coll_process_hit(void *,int,int,float,void *);
extern void SpawnExplosionEffects(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern void DeleteMoby(void *);
/* Per-frame update for moby class 4707 (a spark shot). */
/* Drifts a spark shot, spawns its effects, and explodes it on contact or timeout unless the hit is its owner. */
void spark_l18_shot_update(Moby *moby) {
    float next_pos[4] __attribute__((aligned(16)));
    State *pvars = moby->pvars;
    int throttle_effects;
    FastVecAdd(next_pos,moby->position,pvars);
    throttle_effects = 0;
    if (g_spark_hit_value_a > 0.9f || g_spark_hit_value_b > 0.9f) throttle_effects = 1;
    /* When either of the two values is above 0.9 (probably a load measure), effects are emitted
       only on even frames. */
    if (!throttle_effects || !(g_frame_l18_counter & 1)) {
        float speed = FastVecLength(pvars);
        {
        float path_point[4], particle_velocity[4], spark_dir[4], local_offset[4];
        *(VecQuad *)spark_dir = 0;
        spark_dir[0] = math_random_float_range(-1.0f,1.0f);
        spark_dir[1] = math_random_float_range(-1.0f,1.0f);
        spark_dir[2] = math_random_float_range(-1.0f,1.0f);
        *(VecQuad *)particle_velocity = *(VecQuad *)spark_dir;
        vec_scale_to_length(particle_velocity,particle_velocity,math_random_float_range(g_spark_params.f[0],g_spark_params.f[1]) * (1.0f/60.0f));
        FastVecScale(path_point,pvars,math_random_float_range(g_spark_params.f[2],g_spark_params.f[3]));
        FastVecAdd(particle_velocity,particle_velocity,path_point);
        vec_scale_to_length(path_point,pvars,math_random_float_range(0.0f,1.0f)*speed);
        FastVecAdd(path_point,path_point,moby->position);
        part_spawn_cloud(moby->position,particle_velocity,g_spark_params.i[4],g_spark_params.i[5],g_spark_params.i[6],g_spark_params.i[7],g_spark_params.f[8],g_spark_params.f[9],g_spark_params.f[10],g_spark_params.f[11],0.0f);
        *(VecQuad *)local_offset = 0;
        local_offset[2] = g_spark_params.f[12];
        *(VecQuad *)spark_dir = *(VecQuad *)local_offset;
        matrix_mul_vec3(spark_dir,spark_dir,moby->rot_rows);
        math_apply_axis_rotation_to_quat(spark_dir,spark_dir,moby->rot_rows,math_random_angle());
        if (func_001163B0() & 1)
            part_spawn_trailing_spark(path_point,spark_dir,g_spark_params.i[13],g_spark_params.i[14],(float)g_spark_params.i[15],g_spark_params.i[16],g_spark_params.i[17]);
        }
    }
    {
    View hit __attribute__((aligned(16)));
    hit.p[4] = moby;
    hit.i[5] = 0x10001;
    hit.f[7] = pvars->f[8];
    hit.i[8] = 1;
    qcopy(&hit,pvars);
    vec_scale_to_length(&hit,&hit,pvars->f[9]);
    hit.f[3] = HIT_PUSH_MARK;
    hit.b[0x18] = pvars->b[0x28];
    hit.b[0x19] = pvars->b[0x2C];
    hit.h[0x1A/2] = (u16)moby->oclass;
    if (CollLine(moby->position,next_pos,0,pvars->i[4],&hit) || coll_test_point(0.2f,next_pos,0,pvars->i[4]) || fast_dec_word_timer(pvars->b+0x34)) {
        if (g_tether_l18_hit_result) {
            if (g_tether_l18_hit_result != pvars->i[4]) {
                coll_process_hit(moby->position,0,pvars->i[4],0.5f,&hit);
                SpawnExplosionEffects(moby,g_explosion_effect_desc,0,0.0f,0.0f,0,2,10,0.0f,0.0f,9.0f,0.666f,0,0.0f,0,1,-1,0,0x810001);
                DeleteMoby(moby);
                return;
            }
        } else {
            SpawnExplosionEffects(moby,g_explosion_effect_desc,0,0.0f,0.0f,0,2,8,0.0f,0.0f,9.0f,0.5f,0,0.0f,0,1,-1,0,0x810001);
            DeleteMoby(moby);
            return;
        }
    }
    }
    qcopy(moby->position,next_pos);
}
