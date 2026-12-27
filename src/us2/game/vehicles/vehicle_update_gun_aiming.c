#include "common.h"
#include "structs/moby_blocks.h"
#include "units.h"
#include "pvars/timed_ground_actor.h"
#include "structs/voice.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/collision.h"

typedef struct __attribute__((packed, aligned(4))) { u64 a; u32 b; } P598;

/* vehicle_update_gun_aiming_us2, the USA v2.00 copy of vehicle_update_gun_aiming: the same C, where the aim
   vectors are pts[2] (pts[0] the hit point, pts[1] the origin) without v1.01's two
   untouched vectors in front of them, so the frame's locals start at sp+0, and the
   charge callee is v2.00's CalculateAimedLaunchVelocity_us2. A unit of its own (-O2 -G8 -ffast-math).
   The effect's 0x3C store is written last so the scheduler emits retail's store order. */
extern P598 g_vehicle_gun_aim_params;
extern Vec4 g_zero_vector MACRO_ADDR;
extern int g_vehicle_gun_sound_voice __attribute__((sda));
extern float g_vehicle_gun_aim_phase_a __attribute__((sda)),g_vehicle_gun_aim_phase_b __attribute__((sda));
extern Moby *SelectBestTargetInCone(void *,void *,float,float,void *,int,int,int,float,float,float,int,void *);
extern void SpawnRandomParticlePairs(void *,void *),part_spawn_flash_puffs(void *,void *,float),part_spawn_spark_burst_2(void *,void *);
extern void *moby_spawn_directed(void *,void *,void *), *projectile_create(void *,void *,void *,void *);
extern void CalculateAimedLaunchVelocity_us2(void *,void *,void *,float,float,float,float,void *);
typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad_14[0xC];
    /* 0x20 */ f32 unk_20;
} VehicleUpdateGunAimingOther;

/* Aims and fires the vehicle's twin guns: picks a target in a cone or wanders, charges and shoots a projectile, and plays the sounds (v2.00 copy). */
void vehicle_update_gun_aiming_us2(Moby *moby)
{
    Vec4 pts[2]; /* [0] hit point, [1] origin; [0], [1] unused frame space */
    P598 params;
    Vec4 angles, matrix[3], work[8];
    int output;
    TimedGroundActorVars *vars=moby->pvars;
    Manipulator *effect;
    VehicleUpdateGunAimingOther *other;
    Moby *target;
    float pulse_a,pulse_b,old_phase_a,old_phase_b;
    moby_transform_joint_to_world(moby,0,&pts[1]);
    params=g_vehicle_gun_aim_params;
    target=SelectBestTargetInCone(&pts[1],moby->rot_rows,(2 * PI),(2 * PI),&output,0,0,0,10.0f,0.0f,0.0f,0,&params);
    if (!((unsigned int)g_pad_state.held&PAD_CROSS)) {
        if (target) {
            qcopy(pts,target->position);
            other=moby_get_target_info(target);
            if (other) {
                FastVecScale(&angles,target->rot_rows[2],other->unk_10);
                FastVecAdd(pts,&angles,target->position);
            }
            FastVecSub(vars->goal_up,pts,&pts[1]);
            vec_scale_to_length(vars->goal_up,vars->goal_up,1.0f);
            invert_rotation_matrix(matrix,moby->rot_rows);
            matrix_mul_vec3(vars->goal_up,vars->goal_up,matrix);
        } else if ((unsigned int)g_pad_state.held&PAD_SQUARE) {
            vec_clear_128(vars->goal_up); vars->goal_up[0]=1.0f;
        } else if (rand()%111==0 && !((unsigned int)g_pad_state.held&PAD_SQUARE)) {
            float random_angle, elevation;
            matrix[0].q=0; matrix[0].f[2]=1.0f;
            qcopy(work,vars->up);
            FastVecCross(&work[1],work,matrix);
            vec_scale_to_length(&work[1],&work[1],1.0f);
            FastVecCross(&work[2],&work[1],work);
            work[3].f[0]=0.0f;work[3].f[1]=0.0f;work[3].f[2]=0.0f;work[3].f[3]=1.0f;
            mat_get_euler_angles(work,&angles);
            random_angle=FastAddRotations(angles.f[2],math_random_signed_float_range(DEG(45),DEG(90)));
            elevation = math_random_float_range(0.0f,0.4f);
            vec_build_spherical_offset(vars->goal_up,1.0f,random_angle,elevation);
        }
    }
    if (((unsigned long long)((PadDwords *)&g_pad_state)->held_pressed.l)&(PAD_CROSS | PAD_SQUARE))
        mat_build_rotation_toward_vector(vars->up,vars->up,vars->goal_up,0,0.25f);
    else mat_build_rotation_toward_vector(vars->up,vars->up,vars->goal_up,0,0.125f);
    angles.q=0;angles.f[2]=1.0f;
    qcopy(matrix,vars->up);
    FastVecCross(&matrix[1],matrix,&angles);
    vec_scale_to_length(&matrix[1],&matrix[1],1.0f);
    FastVecCross(&matrix[2],&matrix[1],matrix);
    effect=manipulator_get(vars->first_light);
    mat_transform_via_copy((char *)effect->quat.i,matrix);
    effect->absolute=1;
    effect->offset.f[0]=-7.83249f;
    effect->offset.f[1]=1.90256e-12f;
    effect->offset.f[2]=10014.4f;
    effect->blend=1.0f;
    effect->scale.f[0]=1.0f; effect->scale.f[1]=1.0f; effect->scale.f[2]=1.0f; effect->scale.i[3]=0;
    effect->offset.f[3]=1.0f;
    if ((unsigned int)g_pad_state.held&PAD_SQUARE) {
        pulse_a=1.0f-math_square((FastCos(g_vehicle_gun_aim_phase_a)+1.0f)*0.5f)*0.5f;
        pulse_b=1.0f-math_square((FastCos(g_vehicle_gun_aim_phase_b)+1.0f)*0.5f)*0.5f;
        effect=manipulator_get(vars->second_light);
        other=manipulator_get(vars->third_light);
        old_phase_a=g_vehicle_gun_aim_phase_a; old_phase_b=g_vehicle_gun_aim_phase_b;
        effect->scale.f[0]=pulse_a; other->unk_20=pulse_b;
        g_vehicle_gun_aim_phase_a=FastAddRotations(old_phase_a,DEG(21));
        g_vehicle_gun_aim_phase_b=FastAddRotations(g_vehicle_gun_aim_phase_b,DEG(21));
        if (old_phase_a<0.0f && g_vehicle_gun_aim_phase_a>=0.0f) {
            moby_transform_joint_to_world(moby,2,work);
            moby_transform_joint_point(moby,2,&work[4]);
            if (target) {
                FastVecSub(&work[1],pts,work);
                vec_scale_to_length(&work[1],&work[1],0.25f);
            } else vec_scale_to_length(&work[1],&work[4],0.25f);
            PlayMobySound(6,0,moby);
            SpawnRandomParticlePairs(work,&work[1]);
            moby_spawn_directed(moby,work,&work[1]);
        } else if (old_phase_b<0.0f && g_vehicle_gun_aim_phase_b>=0.0f) {
            moby_transform_joint_to_world(moby,1,work);
            moby_transform_joint_point(moby,1,&work[1]);
            if (target) {
                FastVecSub(&work[5],pts,work);
                vec_scale_to_length(&work[5],&work[5],0.25f);
            } else vec_scale_to_length(&work[5],&work[1],0.25f);
            PlayMobySound(6,0,moby);
            SpawnRandomParticlePairs(work,&work[5]);
            moby_spawn_directed(moby,work,&work[5]);
        }
    } else if ((unsigned int)g_pad_state.held&PAD_CROSS) {
        float charge;
        VoicePoolRow *slot;
        moby_transform_joint_to_world(moby,2,work);
        moby_transform_joint_to_world(moby,1,&work[1]);
        FastVecAdd(&work[2],work,&work[1]);
        FastVecScale(&work[2],&work[2],0.5f);
        CalculateAimedLaunchVelocity_us2(vars,&work[2],0,1.75f,vars->charge,PER_SEC(6),PER_SEC_SQ(3),moby);
        vars->has_hit=coll_trace_projectile_to_impact(&work[2],vars,vars->destination,vars->normal,moby,0,0,PER_SEC_SQ(3));
        charge=vars->charge+0.065f;
        charge = charge < 6.0f ? charge : 6.0f;
        vars->charge=charge;
        part_spawn_flash_puffs(&work[2],&g_zero_vector,charge);
        slot=VOICE_ROW(g_vehicle_gun_sound_voice);
        if ((int)slot->voice.moby!=(int)moby || !slot->voice.state) g_vehicle_gun_sound_voice=PlayMobySound(4,4,moby);
        vec_scale_to_length(vars->goal_up,vars,1.0f);
        invert_rotation_matrix(&work[3],moby->rot_rows);
        matrix_mul_vec3(vars->goal_up,vars->goal_up,&work[3]);
    }

    if (g_pad_state.released&PAD_CROSS) {
        if (g_vehicle_gun_sound_voice!=-1) {
            VoicePoolRow *slot = VOICE_ROW(g_vehicle_gun_sound_voice);
            if ((int)slot->voice.moby==(int)moby && slot->voice.state) snd_stop_voice(g_vehicle_gun_sound_voice);
        }
        g_vehicle_gun_sound_voice=-1;
        PlayMobySound(8,0,moby);
        moby_transform_joint_to_world(moby,2,work);
        moby_transform_joint_to_world(moby,1,&work[1]);
        FastVecAdd(&work[2],work,&work[1]);
        FastVecScale(&work[2],&work[2],0.5f);
        vars->has_hit=0;vars->charge=1.75f;
        part_spawn_spark_burst_2(&work[2],vars);
        projectile_create(moby,work,&work[1],vars);
    }
}
