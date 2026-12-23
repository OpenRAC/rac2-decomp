#include "common.h"

typedef int TI128 __attribute__((mode(TI)));
typedef float Vec4[4] __attribute__((aligned(16)));
typedef float Mat3[12] __attribute__((aligned(16)));
typedef float Mat4[16] __attribute__((aligned(16)));
typedef union { u8 b[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; u8 *ptr[0x980]; TI128 q[0x260]; } Hero;

typedef struct {
    float timer;          /* 0x00 */
    s16 cooldown_frames;  /* 0x04 */
    s16 fire_delay;       /* 0x06 */
    s16 t8;               /* 0x08 */
    s16 tA;               /* 0x0A */
    float fC;             /* 0x0C */
    Vec4 muzzle_position; /* 0x10 */
    float f20;            /* 0x20 */
    float f24;            /* 0x24 */
    int t28;              /* 0x28 */
    float f2C;            /* 0x2C */
    Vec4 shot_direction;  /* 0x30 */
    int strong_shake;     /* 0x40 */
    int t44;              /* 0x44 */
    float f48;            /* 0x48 */
    int anim_frames;      /* 0x4C */
    int handle;           /* 0x50 */
} TurretState;

typedef struct {
    Vec4 pos;             /* 0x00: copied by the request consumer as one quadword */
    u8 *source;           /* 0x10 */
    int flags;            /* 0x14 */
    u8 b18;               /* 0x18 */
    u8 b19;               /* 0x19 */
    u16 oclass;           /* 0x1A */
    float damage;         /* 0x1C */
    int count;            /* 0x20 */
    float extra;          /* 0x24: consumed by func_002A8E20 */
} Hit;

typedef struct { u8 pad0[0x28]; int id; u8 pad2C[0x28]; float rate; u8 pad58[0x18]; float damage; u8 pad74[0x6C]; } WeaponEntry;

extern u8 g_hero_state[];
extern u8 g_pad_state[];
extern u8 g_item_slot_to_record[];
extern u8 g_hero_weapon_id_index NOT_SDA;
extern float g_strip_axis[4] NOT_SDA;
extern WeaponEntry g_weapon_l00_table[];
extern u8 g_spread_weapon_rumble_waves[];
extern u8 g_default_vector[] MACRO_ADDR;
typedef struct { u8 pad[0x160]; float f160; int pad164; int i168; int i16C; float f170; int pad174; int i178; } Shake;
extern Shake g_scalar_transition_state;
extern u8 *g_area_hit_targets[];
extern float g_euler_rotation_params[16] __attribute__((sda));
extern u16 g_effect_state_param_a __attribute__((sda));
extern u16 g_effect_state_param_b __attribute__((sda));
extern int g_effect_timer_limit_a __attribute__((sda));
extern u16 g_effect_state_param_c __attribute__((sda));
extern int g_effect_timer_limit_b __attribute__((sda));
extern float g_effect_local_pos_x __attribute__((sda));
extern float g_local_pos_y_offset __attribute__((sda));
extern float g_local_pos_z_offset __attribute__((sda));
extern int g_effect_state_param __attribute__((sda));

extern s32 FastDecTimer(s16 *);
extern int math_fast_float_d(void *);
extern int vec_fast_helper_b(void *);
extern void ref_L00_003D1D28_00(int, int);
extern int get_ammo(int);
extern int weapon_spend_ammo(int, int);
extern void hud_add_moby_marker(void *, float, u32, void *, int, float, int, float, int);
extern void cancel_hero_item_animation(void);
extern void start_equipped_item_animation(void);
extern void anim_start_blended_with_flags(void *, int, int, int, int);
extern int actuator_play_waves(void *);
extern void actuator_end_looping_waves(int);
extern float math_random_angle(void);
extern float IntToFloat(int);
extern int PlayMobySound(int, int, void *);
extern void ref_L00_003D1D28_01(void *, void *);
extern void RenderRadialRingAndQuad(u8 *);
extern void lightning_update_arcs(u8 *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern u8 *part_spawn_pulled_particle(void *, int, float, float, u32, int, int, void *, int, int, int, int);
extern void InitEffectStrips(u8 *, void *, int);
extern s32 coll_process_hit(f32, void *, s32, void *, s32);
extern void QueueMobyImpact(u8 *, Hit *);
extern int StartAttachedEffect(u8 *, int, u8 *);
extern void euler_to_matrix(void *, void *);
extern void copy_matrix3x4(void *, void *);
extern void moby_transform_joint_to_world(u8 *, int, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern float math_random_float_range(float, float);
extern void math_build_axis_angle_quat(void *, void *, float);
extern void vec_rotate_by_quaternion(void *, void *, void *);
extern float FastAddRotations(float, float);
extern int weapon_fire_damage_ray(u8 *, void *, void *, Hit *);


static inline void SetShake(float amount)
{
    g_scalar_transition_state.f160 = amount;
    g_scalar_transition_state.i168 = 30;
    g_scalar_transition_state.f170 = amount;
    g_scalar_transition_state.i178 = 30;
    g_scalar_transition_state.i16C = 0;
}

/* Per-frame update of the Blitz Cannon weapon (moby class 2801). It charges while fire is held, flashes and shakes the screen on firing, then hits nearby enemies and sends out 20 random damage bolts. */
void UpdateSpreadWeapon(u8 *self)
{
    Vec4 local_pos;
    Vec4 world_pos;
    TurretState *vars = *(TurretState **)(self + 0x68);
    int ready;
    u8 *hit_object;

    if (self[0x20] == 0) {
        self[0x20] = 1;
        vars->handle = -1;
        vars->t8 = 0;
        vars->tA = 0;
        vars->t28 = 0;
        vars->t44 = 0;
        vars->anim_frames = 0;
    }
    if (self[0x20] == 6) {
        if (FastDecTimer(&vars->cooldown_frames))
            self[0x20] = 1;
    }
    if (((Hero *)g_hero_state)->i[0x2294 / 4] == 1)
        ref_L00_003D1D28_00(0x1D, 1);
    vec_fast_helper_b(vars);
    if (((Hero *)g_hero_state)->i[0x2294 / 4] == 0x1D) {
        u32 color;
        if (vars->timer > 0.0f && get_ammo(-1))
            color = 0x600000FF;
        else
            color = 0x600FFF0F;
        hud_add_moby_marker(self, 1.3f, color, 0, 0x21, 0.0f, -1, 90.0f, 4);
    }
    if (vars->anim_frames != 0 && math_fast_float_d(&vars->anim_frames))
        cancel_hero_item_animation();
    if (self[0x42] == self[0x43] && (self[0x60] & 2))
        anim_start_blended_with_flags(self, 1, 0, 2, 0);
    /* moby/state and turret/shot are copies, and large..none are named constants, that gcse's cprop folds back:
     * they keep the insn count and the PRE expression numbers that give retail's spill slots at 0x23C-0x270. */
    {
        u8 *moby = self;
        TurretState *vars_copy = vars;
        int large = 7;
        int small = 4;
        int mode = 2;
        int variant = 3;
        int none = 0;
        ready = 1;
        if (((Hero *)g_hero_state)->i[0x2294 / 4] == 0x1D) {
            if (math_fast_float_d(&((Hero *)g_hero_state)->i[0x2534 / 4]) == 0)
                ready = 0;
        } else {
            ((Hero *)g_hero_state)->i[0x2534 / 4] = 0x28;
        }
        if (self[0x20] == 1 && ((Hero *)g_hero_state)->b[0x22BC] == 0 && vars->timer == 0.0f && ((Hero *)g_hero_state)->i[0x1240 / 4] >= 0x17 && ready) {
            if ((((Hero *)g_pad_state)->i[0x1A0 / 4] & ((Hero *)g_hero_state)->i[0x1230 / 4]) && weapon_spend_ammo(-1, 1)) {
                if (((Hero *)g_hero_state)->ptr[0x2290 / 4][0x43] == ((WeaponEntry *)((u8 *)g_weapon_l00_table + g_hero_weapon_id_index * 0xE0))->id || ((Hero *)g_hero_state)->i[0x229C / 4] != 0 || ((Hero *)g_hero_state)->h[0x24EC / 2] != 0) {
                    vars->strong_shake = 1;
                    vars->fire_delay = g_effect_state_param_a;
                } else {
                    vars->strong_shake = 0;
                    vars->fire_delay = 2;
                }
                start_equipped_item_animation();
                vars->handle = actuator_play_waves(g_spread_weapon_rumble_waves);
                anim_start_blended_with_flags(self, 2, 0, 2, 0);
                vars->anim_frames = g_effect_state_param;
                self[0x20] = 2;
                vars->fC = math_random_angle();
                vars->t8 = g_effect_state_param_b;
                vars->f20 = 1.0f / IntToFloat(vars->t8);
                vars->tA = g_effect_state_param_c;
                vars->t8 += 2;
                vars->f24 = 1.0f / IntToFloat(vars->tA);
                vars->t28 = g_effect_timer_limit_a;
                vars->f2C = 1.0f / IntToFloat(vars->t28);
                vars->t44 = g_effect_timer_limit_b;
                vars->f48 = 1.0f / IntToFloat(vars->t44);
                vars->t44 += 2;
            } else if (((Hero *)g_pad_state)->i[0x1A4 / 4] & ((Hero *)g_hero_state)->i[0x1230 / 4]) {
                PlayMobySound(5, 0, self);
            }
            if (!(((Hero *)g_pad_state)->i[0x1A0 / 4] & ((Hero *)g_hero_state)->i[0x1230 / 4]) || !get_ammo(-1) || ((Hero *)g_hero_state)->b[0x22B8] == 0) {
                if (vars->handle >= 0) {
                    actuator_end_looping_waves(vars->handle);
                    vars->handle = -1;
                }
            }
        }
        if (vars->fire_delay == 0) {
            FastDecTimer(&vars->tA);
            FastDecTimer(&vars->t8);
            math_fast_float_d(&vars->t28);
            math_fast_float_d(&vars->t44);
            if (vars->t8 != 0 || vars->tA != 0 || vars->t28 != 0 || vars->t44 != 0)
                ref_L00_003D1D28_01(RenderRadialRingAndQuad, self);
            lightning_update_arcs(self);
        }
        if (self[0x20] == 2 || self[0x20] == 3) {
            u8 *cannon = moby;
            TurretState *shot_state = vars_copy;
            if (FastDecTimer(&shot_state->fire_delay)) {
                if (cannon[0x20] == 2) {
                    cannon[0x20] = 3;
                    qcopy(shot_state->shot_direction, g_strip_axis);
                    local_pos[0] = g_effect_local_pos_x;
                    local_pos[1] = g_local_pos_y_offset - 0.25f;
                    local_pos[2] = g_local_pos_z_offset;
                    local_pos[3] = 1.0f;
                    matrix_mul_vec3(world_pos, local_pos, cannon + 0xC0);
                    FastVecAdd(world_pos, world_pos, cannon + 0x10);
                    {
                        u8 *flash = part_spawn_pulled_particle(world_pos, large, 0.4f, 8.0f, 0x80FFFFFF, mode, none, g_default_vector, 0, 0, 6, 0);
                        if (flash)
                            *(TI128 *)(flash + 0x10) = *(TI128 *)(world_pos);
                    }
                    {
                        u8 *flash = part_spawn_pulled_particle(world_pos, small, 0.5f, 12.0f, 0x3CFF1010, mode, none, g_default_vector, variant, 0, 6, 0);
                        if (flash)
                            *(TI128 *)(flash + 0x10) = *(TI128 *)(world_pos);
                    }
                    {
                        u8 *flash = part_spawn_pulled_particle(world_pos, small, 0.5f, 4.0f, 0x80FFFFFF, mode, none, g_default_vector, variant, 0, 6, 0);
                        if (flash)
                            *(TI128 *)(flash + 0x10) = *(TI128 *)(world_pos);
                    }
                    local_pos[2] = -local_pos[2];
                    matrix_mul_vec3(world_pos, local_pos, cannon + 0xC0);
                    FastVecAdd(world_pos, world_pos, cannon + 0x10);
                    {
                        u8 *flash = part_spawn_pulled_particle(world_pos, large, 0.4f, 8.0f, 0x80FFFFFF, mode, none, g_default_vector, 0, 0, 6, 0);
                        if (flash)
                            *(TI128 *)(flash + 0x10) = *(TI128 *)(world_pos);
                    }
                    {
                        u8 *flash = part_spawn_pulled_particle(world_pos, small, 0.5f, 12.0f, 0x3CFF1010, mode, none, g_default_vector, variant, 0, 6, 0);
                        if (flash)
                            *(TI128 *)(flash + 0x10) = *(TI128 *)(world_pos);
                    }
                    {
                        u8 *flash = part_spawn_pulled_particle(world_pos, small, 0.5f, 4.0f, 0x80FFFFFF, mode, none, g_default_vector, variant, 0, 6, 0);
                        if (flash)
                            *(TI128 *)(flash + 0x10) = *(TI128 *)(world_pos);
                    }
                    local_pos[2] = 0.0f;
                    local_pos[1] = g_local_pos_y_offset;
                    matrix_mul_vec3(world_pos, local_pos, cannon + 0xC0);
                    FastVecAdd(shot_state->muzzle_position, world_pos, cannon + 0x10);
                    InitEffectStrips(cannon, shot_state->muzzle_position, 0);
                    ref_L00_003D1D28_01(RenderRadialRingAndQuad, cannon);
                    PlayMobySound(0, 0, cannon);
                    if (shot_state->strong_shake)
                        SetShake(0.12f);
                    else
                        SetShake(0.06f);
                } else {
                    Hit hit;
                    Vec4 up;
                    Vec4 side;
                    Vec4 fwd;
                    Mat3 basis;
                    Mat3 inv;
                    Mat4 rotation_matrix;
                    Vec4 origin;
                    Vec4 offset;
                    u8 *hit_mobys[20];
                    int saved_hit_data[20];
                    Vec4 rot;
                    Vec4 dir;
                    Vec4 from;
                    Vec4 to;
                    int count, i, nearby_count, nearby_index, clear_index, restore_index;
                    float angle, spread;

                    cannon[0x20] = 6;
                    shot_state->cooldown_frames = 0x1C;
                    hit.flags = 0x10000;
                    hit.count = 1;
                    hit.b18 = 3;
                    hit.b19 = 2;
                    hit.oclass = *(u16 *)(cannon + 0xAA);
                    hit.damage = ((WeaponEntry *)((u8 *)g_weapon_l00_table + g_item_slot_to_record[0x1A] * 0xE0))->damage;
                    hit.source = cannon;
                    FastVecScale(local_pos, cannon + 0xD0, -1.35f);
                    FastVecAdd(local_pos, local_pos, cannon + 0x10);
                    FastVecScale(world_pos, cannon + 0xC0, 0.275f);
                    FastVecAdd(local_pos, local_pos, world_pos);
                    nearby_count = coll_process_hit(1.5f, local_pos, 1, ((Hero *)g_hero_state)->ptr[0x2290 / 4], 0);
                    for (nearby_index = 0; nearby_index < nearby_count; nearby_index++) {
                        if (g_area_hit_targets[nearby_index] != ((Hero *)g_hero_state)->ptr[0x2290 / 4]) {
                            FastVecScale(hit.pos, cannon + 0xD0, -1.5f);
                            hit.pos[3] = 5627.925f;
                            QueueMobyImpact(g_area_hit_targets[nearby_index], &hit);
                            StartAttachedEffect(g_area_hit_targets[nearby_index], 0x44, cannon);
                        }
                    }
                    euler_to_matrix(rotation_matrix, g_euler_rotation_params);
                    copy_matrix3x4(inv, rotation_matrix);
                    moby_transform_joint_to_world(cannon, 0, origin);
                    if (((Hero *)g_hero_state)->h[0x24EC / 2] == 1) {
                        FastVecScale(up, cannon + 0xD0, -1.0f);
                        FastVecScale(side, cannon + 0xC0, -1.0f);
                        FastVecScale(fwd, cannon + 0xE0, 0.1f);
                        multiply_matrix3x3(basis, cannon + 0xC0, inv);
                    } else {
                        qcopy(up, ((Hero *)g_hero_state)->b + 0x730);
                        qcopy(side, ((Hero *)g_hero_state)->b + 0x740);
                        FastVecScale(fwd, ((Hero *)g_hero_state)->b + 0x750, -0.1f);
                        multiply_matrix3x3(basis, ((Hero *)g_hero_state)->b + 0x730, inv);
                    }
                    qcopy(shot_state->shot_direction, up);
                    spread = 1.0471977f;
                    count = 0;
                    angle = 0.0f;
                    for (clear_index = 0; clear_index < 20; clear_index++) {
                        hit_mobys[clear_index] = 0;
                        saved_hit_data[clear_index] = 0;
                    }
                    for (i = 0; i < 20; i++) {
                        math_build_axis_angle_quat(rot, side, math_random_float_range(0.01f, 0.52359885f));
                        vec_rotate_by_quaternion(dir, up, rot);
                        vec_rotate_by_quaternion(offset, fwd, rot);
                        angle = FastAddRotations(math_random_float_range(spread * 0.5f, spread * 1.5f), angle);
                        math_build_axis_angle_quat(rot, up, angle);
                        vec_rotate_by_quaternion(dir, dir, rot);
                        vec_rotate_by_quaternion(offset, offset, rot);
                        FastVecScale(dir, dir, 38.0f);
                        FastVecAdd(from, origin, offset);
                        FastVecAdd(to, from, dir);
                        hit_object = ((u8 *)weapon_fire_damage_ray(cannon, from, to, &hit));
                        if (hit_object) {
                            saved_hit_data[count] = *(int *)(hit_object + 0x98);
                            hit_mobys[count] = hit_object;
                            *(int *)(hit_object + 0x98) = 0;
                            count++;
                        }
                    }
                    for (restore_index = 0; restore_index < count; restore_index++)
                        *(int *)(hit_mobys[restore_index] + 0x98) = saved_hit_data[restore_index];
                    {
                        WeaponEntry *entry = (WeaponEntry *)((u8 *)g_weapon_l00_table + g_item_slot_to_record[0x1A] * 0xE0);
                        shot_state->timer = 1.0f / entry->rate;
                    }
                }
            }
        }
    }
}
