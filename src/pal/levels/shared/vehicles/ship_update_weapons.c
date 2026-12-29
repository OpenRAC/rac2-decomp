#include "common.h"
#include "structs/ship_flight.h"
#include "pvars/hero_ship.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/pad.h"
#include "structs/ship_item.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/save.h"
#include "game/math.h"
/* ship_update_weapons_pal, the PAL copy of ship_update_weapons: the same C, where the five weapon
   timers are scaled to 50 Hz as they are stored, the 1/60 step becomes 0.02, the frame counts
   5, 7, 8 and 10 become 4, 6, 7 and 8, and the first three timer globals are read as ints. */
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/text.h"

extern int g_level_frame_count_l05, g_ship_laser_kind[];
extern ShipItem g_ship_items_l05[];
extern char g_sound_state[],g_ship_rumble_waves_l05[];
extern float g_ship_aim_length __attribute__((sda)), g_ship_muzzle_speed __attribute__((sda));
extern int g_ship_laser_delay __attribute__((sda)),g_ship_missile_delay __attribute__((sda)),g_ship_mine_delay __attribute__((sda));
extern int g_ship_torpedo_delay __attribute__((sda)),g_ship_nuke_delay __attribute__((sda)),g_ship_boost_voice __attribute__((sda));
extern float g_ship_muzzle_left_offset __attribute__((sda)),g_ship_muzzle_right_offset __attribute__((sda)),g_ship_muzzle_left_alt_offset __attribute__((sda)),g_ship_muzzle_right_alt_offset __attribute__((sda));
/* The sound call and the four spawners below return a value this function ignores. Declaring them
   void changes the code: their call_value is what ends the zero register's dependence on the later
   `v0 = 5`, which orders each clear's por after its constant and keeps the upgrade test in v1. */
extern char *moby_spawn_shot_effect_pal(void *,void *,float,void *,int,int,int,int,int);
extern char *space_shot_spawn_by_kind_pal(void *,void *,int,void *,int),*moby_spawn_directed_effect_pal(void *,void *,int,void *,int),*projectile_spawn_with_target_pal(void *,void *,int,void *,int,int),*projectile_spawn_l05_pal(void *,void *,int,void *,int);
typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0xC];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 pad_2C[0x48];
    /* 0x74 */ u8 unk_74;
    /* 0x75 */ u8 pad_75[0x13];
    /* 0x88 */ u8 *unk_88;
} ShipUpdateWeaponsVars;

/* Fires the ship's weapons for one frame: a pair of shots on input bit 0x40, four weapons on
   input bit 0x20, each behind its own timer, and a held weapon on 0x80, whose ammunition
   recharges every third frame while it is released. */
void ship_update_weapons_pal(Moby *moby, Camera *camera)
{
    Vec4 aim, base, muzzle_left, shot_dir, muzzle_right, kick;
    ShipCamState *cam_state = camera->state_buf;
    HeroShipVars *vars = moby->pvars;
    Moby *shot;
    int mode, index;

    if (cam_state->roll.direction && (g_level_frame_count_l05 & 1))
        return;

    if (FastDecTimer(&vars->laser_delay) && (g_pad_state.held & PAD_CROSS)) {
        vars->laser_delay = PAL_FRAMES(g_ship_laser_delay);
        FastVecSub(&aim, vars->aim_point, camera->pos);
        vec_scale_to_length(&aim, &aim, g_ship_aim_length);
        FastVecAdd(&base, &aim, camera->pos);
        mode = g_ship_laser_kind[0];
        if (mode)
            matrix_mul_vec3(&muzzle_left, &g_ship_muzzle_left_alt_offset, moby->rot_rows);
        else
            matrix_mul_vec3(&muzzle_left, &g_ship_muzzle_left_offset, moby->rot_rows);
        FastVecAdd(&muzzle_left, &muzzle_left, moby->position);
        FastVecSub(&shot_dir, &base, &muzzle_left);
        PlayMobySound(3, 0, moby);
        shot = moby_spawn_shot_effect_pal(moby, &muzzle_left, -1.0f, &shot_dir, 0x2020ff, 0x20207f, 0, mode, 0);
        if (shot) {
            char *shot_vars = shot->pvars;
            ((ShipUpdateWeaponsVars *)shot_vars)->unk_28 = 0;
            ((ShipUpdateWeaponsVars *)shot_vars)->unk_10 += cam_state->velocity[0];
            ((ShipUpdateWeaponsVars *)shot_vars)->unk_14 += cam_state->velocity[1];
            ((ShipUpdateWeaponsVars *)shot_vars)->unk_18 += cam_state->velocity[2];
            if (mode) {
                FastVecScale(&muzzle_right, moby->rot_rows[1], g_ship_muzzle_speed * PAL_SPEED(PER_SEC(1)));
                FastVecAdd(shot_vars + 0x10, shot_vars + 0x10, &muzzle_right);
            }
        }
        if (mode)
            matrix_mul_vec3(&muzzle_right, &g_ship_muzzle_right_alt_offset, moby->rot_rows);
        else
            matrix_mul_vec3(&muzzle_right, &g_ship_muzzle_right_offset, moby->rot_rows);
        FastVecAdd(&muzzle_right, &muzzle_right, moby->position);
        FastVecSub(&shot_dir, &base, &muzzle_right);
        shot = moby_spawn_shot_effect_pal(moby, &muzzle_right, 1.0f, &shot_dir, 0x2020ff, 0x20207f, 0, mode, 0);
        if (shot) {
            char *shot_vars = shot->pvars;
            ((ShipUpdateWeaponsVars *)shot_vars)->unk_28 = 0;
            ((ShipUpdateWeaponsVars *)shot_vars)->unk_10 += cam_state->velocity[0];
            ((ShipUpdateWeaponsVars *)shot_vars)->unk_14 += cam_state->velocity[1];
            ((ShipUpdateWeaponsVars *)shot_vars)->unk_18 += cam_state->velocity[2];
            if (mode) {
                FastVecScale(&kick, moby->rot_rows[1], -(g_ship_muzzle_speed * PAL_SPEED(PER_SEC(1))));
                FastVecAdd(shot_vars + 0x10, shot_vars + 0x10, &kick);
            }
        }
    }

    {
        int slot = ship_item_find_active_version(SHIP_ITEM_MISSILE);
        if (slot >= 0 && g_ship_items_l05[slot].ammo != 0 && FastDecTimer(&vars->missile_delay)
            && (g_pad_state.held & PAD_CIRCLE)) {
            ship_item_use_ammo(SHIP_ITEM_MISSILE, 1);
            aim.q = 0;
            aim.f[2] = -0.1f;
            aim.f[3] = 1.0f;
            matrix_mul_vec3(&base, &aim, moby->rot_rows);
            FastVecAdd(&base, &base, moby->position);
            PlayMobySound(2, 0, moby);
            space_shot_spawn_by_kind_pal(&base, moby->rot_rows, vars->target, moby, g_ship_items_l05[SHIP_ITEM_MISSILE_2].is_active);
            vars->missile_delay = PAL_FRAMES(g_ship_missile_delay);
            vars->rumble_delay = 4;
        }
    }

    {
        int slot = ship_item_find_active_version(SHIP_ITEM_MINE);
        if (slot >= 0 && g_ship_items_l05[slot].ammo != 0 && FastDecTimer(&vars->mine_delay)
            && (g_pad_state.held & PAD_CIRCLE)) {
            ship_item_use_ammo(SHIP_ITEM_MINE, 1);
            aim.q = 0;
            aim.f[2] = -0.1f;
            aim.f[3] = 1.0f;
            matrix_mul_vec3(&base, &aim, moby->rot_rows);
            FastVecAdd(&base, &base, moby->position);
            PlayMobySound(2, 0, moby);
            moby_spawn_directed_effect_pal(&base, moby->rot_rows, vars->target, moby, g_ship_items_l05[SHIP_ITEM_MINE_2].is_active);
            vars->mine_delay = PAL_FRAMES(g_ship_mine_delay);
            vars->rumble_delay = 4;
        }
    }

    {
        int slot = ship_item_find_active_version(SHIP_ITEM_TORPEDO);
        if (slot >= 0 && g_ship_items_l05[slot].ammo != 0 && fast_dec_word_timer(&vars->torpedo_delay)
            && (g_pad_state.held & PAD_CIRCLE)) {
            ship_item_use_ammo(SHIP_ITEM_TORPEDO, 1);
            aim.q = 0;
            aim.f[2] = -0.2f;
            aim.f[3] = 1.0f;
            matrix_mul_vec3(&base, &aim, moby->rot_rows);
            FastVecAdd(&base, &base, moby->position);
            PlayMobySound(2, 0, moby);
            projectile_spawn_with_target_pal(&base, moby->rot_rows, vars->target, moby, g_ship_items_l05[SHIP_ITEM_TORPEDO_2].is_active, 1);
            if (g_ship_items_l05[SHIP_ITEM_TORPEDO_2].is_active) {
                muzzle_left.q = 0;
                muzzle_left.f[1] = -0.275f;
                muzzle_left.f[3] = 1.0f;
                matrix_mul_vec3(&base, &muzzle_left, moby->rot_rows);
                FastVecAdd(&base, &base, moby->position);
                projectile_spawn_with_target_pal(&base, moby->rot_rows, vars->target, moby, g_ship_items_l05[SHIP_ITEM_TORPEDO_2].is_active, 0);
                shot_dir.q = 0;
                shot_dir.f[1] = 0.275f;
                shot_dir.f[3] = 1.0f;
                matrix_mul_vec3(&base, &shot_dir, moby->rot_rows);
                FastVecAdd(&base, &base, moby->position);
                projectile_spawn_with_target_pal(&base, moby->rot_rows, vars->target, moby, g_ship_items_l05[SHIP_ITEM_TORPEDO_2].is_active, 0);
            }
            vars->torpedo_delay = PAL_FRAMES(g_ship_torpedo_delay);
            vars->rumble_delay = 6;
        }
    }

    {
        int slot = ship_item_find_active_version(SHIP_ITEM_NUKE);
        if (slot >= 0 && g_ship_items_l05[slot].ammo != 0 && fast_dec_word_timer(&vars->nuke_delay)
            && (g_pad_state.held & PAD_CIRCLE)) {
            ship_item_use_ammo(SHIP_ITEM_NUKE, 1);
            aim.q = 0;
            aim.f[2] = -0.1f;
            aim.f[3] = 1.0f;
            matrix_mul_vec3(&base, &aim, moby->rot_rows);
            FastVecAdd(&base, &base, moby->position);
            PlayMobySound(2, 0, moby);
            projectile_spawn_l05_pal(&base, moby->rot_rows, vars->target, moby, 0);
            vars->nuke_delay = PAL_FRAMES(g_ship_nuke_delay);
            vars->rumble_delay = 8;
        }
    }

    index = ship_item_find_active_version(SHIP_ITEM_BOOST);
    if (index >= 0 && g_ship_items_l05[index].ammo != 0 && (g_pad_state.held & PAD_SQUARE)) {
        char *shot_vars = (char *)(g_ship_boost_voice * 112 + (int)g_sound_state);
        if (((ShipUpdateWeaponsVars *)shot_vars)->unk_88 != moby || !((ShipUpdateWeaponsVars *)shot_vars)->unk_74)
            g_ship_boost_voice = snd_play_from_class_bank(0x11, 4, moby, 0xfbf);
        if (++vars->boost_frames >= 7) {
            vars->boost_frames = 7;
            fast_dec_word_timer(&g_ship_items_l05[index].ammo);
        }
    } else {
        if (g_ship_boost_voice != -1) {
            char *shot_vars = (char *)(g_ship_boost_voice * 112 + (int)g_sound_state);
            if (((ShipUpdateWeaponsVars *)shot_vars)->unk_88 == moby && ((ShipUpdateWeaponsVars *)shot_vars)->unk_74)
                snd_stop_voice(g_ship_boost_voice);
        }
        g_ship_boost_voice = -1;
        fast_dec_word_timer(&vars->boost_frames);
        if (vars->boost_frames == 0 && g_level_frame_count_l05 % 3 == 0 && !(g_pad_state.held & PAD_SQUARE)) {
            ++g_ship_items_l05[index].ammo;
            if (g_ship_items_l05[index].ammo > g_ship_items_l05[index].max_ammo)
                g_ship_items_l05[index].ammo = g_ship_items_l05[index].max_ammo;
        }
    }

    if (!fast_dec_word_timer(&vars->rumble_delay))
        vars->rumble = actuator_play_waves(g_ship_rumble_waves_l05);
}
