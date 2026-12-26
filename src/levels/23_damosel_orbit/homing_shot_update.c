#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselOrbitHomingShotVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 timer;
    /* 0x18 */ void *unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 pad_20[0xC];
    /* 0x2C */ void *target;
    /* 0x30 */ f32 unk_30[4];
} DamoselOrbitHomingShotVars;

typedef int TI16 __attribute__((mode(TI)));

extern int PlayMobySound(int, int, u8 *);

extern void DeleteMoby(u8 *object);

/* the steering constants of the homing shot */
extern float g_homing_shot_param_a __attribute__((sda));

extern float g_homing_shot_param_b __attribute__((sda));

extern float g_homing_shot_param_c __attribute__((sda));

extern float g_homing_shot_param_d __attribute__((sda));

extern float g_homing_l23_shot_quat_scale __attribute__((sda));

extern float g_homing_shot_vec_scale __attribute__((sda));

/* Absolute scalar view; the surrounding object extent is unqualified. */
extern float g_mothership_state_param_a[] __attribute__((sda));

extern u8 g_zero_l23_vec[] __attribute__((sda));

/* the last hit reported by the collision query */
typedef struct {
    u8 pad[0x18];
    u8 *f18;
    s32 f1C;
    TI16 f20;
} L23Hit;

extern L23Hit g_last_ray_hit;

/* the record the collision query and the damage call read */
typedef struct {
    float v[4] __attribute__((aligned(16)));
    u8 *obj;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    float f1C;
    s32 f20;
} L23Rec;

extern void gravity_get_up_direction(void *, void *, s32);

extern float ApproachValue(float *, float, float);

extern void vec_scale_to_length(void *, void *, float);

extern void FastVecCross(void *, void *, void *);

extern void FastVecScale(void *, void *, float);

extern float FastVecLength(void *);

extern float square_root(float);

extern void quaternion_to_rotation_basis(void *, void *);

extern void multiply_matrix3x3(void *, void *, void *);

extern void FastVecAdd(void *, void *, void *);

extern void FastVecSub(void *, void *, void *);

extern float FastVecDot(void *, void *);

extern float math_random_float_range(float, float);

extern s32 math_random_int_below(s32);

extern void vec_random_direction(void *, float, float);

extern s32 CollLine(void *, void *, s32, s32, void *);

extern s32 fast_dec_word_timer(void *);

extern void SpawnExplosionEffects(u8 *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                          float, float, float, float, float, float, float);

extern int coll_process_hit(void *, s32, s32, void *, float);

extern void vec_turn_toward_target(void *, void *, void *, void *, void *, void *, float, float, float, float);

/* EE ABI: retain integer and float argument order within their register banks. */
extern void *part_spawn_gravity_fade(void *, void *, s32, s32, s32, s32, s32, float, float, float, s32);

/* Per-frame update of a homing shot. It steers toward its target, leaves a spark trail,
   and blows up when it hits something or flies out of the level. */
void homing_l23_shot_update(Moby *obj) {
    float up[4] __attribute__((aligned(16)));
    float vel[4] __attribute__((aligned(16)));
    float mtx[12] __attribute__((aligned(16)));
    float quat[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float vec_a[4] __attribute__((aligned(16)));
    float vec_b[4] __attribute__((aligned(16)));
    float vec_c[4] __attribute__((aligned(16)));
    L23Rec rec;
    DamoselOrbitHomingShotVars *vars;
    u8 *hit;
    Moby *other;
    float quat_len;
    float spark_size;
    s32 color_rand;
    s32 hit_boss;
    u16 other_class;

    obj->flags &= 0xFFBE;
    vars = obj->pvars;
    gravity_get_up_direction(obj->position, up, 0);
    ApproachValue(&vars->unk_1C, 2.3333335f, 0.055555556f);
    vec_scale_to_length(vel, obj->rot_rows, vars->unk_1C);
    vec_scale_to_length(axis, up, 1.0f);
    FastVecCross(quat, obj->rot_rows[2], axis);
    FastVecScale(quat, quat, g_homing_l23_shot_quat_scale * 0.5f);
    quat_len = FastVecLength(quat);
    quat[3] = -square_root(1.0f - quat_len * quat_len);
    quaternion_to_rotation_basis(quat, mtx);
    multiply_matrix3x3(obj->rot_rows, mtx, obj->rot_rows);
    if (vars->unk_18 != 0) {
        if (((u8 *)vars)[0x28] != 0) {
            FastVecScale(vec_c, ((u8 *)vars->unk_18) + 0xE0, g_homing_shot_vec_scale);
            FastVecAdd(vec_b, ((u8 *)vars->unk_18) + 0x10, vec_c);
            vec_turn_toward_target(obj->position, obj->rot_rows, vec_b, (u8 *)vars + 0x20, up, vec_a,
                              g_homing_shot_param_a, g_homing_shot_param_b, 0.0f, g_homing_shot_param_d);
            vec_scale_to_length(obj->rot_rows, obj->rot_rows, 1.0f);
            FastVecScale(vel, obj->rot_rows, vars->unk_1C);
        } else if (((u8 *)vars)[0x29] != 0) {
            if (vars->timer < 0x91) {
                FastVecSub(vec_a, obj->position, vars->target);
                if (FastVecDot(vec_a, vel) < 0.0f) {
                    vec_turn_toward_target(obj->position, obj->rot_rows, vars->target, (u8 *)vars + 0x20, up, vec_b,
                                      g_homing_shot_param_a, g_homing_shot_param_b, 0.0f, g_homing_shot_param_c);
                    vec_scale_to_length(obj->rot_rows, obj->rot_rows, 1.0f);
                    FastVecScale(vel, obj->rot_rows, vars->unk_1C);
                }
            }
        } else {
            FastVecScale(vel, vars->unk_30, vars->unk_1C);
            vec_scale_to_length(vec_a, vel, 1.0f);
            qcopy(obj->rot_rows, vec_a);
        }
    }
    qcopy(vec_b, obj->position);
    FastVecScale(vec_c, vel, 0.7f);
    spark_size = math_random_float_range(0.1f, 0.3f);
    color_rand = math_random_int_below(0xFF);
    vec_random_direction(vec_a, 0.0f, 0.1f);
    FastVecAdd(vec_a, vec_a, vec_b);
    part_spawn_gravity_fade(vec_a, g_zero_l23_vec, 0xF, 0x808080, color_rand, 0x20, 0, spark_size * 210000.0f, spark_size * 42000.0f, 0.0f, 0);
    FastVecAdd(vec_b, vec_b, vec_c);
    qcopy(vec_a, obj->position);
    FastVecAdd(obj->position, obj->position, vel);
    if (obj->position[0] < 0.0f || obj->position[1] < 0.0f || obj->position[2] < 0.0f) {
        DeleteMoby(obj);
        return;
    }
    rec.obj = obj;
    rec.flags = 0x8B0003;
    rec.f1C = g_mothership_state_param_a[0];
    rec.f20 = 0;
    rec.b18 = 3;
    rec.b19 = 3;
    rec.h1A = (u16)obj->oclass;
    if (obj->unk_BC == 0 && CollLine(vec_a, obj->position, 0x10, vars->unk_10, &rec) != 0) {
        hit = g_last_ray_hit.f18;
        if (hit != 0) {
            if (hit != obj->parent) {
                obj->unk_BC = 2;
                qcopy(obj->position, &g_last_ray_hit.f20);
            }
        } else if (g_last_ray_hit.f1C > 0) {
            obj->unk_BC = 1;
            qcopy(obj->position, &g_last_ray_hit.f20);
        }
        hit_boss = 0;
        other = g_last_ray_hit.f18;
        if (other != 0) {
            other_class = (u16)other->oclass;
            if (other_class == 0xF7E /* moby class 3966 */ || other_class == MOBY_CLASS_MOTHERSHIP_BOSS_PART || (s16)other_class == 0x120F /* moby class 4623 */) {
                PlayMobySound(2, 0, obj);
                hit_boss = 1;
            }
        }
        if (hit_boss == 0) {
            PlayMobySound(0, 0, obj);
        }
    } else if (fast_dec_word_timer((u8 *)vars + 0x14) != 0) {
        DeleteMoby(obj);
        return;
    }
    if (obj->unk_BC != 0) {
        SpawnExplosionEffects(obj, g_zero_l23_vec, 0, 2, 1, 4, -1, 0, 0, -1, 0, 0x810001,
                      0.0f, 0.0f, 1.5f, 1.0f, 9.0f, 1.0f, 15.0f);
        coll_process_hit(obj->position, 0, vars->unk_10, &rec, 2.0f);
        DeleteMoby(obj);
    }
}
