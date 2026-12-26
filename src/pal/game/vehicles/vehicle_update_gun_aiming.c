#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct VehicleVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ f32 destination[4];
    /* 0x40 */ f32 normal[4];
    /* 0x50 */ u8 pad_50[0x1C];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ f32 charge;
} VehicleVars;

/* func_PAL_00331118, the PAL copy of func_0032F598 (src/game/vehicles/vehicle_update_gun_aiming.c): the same C,
   where the impulse scale 0.25f becomes 0.3f, the spin step 0.36651918f becomes 0.43982303f and
   the charge rates 0.10000001f and 0.00083333335f become 0.120000005f and 0.0012f. PAL's frame
   has no unused space below the hit point, so pts holds only the hit point [0] and the origin [1].
   The effect's 0x3C store is written last so the scheduler emits retail's store order. */
typedef union { int q __attribute__((mode(TI))); float f[4]; } V598;
typedef struct __attribute__((packed, aligned(4))) { u64 glow_left; u32 glow_right; } P598;
extern P598 g_vehicle_gun_aim_params;
typedef struct { char pad[0x1A0]; union { unsigned long long held; unsigned int flags[2]; } buttons; int pressed; } Input598;
extern Input598 g_pad_state;
extern char g_sound_state[];
extern char g_default_effect_vector[] MACRO_ADDR;
extern int g_vehicle_gun_sound_voice __attribute__((sda));
extern float g_vehicle_gun_aim_phase_a __attribute__((sda)),g_vehicle_gun_aim_phase_b __attribute__((sda));
extern void moby_transform_joint_point(void *,int,void *);
extern char *SelectBestTargetInCone(void *,void *,float,float,void *,int,int,int,float,float,float,int,void *);
extern char *moby_get_private_value_0(void *),*slot_get_by_index(int);
extern void FastVecScale(void *,void *,float),FastVecAdd(void *,void *,void *),FastVecSub(void *,void *,void *),vec_scale_to_length(void *,void *,float),invert_rotation_matrix(void *,void *),matrix_mul_vec3(void *,void *,void *),vec_clear_128(void *),FastVecCross(void *,void *,void *),mat_get_euler_angles(void *,void *),vec_build_spherical_offset(void *,float,float,float),mat_build_rotation_toward_vector(void *,void *,void *,int,float),mat_transform_via_copy(void *,void *);
extern int func_001163B0(void),PlayMobySound(int,int,void *),coll_trace_projectile_to_impact_pal(void *,void *,void *,void *,void *,int,int,float);
extern float math_random_signed_float_range(float,float),FastAddRotations(float,float),math_random_float_range(float,float),FastCos(float),math_square(float);
extern void SpawnRandomParticlePairs_pal(void *,void *),part_spawn_flash_puffs_pal(void *,void *,float),snd_stop_voice(int),part_spawn_spark_burst_2_pal(void *,void *);
extern void *moby_spawn_directed_pal(void *,void *,void *), *projectile_create(void *,void *,void *,void *);
extern void CalculateAimedLaunchVelocity_pal(void *,void *,void *,float,float,float,float,void *);
/* Aims and fires the vehicle gun: picks a target in front, turns the barrels toward it, and
   fires bolts or charges a shot depending on the buttons held. */
void vehicle_update_gun_aiming_pal(Moby *obj)
{
    V598 pts[2]; /* [0] hit point, [1] origin */
    P598 params;
    V598 angles, matrix[3], work[8];
    int output;
    VehicleVars *rec=obj->pvars;
    char *target,*effect,*other;
    float glow_left,glow_right,old_phase_a,old_phase_b;
    moby_transform_joint_to_world(obj,0,&pts[1]);
    params=g_vehicle_gun_aim_params;
    target=SelectBestTargetInCone(&pts[1],obj->rot_rows,6.2831855f,6.2831855f,&output,0,0,0,10.0f,0.0f,0.0f,0,&params);
    if (!(g_pad_state.buttons.flags[0]&0x40)) {
        if (target) {
            qcopy(&pts[0],target+0x10);
            other=moby_get_private_value_0(target);
            if (other) {
                FastVecScale(&angles,target+0xE0,*(float *)(other + 0x10));
                FastVecAdd(&pts[0],&angles,target+0x10);
            }
            FastVecSub(rec->unk_20,&pts[0],&pts[1]);
            vec_scale_to_length(rec->unk_20,rec->unk_20,1.0f);
            invert_rotation_matrix(matrix,obj->rot_rows);
            matrix_mul_vec3(rec->unk_20,rec->unk_20,matrix);
        } else if (g_pad_state.buttons.flags[0]&0x80) {
            vec_clear_128(rec->unk_20); rec->unk_20[0]=1.0f;
        } else if (func_001163B0()%111==0 && !(g_pad_state.buttons.flags[0]&0x80)) {
            float randomAngle, elevation;
            matrix[0].q=0; matrix[0].f[2]=1.0f;
            qcopy(&work[0],rec->unk_10);
            FastVecCross(&work[1],&work[0],matrix);
            vec_scale_to_length(&work[1],&work[1],1.0f);
            FastVecCross(&work[2],&work[1],&work[0]);
            work[3].f[0]=0.0f;work[3].f[1]=0.0f;work[3].f[2]=0.0f;work[3].f[3]=1.0f;
            mat_get_euler_angles(&work[0],&angles);
            randomAngle=FastAddRotations(angles.f[2],math_random_signed_float_range(0.78539824f,1.5707965f));
            elevation = math_random_float_range(0.0f,0.4f);
            vec_build_spherical_offset(rec->unk_20,1.0f,randomAngle,elevation);
        }
    }
    if (g_pad_state.buttons.held&0xC0)
        mat_build_rotation_toward_vector(rec->unk_10,rec->unk_10,rec->unk_20,0,0.25f);
    else mat_build_rotation_toward_vector(rec->unk_10,rec->unk_10,rec->unk_20,0,0.125f);
    angles.q=0;angles.f[2]=1.0f;
    qcopy(matrix,rec->unk_10);
    FastVecCross(&matrix[1],matrix,&angles);
    vec_scale_to_length(&matrix[1],&matrix[1],1.0f);
    FastVecCross(&matrix[2],&matrix[1],matrix);
    effect=slot_get_by_index(rec->unk_6C);
    mat_transform_via_copy(effect+0x10,matrix);
    *(unsigned char *)(effect + 3)=1;
    *(float *)(effect + 0x30)=-7.83249f;
    *(float *)(effect + 0x34)=1.9025599238414737e-12f;
    *(float *)(effect + 0x38)=10014.4f;
    *(float *)(effect + 0xC)=1.0f;
    *(float *)(effect + 0x20)=1.0f; *(float *)(effect + 0x24)=1.0f; *(float *)(effect + 0x28)=1.0f; *(int *)(effect + 0x2C)=0;
    *(float *)(effect + 0x3C)=1.0f;
    if (g_pad_state.buttons.flags[0]&0x80) {
        glow_left=1.0f-math_square((FastCos(g_vehicle_gun_aim_phase_a)+1.0f)*0.5f)*0.5f;
        glow_right=1.0f-math_square((FastCos(g_vehicle_gun_aim_phase_b)+1.0f)*0.5f)*0.5f;
        effect=slot_get_by_index(rec->unk_70);
        other=slot_get_by_index(rec->unk_74);
        old_phase_a=g_vehicle_gun_aim_phase_a; old_phase_b=g_vehicle_gun_aim_phase_b;
        *(float *)(effect + 0x20)=glow_left; *(float *)(other + 0x20)=glow_right;
        g_vehicle_gun_aim_phase_a=FastAddRotations(old_phase_a,0.43982303f);
        g_vehicle_gun_aim_phase_b=FastAddRotations(g_vehicle_gun_aim_phase_b,0.43982303f);
        if (old_phase_a<0.0f && g_vehicle_gun_aim_phase_a>=0.0f) {
            moby_transform_joint_to_world(obj,2,&work[0]);
            moby_transform_joint_point(obj,2,&work[4]);
            if (target) {
                FastVecSub(&work[1],&pts[0],&work[0]);
                vec_scale_to_length(&work[1],&work[1],0.3f);
            } else vec_scale_to_length(&work[1],&work[4],0.3f);
            PlayMobySound(6,0,obj);
            SpawnRandomParticlePairs_pal(&work[0],&work[1]);
            moby_spawn_directed_pal(obj,&work[0],&work[1]);
        } else if (old_phase_b<0.0f && g_vehicle_gun_aim_phase_b>=0.0f) {
            moby_transform_joint_to_world(obj,1,&work[0]);
            moby_transform_joint_point(obj,1,&work[1]);
            if (target) {
                FastVecSub(&work[5],&pts[0],&work[0]);
                vec_scale_to_length(&work[5],&work[5],0.3f);
            } else vec_scale_to_length(&work[5],&work[1],0.3f);
            PlayMobySound(6,0,obj);
            SpawnRandomParticlePairs_pal(&work[0],&work[5]);
            moby_spawn_directed_pal(obj,&work[0],&work[5]);
        }
    } else if (g_pad_state.buttons.flags[0]&0x40) {
        float charge;
        char *slot;
        moby_transform_joint_to_world(obj,2,&work[0]);
        moby_transform_joint_to_world(obj,1,&work[1]);
        FastVecAdd(&work[2],&work[0],&work[1]);
        FastVecScale(&work[2],&work[2],0.5f);
        CalculateAimedLaunchVelocity_pal(rec,&work[2],0,1.75f,rec->charge,0.120000005f,0.0012f,obj);
        rec->unk_78=coll_trace_projectile_to_impact_pal(&work[2],rec,rec->destination,rec->normal,obj,0,0,0.0012f);
        charge=rec->charge+0.065f;
        charge = charge < 6.0f ? charge : 6.0f;
        rec->charge=charge;
        part_spawn_flash_puffs_pal(&work[2],g_default_effect_vector,charge);
        slot=g_sound_state+g_vehicle_gun_sound_voice*0x70;
        if (*(int *)(slot + 0x88)!=(int)obj || !*(unsigned char *)(slot + 0x74)) g_vehicle_gun_sound_voice=PlayMobySound(4,4,obj);
        vec_scale_to_length(rec->unk_20,rec,1.0f);
        invert_rotation_matrix(&work[3],obj->rot_rows);
        matrix_mul_vec3(rec->unk_20,rec->unk_20,&work[3]);
    }

    if (g_pad_state.pressed&0x40) {
        if (g_vehicle_gun_sound_voice!=-1) {
            char *slot=g_sound_state+g_vehicle_gun_sound_voice*0x70;
            if (*(int *)(slot + 0x88)==(int)obj && *(unsigned char *)(slot + 0x74)) snd_stop_voice(g_vehicle_gun_sound_voice);
        }
        g_vehicle_gun_sound_voice=-1;
        PlayMobySound(8,0,obj);
        moby_transform_joint_to_world(obj,2,&work[0]);
        moby_transform_joint_to_world(obj,1,&work[1]);
        FastVecAdd(&work[2],&work[0],&work[1]);
        FastVecScale(&work[2],&work[2],0.5f);
        rec->unk_78=0;rec->charge=1.75f;
        part_spawn_spark_burst_2_pal(&work[2],rec);
        projectile_create(obj,&work[0],&work[1],rec);
    }
}
