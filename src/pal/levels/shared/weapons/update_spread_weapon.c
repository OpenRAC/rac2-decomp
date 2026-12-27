/* UpdateSpreadWeapon_pal, the PAL copy of UpdateSpreadWeapon: the same C, with the 50 Hz scale on the
 * tuning delays and timers, whose globals are read as whole words. */
#include "common.h"
#include "units.h"
#include "pal_frames.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "game/hero.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/moby.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "game/render.h"

typedef float AlignedFloat4[4] __attribute__((aligned(16)));
typedef float Mat3[12] __attribute__((aligned(16)));
typedef float Mat4[16] __attribute__((aligned(16)));
typedef union { u8 b[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; u8 *ptr[0x980]; VecQuad q[0x260]; } HeroView;

typedef struct {
    float timer;          /* 0x00 */
    s16 t4;               /* 0x04 */
    s16 t6;               /* 0x06 */
    s16 t8;               /* 0x08 */
    s16 tA;               /* 0x0A */
    float fC;             /* 0x0C */
    AlignedFloat4 v10; /* 0x10 */
    float f20;            /* 0x20 */
    float f24;            /* 0x24 */
    int t28;              /* 0x28 */
    float f2C;            /* 0x2C */
    AlignedFloat4 q30; /* 0x30 */
    int t40;              /* 0x40 */
    int t44;              /* 0x44 */
    float f48;            /* 0x48 */
    int t4C;              /* 0x4C */
    int handle;           /* 0x50 */
} TurretState;

typedef struct {
    AlignedFloat4 pos;             /* 0x00: copied by the request consumer as one quadword */
    u8 *source;           /* 0x10 */
    int flags;            /* 0x14 */
    u8 b18;               /* 0x18 */
    u8 b19;               /* 0x19 */
    u16 oclass;           /* 0x1A */
    float damage;         /* 0x1C */
    int count;            /* 0x20 */
    float extra;          /* 0x24: consumed by QueueMobyImpact */
} SpreadWeaponHit;

extern u8 g_hero_weapon_id_index NOT_SDA;
extern u8 g_spread_weapon_rumble_waves[];
extern Vec4 g_zero_vector_l00 MACRO_ADDR;
extern CameraSystem g_camera_l00;
extern Moby *g_nearby_mobys_l00[];
extern float g_euler_rotation_params[16] __attribute__((sda));
extern int g_effect_state_param_a __attribute__((sda));
extern int g_effect_state_param_b __attribute__((sda));
extern int g_effect_timer_limit_a __attribute__((sda));
extern int g_effect_state_param_c __attribute__((sda));
extern int g_effect_timer_limit_b __attribute__((sda));
extern float g_effect_local_pos_x __attribute__((sda));
extern float g_local_pos_y_offset __attribute__((sda));
extern float g_local_pos_z_offset __attribute__((sda));
extern int g_effect_state_param __attribute__((sda));

extern int hero_set_move_state_l00_pal(int, int);
extern void hud_add_moby_marker(void *, float, u32, void *, int, float, int, float, int);
extern void cancel_hero_item_animation_pal(void);
extern void start_equipped_item_animation_pal(void);
extern void RenderRadialRingAndQuad_pal(u8 *);
extern void lightning_update_arcs_pal(u8 *);
extern u8 *part_spawn_pulled_particle(void *, int, float, float, u32, int, int, void *, int, int, int, int);
extern void InitEffectStrips_pal(u8 *, void *, int);
extern s32 coll_process_hit(f32, void *, s32, void *, s32);
extern int StartAttachedEffect_pal(u8 *, int, u8 *);
extern int weapon_fire_damage_ray_pal(u8 *, void *, void *, SpreadWeaponHit *);

static inline void SetShake(float amount)
{
    g_camera_l00.shake[0].amplitude = amount;
    g_camera_l00.shake[0].frames = 25;
    g_camera_l00.shake[1].amplitude = amount;
    g_camera_l00.shake[1].frames = 25;
    g_camera_l00.shake[0].frames_max = 0;
}

void UpdateSpreadWeapon_pal(Moby *self)
{
    AlignedFloat4 local_pos;
    AlignedFloat4 world_pos;
    TurretState *vars = self->pvars;
    int ready;
    u8 *hit_object;

    if (self->state == 0) {
        self->state = 1;
        vars->handle = -1;
        vars->t8 = 0;
        vars->tA = 0;
        vars->t28 = 0;
        vars->t44 = 0;
        vars->t4C = 0;
    }
    if (self->state == 6) {
        if (FastDecTimer(&vars->t4))
            self->state = 1;
    }
    if (g_hero.state.current == HERO_STATE_LOOK)
        hero_set_move_state_l00_pal(0x1D, 1);
    fast_dec_float_timer(vars);
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        u32 color;
        if (vars->timer > 0.0f && get_ammo(-1))
            color = 0x600000FF;
        else
            color = 0x600FFF0F;
        hud_add_moby_marker(self, 1.3f, color, 0, 0x21, 0.0f, -1, 90.0f, 4);
    }
    if (vars->t4C != 0 && fast_dec_word_timer(&vars->t4C))
        cancel_hero_item_animation_pal();
    if (self->seq == self->next_seq && (self->anim_flags & MOBY_ANIM_ENDED))
        anim_start_blended_with_flags(self, 1, 0, 2, 0);
    /* moby/state and turret/shot are copies, and large..none are named constants, that gcse's cprop folds back:
     * they keep the insn count and the PRE expression numbers that give retail's spill slots at 0x23C-0x270. */
    {
        Moby *moby = self;
        TurretState *vars_copy = vars;
        int large = 6;
        int small = 3;
        int mode = 2;
        int variant = 3;
        int none = 0;
        ready = 1;
        if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
            if (fast_dec_word_timer(&g_hero.weapon_cooldown) == 0)
                ready = 0;
        } else {
            g_hero.weapon_cooldown = 0x21;
        }
        if (self->state == 1 && g_hero.item_use_locked == 0 && vars->timer == 0.0f && g_hero.items[0].ready_frames >= 0x13 && ready) {
            if ((g_pad_state.held & g_hero.items[0].button_mask) && weapon_spend_ammo(-1, 1)) {
                if (g_hero.moby->next_seq == (&g_weapon_table_l00[g_hero_weapon_id_index])->fire_anim || g_hero.state.control_mode != HERO_MODE_IDLE || g_hero.item_near_wall != 0) {
                    vars->t6 = PAL_FRAMES(g_effect_state_param_a);
                    vars->t40 = 1;
                } else {
                    vars->t6 = 2;
                    vars->t40 = 0;
                }
                start_equipped_item_animation_pal();
                vars->handle = actuator_play_waves(g_spread_weapon_rumble_waves);
                anim_start_blended_with_flags(self, 2, 0, 2, 0);
                vars->t4C = PAL_FRAMES(g_effect_state_param);
                self->state = 2;
                vars->fC = math_random_angle();
                vars->t8 = PAL_FRAMES(g_effect_state_param_b);
                vars->f20 = 1.0f / IntToFloat(vars->t8);
                vars->t8 += 2;
                vars->tA = PAL_FRAMES(g_effect_state_param_c);
                vars->f24 = 1.0f / IntToFloat(vars->tA);
                vars->t28 = PAL_FRAMES(g_effect_timer_limit_a);
                vars->f2C = 1.0f / IntToFloat(vars->t28);
                vars->t44 = PAL_FRAMES(g_effect_timer_limit_b);
                vars->f48 = 1.0f / IntToFloat(vars->t44);
                vars->t44 += 2;
            } else if (g_pad_state.pressed & g_hero.items[0].button_mask) {
                PlayMobySound(5, 0, self);
            }
            if (!(g_pad_state.held & g_hero.items[0].button_mask) || !get_ammo(-1) || g_hero.item_anim_active == 0) {
                if (vars->handle >= 0) {
                    actuator_end_looping_waves(vars->handle);
                    vars->handle = -1;
                }
            }
        }
        if (vars->t6 == 0) {
            FastDecTimer(&vars->tA);
            FastDecTimer(&vars->t8);
            fast_dec_word_timer(&vars->t28);
            fast_dec_word_timer(&vars->t44);
            if (vars->t8 != 0 || vars->tA != 0 || vars->t28 != 0 || vars->t44 != 0)
                gfx_register_overlay_draw_callback(RenderRadialRingAndQuad_pal, self);
            lightning_update_arcs_pal(self);
        }
        if (self->state == 2 || self->state == 3) {
            Moby *cannon = moby;
            TurretState *shot_state = vars_copy;
            if (FastDecTimer(&shot_state->t6)) {
                if (cannon->state == 2) {
                    cannon->state = 3;
                    qcopy(shot_state->q30, g_hero.facing);
                    local_pos[0] = g_effect_local_pos_x;
                    local_pos[1] = g_local_pos_y_offset - 0.25f;
                    local_pos[2] = g_local_pos_z_offset;
                    local_pos[3] = 1.0f;
                    matrix_mul_vec3(world_pos, local_pos, cannon->rot_rows);
                    FastVecAdd(world_pos, world_pos, cannon->position);
                    {
                        u8 *flash = part_spawn_pulled_particle(world_pos, large, 0.4f, 8.0f, 0x80FFFFFF, 2, 0, &g_zero_vector_l00, 0, 0, 6, 0);
                        if (flash)
                            vec_copy((flash + 0x10), (world_pos));
                    }
                    {
                        u8 *flash = part_spawn_pulled_particle(world_pos, small, 0.5f, 12.0f, 0x3CFF1010, 2, 0, &g_zero_vector_l00, 3, 0, 6, 0);
                        if (flash)
                            vec_copy((flash + 0x10), (world_pos));
                    }
                    {
                        u8 *flash = part_spawn_pulled_particle(world_pos, small, 0.5f, 4.0f, 0x80FFFFFF, 2, 0, &g_zero_vector_l00, 3, 0, 6, 0);
                        if (flash)
                            vec_copy((flash + 0x10), (world_pos));
                    }
                    local_pos[2] = -local_pos[2];
                    matrix_mul_vec3(world_pos, local_pos, cannon->rot_rows);
                    FastVecAdd(world_pos, world_pos, cannon->position);
                    {
                        u8 *flash = part_spawn_pulled_particle(world_pos, large, 0.4f, 8.0f, 0x80FFFFFF, 2, 0, &g_zero_vector_l00, 0, 0, 6, 0);
                        if (flash)
                            vec_copy((flash + 0x10), (world_pos));
                    }
                    {
                        u8 *flash = part_spawn_pulled_particle(world_pos, small, 0.5f, 12.0f, 0x3CFF1010, 2, 0, &g_zero_vector_l00, 3, 0, 6, 0);
                        if (flash)
                            vec_copy((flash + 0x10), (world_pos));
                    }
                    {
                        u8 *flash = part_spawn_pulled_particle(world_pos, small, 0.5f, 4.0f, 0x80FFFFFF, 2, 0, &g_zero_vector_l00, 3, 0, 6, 0);
                        if (flash)
                            vec_copy((flash + 0x10), (world_pos));
                    }
                    local_pos[2] = 0.0f;
                    local_pos[1] = g_local_pos_y_offset;
                    matrix_mul_vec3(world_pos, local_pos, cannon->rot_rows);
                    FastVecAdd(shot_state->v10, world_pos, cannon->position);
                    InitEffectStrips_pal(cannon, shot_state->v10, 0);
                    gfx_register_overlay_draw_callback(RenderRadialRingAndQuad_pal, cannon);
                    PlayMobySound(0, 0, cannon);
                    if (shot_state->t40)
                        SetShake(0.12f);
                    else
                        SetShake(0.06f);
                } else {
                    SpreadWeaponHit hit;
                    AlignedFloat4 up;
                    AlignedFloat4 side;
                    AlignedFloat4 fwd;
                    Mat3 basis;
                    Mat3 inv;
                    Mat4 rotation_matrix;
                    AlignedFloat4 origin;
                    AlignedFloat4 offset;
                    u8 *hit_mobys[20];
                    int saved_hit_data[20];
                    AlignedFloat4 rot;
                    AlignedFloat4 dir;
                    AlignedFloat4 from;
                    AlignedFloat4 to;
                    int count, i, nearby_count, nearby_index, clear_index, restore_index;
                    float angle, spread;

                    cannon->state = 6;
                    shot_state->t4 = 0x17;
                    hit.flags = 0x10000;
                    hit.count = 1;
                    hit.b18 = 3;
                    hit.b19 = 2;
                    hit.oclass = cannon->oclass;
                    hit.damage = (&g_weapon_table_l00[g_item_slot_to_record[ITEM_BLITZ_GUN]])->damage;
                    hit.source = cannon;
                    FastVecScale(local_pos, cannon->rot_rows[1], -1.35f);
                    FastVecAdd(local_pos, local_pos, cannon->position);
                    FastVecScale(world_pos, cannon->rot_rows, 0.275f);
                    FastVecAdd(local_pos, local_pos, world_pos);
                    nearby_count = coll_process_hit(1.5f, local_pos, 1, g_hero.moby, 0);
                    for (nearby_index = 0; nearby_index < nearby_count; nearby_index++) {
                        if (g_nearby_mobys_l00[nearby_index] != g_hero.moby) {
                            FastVecScale(hit.pos, cannon->rot_rows[1], -1.5f);
                            hit.pos[3] = 5627.925f;
                            QueueMobyImpact(g_nearby_mobys_l00[nearby_index], &hit);
                            StartAttachedEffect_pal(g_nearby_mobys_l00[nearby_index], 0x44, cannon);
                        }
                    }
                    euler_to_matrix(rotation_matrix, g_euler_rotation_params);
                    copy_matrix3x4(inv, rotation_matrix);
                    moby_transform_joint_to_world(cannon, 0, origin);
                    if (g_hero.item_near_wall == 1) {
                        FastVecScale(up, cannon->rot_rows[1], -1.0f);
                        FastVecScale(side, cannon->rot_rows, -1.0f);
                        FastVecScale(fwd, cannon->rot_rows[2], 0.1f);
                        multiply_matrix3x3(basis, cannon->rot_rows, inv);
                    } else {
                        qcopy(up, g_hero.facing - 12);
                        qcopy(side, ((HeroView *)&g_hero)->b + 0x740);
                        FastVecScale(fwd, ((HeroView *)&g_hero)->b + 0x750, -0.1f);
                        multiply_matrix3x3(basis, g_hero.facing - 12, inv);
                    }
                    qcopy(shot_state->q30, up);
                    spread = DEG(60);
                    count = 0;
                    angle = 0.0f;
                    for (clear_index = 0; clear_index < 20; clear_index++) {
                        hit_mobys[clear_index] = 0;
                        saved_hit_data[clear_index] = 0;
                    }
                    for (i = 0; i < 20; i++) {
                        math_build_axis_angle_quat(rot, side, math_random_float_range(0.01f, DEG(30)));
                        vec_rotate_by_quaternion(dir, up, rot);
                        vec_rotate_by_quaternion(offset, fwd, rot);
                        angle = FastAddRotations(math_random_float_range(spread * 0.5f, spread * 1.5f), angle);
                        math_build_axis_angle_quat(rot, up, angle);
                        vec_rotate_by_quaternion(dir, dir, rot);
                        vec_rotate_by_quaternion(offset, offset, rot);
                        FastVecScale(dir, dir, 38.0f);
                        FastVecAdd(from, origin, offset);
                        FastVecAdd(to, from, dir);
                        hit_object = ((u8 *)weapon_fire_damage_ray_pal(cannon, from, to, &hit));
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
                        WeaponRow *entry = &g_weapon_table_l00[g_item_slot_to_record[ITEM_BLITZ_GUN]];
                        shot_state->timer = 1.0f / entry->shots_per_second;
                    }
                }
            }
        }
    }
}
