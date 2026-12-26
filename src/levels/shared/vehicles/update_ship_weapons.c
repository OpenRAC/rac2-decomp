#include "common.h"
#include "structs/ship_item.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/save.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateShipWeaponsVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s16 timer_08;
    /* 0x0A */ s16 timer_0A;
    /* 0x0C */ u8 pad_0C[0xC];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ s32 timer_34;
    /* 0x38 */ u8 pad_38[0x70];
    /* 0xA8 */ s16 timer_A8;
    /* 0xAA */ u8 pad_AA[0x162];
    /* 0x20C */ s32 timer_20C;
    /* 0x210 */ s32 timer_210;
    /* 0x214 */ s32 unk_214;
    /* 0x218 */ s32 timer_218;
} UpdateShipWeaponsVars;

extern int g_feltzin_mission_index, g_pad_pressed_flags[], g_ship_mode_words[];
extern ShipItem g_ship_items_l05[];
extern char g_sound_state[],g_ship_l05_rumble_waves[];
extern float g_ship_aim_length __attribute__((sda)), g_ship_muzzle_speed __attribute__((sda));
extern unsigned short g_ship_shot_var_half_a __attribute__((sda)),g_ship_shot_var_half_b __attribute__((sda)),g_ship_shot_var_half_c __attribute__((sda));
extern int g_ship_shot_var_word_a __attribute__((sda)),g_ship_shot_var_word_b __attribute__((sda)),g_ship_shot_voice_id __attribute__((sda));
extern float g_ship_muzzle_left_offset __attribute__((sda)),g_ship_muzzle_right_offset __attribute__((sda)),g_ship_muzzle_left_alt_offset __attribute__((sda)),g_ship_muzzle_right_alt_offset __attribute__((sda));
/* The sound call and the four spawners below return a value this function ignores. Declaring them
   void changes the code: their call_value is what ends the zero register's dependence on the later
   `v0 = 5`, which orders each clear's por after its constant and keeps the upgrade test in v1. */
extern void slot_subtract_value_clamped(int,int);
extern char *moby_spawn_shot_effect(void *,void *,float,void *,int,int,int,int,int);
extern char *space_shot_spawn_by_kind(void *,void *,int,void *,int),*space_shot_spawn(void *,void *,int,void *,int),*projectile_spawn_with_target(void *,void *,int,void *,int,int),*projectile_l05_spawn(void *,void *,int,void *,int);
extern int actuator_play_waves(void *);
/* Fires the ship's weapons for one frame: a pair of shots on input bit 0x40, four weapons on
   input bit 0x20, each behind its own timer, and a held weapon on 0x80, whose ammunition
   recharges every third frame while it is released. */
/* Fires the ship's guns when the player presses fire. This covers the twin shots, the four special weapons and the held beam with its ammo recharge. */
void UpdateShipWeapons(Moby *moby, char *driver)
{
    Vec4 aim, base, muzzle_left, shot_dir, muzzle_right, kick;
    char *driverState = *(char **)((u8 *)driver + 0x70);
    UpdateShipWeaponsVars *vars = moby->pvars;
    Moby *shot;
    int mode, index;

    if (*(short *)((u8 *)driverState + 0xd8) && (g_feltzin_mission_index & 1))
        return;

    if (FastDecTimer(&vars->timer_08) && (g_pad_pressed_flags[0] & 0x40)) {
        vars->timer_08 = g_ship_shot_var_half_a;
        FastVecSub(&aim, vars->unk_20, driver + 0x30);
        vec_scale_to_length(&aim, &aim, g_ship_aim_length);
        FastVecAdd(&base, &aim, driver + 0x30);
        mode = g_ship_mode_words[0];
        if (mode)
            matrix_mul_vec3(&muzzle_left, &g_ship_muzzle_left_alt_offset, moby->rot_rows);
        else
            matrix_mul_vec3(&muzzle_left, &g_ship_muzzle_left_offset, moby->rot_rows);
        FastVecAdd(&muzzle_left, &muzzle_left, moby->position);
        FastVecSub(&shot_dir, &base, &muzzle_left);
        PlayMobySound(3, 0, moby);
        shot = moby_spawn_shot_effect(moby, &muzzle_left, -1.0f, &shot_dir, 0x2020ff, 0x20207f, 0, mode, 0);
        if (shot) {
            char *shot_vars = shot->pvars;
            *(int *)((u8 *)shot_vars + 0x28) = 0;
            *(float *)((u8 *)shot_vars + 0x10) += *(float *)((u8 *)driverState + 0x30);
            *(float *)((u8 *)shot_vars + 0x14) += *(float *)((u8 *)driverState + 0x34);
            *(float *)((u8 *)shot_vars + 0x18) += *(float *)((u8 *)driverState + 0x38);
            if (mode) {
                FastVecScale(&muzzle_right, moby->rot_rows[1], g_ship_muzzle_speed * 0.01666666753590107f);
                FastVecAdd(shot_vars + 0x10, shot_vars + 0x10, &muzzle_right);
            }
        }
        if (mode)
            matrix_mul_vec3(&muzzle_right, &g_ship_muzzle_right_alt_offset, moby->rot_rows);
        else
            matrix_mul_vec3(&muzzle_right, &g_ship_muzzle_right_offset, moby->rot_rows);
        FastVecAdd(&muzzle_right, &muzzle_right, moby->position);
        FastVecSub(&shot_dir, &base, &muzzle_right);
        shot = moby_spawn_shot_effect(moby, &muzzle_right, 1.0f, &shot_dir, 0x2020ff, 0x20207f, 0, mode, 0);
        if (shot) {
            char *shot_vars = shot->pvars;
            *(int *)((u8 *)shot_vars + 0x28) = 0;
            *(float *)((u8 *)shot_vars + 0x10) += *(float *)((u8 *)driverState + 0x30);
            *(float *)((u8 *)shot_vars + 0x14) += *(float *)((u8 *)driverState + 0x34);
            *(float *)((u8 *)shot_vars + 0x18) += *(float *)((u8 *)driverState + 0x38);
            if (mode) {
                FastVecScale(&kick, moby->rot_rows[1], -(g_ship_muzzle_speed * 0.01666666753590107f));
                FastVecAdd(shot_vars + 0x10, shot_vars + 0x10, &kick);
            }
        }
    }

    {
        int slot = slot_find_active_in_chain(SHIP_ITEM_MISSILE);
        if (slot >= 0 && g_ship_items_l05[slot].ammo != 0 && FastDecTimer(&vars->timer_0A)
            && (g_pad_pressed_flags[0] & 0x20)) {
            slot_subtract_value_clamped(SHIP_ITEM_MISSILE, 1);
            aim.q = 0;
            aim.f[2] = -0.1f;
            aim.f[3] = 1.0f;
            matrix_mul_vec3(&base, &aim, moby->rot_rows);
            FastVecAdd(&base, &base, moby->position);
            PlayMobySound(2, 0, moby);
            space_shot_spawn_by_kind(&base, moby->rot_rows, vars->unk_18, moby, g_ship_items_l05[SHIP_ITEM_MISSILE_2].is_active);
            vars->timer_0A = g_ship_shot_var_half_b;
            vars->timer_218 = 5;
        }
    }

    {
        int slot = slot_find_active_in_chain(SHIP_ITEM_MINE);
        if (slot >= 0 && g_ship_items_l05[slot].ammo != 0 && FastDecTimer(&vars->timer_A8)
            && (g_pad_pressed_flags[0] & 0x20)) {
            slot_subtract_value_clamped(SHIP_ITEM_MINE, 1);
            aim.q = 0;
            aim.f[2] = -0.1f;
            aim.f[3] = 1.0f;
            matrix_mul_vec3(&base, &aim, moby->rot_rows);
            FastVecAdd(&base, &base, moby->position);
            PlayMobySound(2, 0, moby);
            space_shot_spawn(&base, moby->rot_rows, vars->unk_18, moby, g_ship_items_l05[SHIP_ITEM_MINE_2].is_active);
            vars->timer_A8 = g_ship_shot_var_half_c;
            vars->timer_218 = 5;
        }
    }

    {
        int slot = slot_find_active_in_chain(SHIP_ITEM_TORPEDO);
        if (slot >= 0 && g_ship_items_l05[slot].ammo != 0 && fast_dec_word_timer(&vars->timer_20C)
            && (g_pad_pressed_flags[0] & 0x20)) {
            slot_subtract_value_clamped(SHIP_ITEM_TORPEDO, 1);
            aim.q = 0;
            aim.f[2] = -0.2f;
            aim.f[3] = 1.0f;
            matrix_mul_vec3(&base, &aim, moby->rot_rows);
            FastVecAdd(&base, &base, moby->position);
            PlayMobySound(2, 0, moby);
            projectile_spawn_with_target(&base, moby->rot_rows, vars->unk_18, moby, g_ship_items_l05[SHIP_ITEM_TORPEDO_2].is_active, 1);
            if (g_ship_items_l05[SHIP_ITEM_TORPEDO_2].is_active) {
                muzzle_left.q = 0;
                muzzle_left.f[1] = -0.275f;
                muzzle_left.f[3] = 1.0f;
                matrix_mul_vec3(&base, &muzzle_left, moby->rot_rows);
                FastVecAdd(&base, &base, moby->position);
                projectile_spawn_with_target(&base, moby->rot_rows, vars->unk_18, moby, g_ship_items_l05[SHIP_ITEM_TORPEDO_2].is_active, 0);
                shot_dir.q = 0;
                shot_dir.f[1] = 0.275f;
                shot_dir.f[3] = 1.0f;
                matrix_mul_vec3(&base, &shot_dir, moby->rot_rows);
                FastVecAdd(&base, &base, moby->position);
                projectile_spawn_with_target(&base, moby->rot_rows, vars->unk_18, moby, g_ship_items_l05[SHIP_ITEM_TORPEDO_2].is_active, 0);
            }
            vars->timer_20C = g_ship_shot_var_word_a;
            vars->timer_218 = 7;
        }
    }

    {
        int slot = slot_find_active_in_chain(SHIP_ITEM_NUKE);
        if (slot >= 0 && g_ship_items_l05[slot].ammo != 0 && fast_dec_word_timer(&vars->timer_210)
            && (g_pad_pressed_flags[0] & 0x20)) {
            slot_subtract_value_clamped(SHIP_ITEM_NUKE, 1);
            aim.q = 0;
            aim.f[2] = -0.1f;
            aim.f[3] = 1.0f;
            matrix_mul_vec3(&base, &aim, moby->rot_rows);
            FastVecAdd(&base, &base, moby->position);
            PlayMobySound(2, 0, moby);
            projectile_l05_spawn(&base, moby->rot_rows, vars->unk_18, moby, 0);
            vars->timer_210 = g_ship_shot_var_word_b;
            vars->timer_218 = 10;
        }
    }

    index = slot_find_active_in_chain(SHIP_ITEM_BOOST);
    if (index >= 0 && g_ship_items_l05[index].ammo != 0 && (g_pad_pressed_flags[0] & 0x80)) {
        char *shot_vars = (char *)(g_ship_shot_voice_id * 112 + (int)g_sound_state);
        if (*(char **)((u8 *)shot_vars + 0x88) != moby || !*(unsigned char *)((u8 *)shot_vars + 0x74))
            g_ship_shot_voice_id = snd_play_from_class_bank(0x11, 4, moby, 0xfbf);
        if (++vars->timer_34 >= 8) {
            vars->timer_34 = 8;
            fast_dec_word_timer(&g_ship_items_l05[index].ammo);
        }
    } else {
        if (g_ship_shot_voice_id != -1) {
            char *shot_vars = (char *)(g_ship_shot_voice_id * 112 + (int)g_sound_state);
            if (*(char **)((u8 *)shot_vars + 0x88) == moby && *(unsigned char *)((u8 *)shot_vars + 0x74))
                snd_stop_voice(g_ship_shot_voice_id);
        }
        g_ship_shot_voice_id = -1;
        fast_dec_word_timer(&vars->timer_34);
        if (vars->timer_34 == 0 && g_feltzin_mission_index % 3 == 0 && !(g_pad_pressed_flags[0] & 0x80)) {
            ++g_ship_items_l05[index].ammo;
            if (g_ship_items_l05[index].ammo > g_ship_items_l05[index].max_ammo)
                g_ship_items_l05[index].ammo = g_ship_items_l05[index].max_ammo;
        }
    }

    if (!fast_dec_word_timer(&vars->timer_218))
        vars->unk_214 = actuator_play_waves(g_ship_l05_rumble_waves);
}
