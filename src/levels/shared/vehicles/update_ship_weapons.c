#include "common.h"
#include "structs/moby.h"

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

typedef unsigned int ShotQuad __attribute__((mode(TI)));
typedef union { ShotQuad q; float f[4]; } ShotVector;
extern int g_feltzin_mission_index, g_pad_pressed_flags[], g_ship_mode_words[];
typedef struct { int upgrade; char pad[12]; int maximum, ammo; char tail[16]; } WeaponSlot;
extern WeaponSlot g_spawn_entry_table[];
extern char g_sound_state[],g_ship_l05_rumble_waves[];
extern float g_ship_aim_length __attribute__((sda)), g_ship_muzzle_speed __attribute__((sda));
extern unsigned short g_ship_shot_var_half_a __attribute__((sda)),g_ship_shot_var_half_b __attribute__((sda)),g_ship_shot_var_half_c __attribute__((sda));
extern int g_ship_shot_var_word_a __attribute__((sda)),g_ship_shot_var_word_b __attribute__((sda)),g_ship_shot_voice_id __attribute__((sda));
extern float g_ship_muzzle_left_offset __attribute__((sda)),g_ship_muzzle_right_offset __attribute__((sda)),g_ship_muzzle_left_alt_offset __attribute__((sda)),g_ship_muzzle_right_alt_offset __attribute__((sda));
extern int FastDecTimer(void *),fast_dec_word_timer(void *),slot_find_active_in_chain(int);
extern void FastVecSub(void *,void *,void *),FastVecAdd(void *,void *,void *),vec_scale_to_length(void *,void *,float),matrix_mul_vec3(void *,void *,void *),FastVecScale(void *,void *,float);
/* The sound call and the four spawners below return a value this function ignores. Declaring them
   void changes the code: their call_value is what ends the zero register's dependence on the later
   `v0 = 5`, which orders each clear's por after its constant and keeps the upgrade test in v1. */
extern int PlayMobySound(int,int,void *);
extern void slot_subtract_value_clamped(int,int);
extern char *moby_spawn_shot_effect(void *,void *,float,void *,int,int,int,int,int);
extern char *space_shot_spawn_by_kind(void *,void *,int,void *,int),*space_shot_spawn(void *,void *,int,void *,int),*projectile_spawn_with_target(void *,void *,int,void *,int,int),*projectile_l05_spawn(void *,void *,int,void *,int);
extern int snd_play_from_class_bank(int,int,void *,int),actuator_play_waves(void *);
extern void snd_stop_voice(int);
/* Fires the ship's weapons for one frame: a pair of shots on input bit 0x40, four weapons on
   input bit 0x20, each behind its own timer, and a held weapon on 0x80, whose ammunition
   recharges every third frame while it is released. */
/* Fires the ship's guns when the player presses fire. This covers the twin shots, the four special weapons and the held beam with its ammo recharge. */
void UpdateShipWeapons(Moby *moby, char *driver)
{
    ShotVector aim, base, muzzle_left, shot_dir, muzzle_right, kick;
    char *driverState = *(char **)((u8 *)driver + 0x70);
    UpdateShipWeaponsVars *vars = moby->pvars;
    char *shot;
    int mode, index;

    if (*(short *)((u8 *)driverState + 0xd8) && (g_feltzin_mission_index & 1))
        return;

    if (FastDecTimer((char *)vars + 8) && (g_pad_pressed_flags[0] & 0x40)) {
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
            char *shot_vars = *(char **)((u8 *)shot + 0x68);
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
            char *shot_vars = *(char **)((u8 *)shot + 0x68);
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
        int slot = slot_find_active_in_chain(1);
        if (slot >= 0 && g_spawn_entry_table[slot].ammo != 0 && FastDecTimer((char *)vars + 0xa)
            && (g_pad_pressed_flags[0] & 0x20)) {
            slot_subtract_value_clamped(1, 1);
            aim.q = 0;
            aim.f[2] = -0.1f;
            aim.f[3] = 1.0f;
            matrix_mul_vec3(&base, &aim, moby->rot_rows);
            FastVecAdd(&base, &base, moby->position);
            PlayMobySound(2, 0, moby);
            space_shot_spawn_by_kind(&base, moby->rot_rows, vars->unk_18, moby, g_spawn_entry_table[9].upgrade);
            vars->timer_0A = g_ship_shot_var_half_b;
            vars->timer_218 = 5;
        }
    }

    {
        int slot = slot_find_active_in_chain(3);
        if (slot >= 0 && g_spawn_entry_table[slot].ammo != 0 && FastDecTimer((char *)vars + 0xa8)
            && (g_pad_pressed_flags[0] & 0x20)) {
            slot_subtract_value_clamped(3, 1);
            aim.q = 0;
            aim.f[2] = -0.1f;
            aim.f[3] = 1.0f;
            matrix_mul_vec3(&base, &aim, moby->rot_rows);
            FastVecAdd(&base, &base, moby->position);
            PlayMobySound(2, 0, moby);
            space_shot_spawn(&base, moby->rot_rows, vars->unk_18, moby, g_spawn_entry_table[11].upgrade);
            vars->timer_A8 = g_ship_shot_var_half_c;
            vars->timer_218 = 5;
        }
    }

    {
        int slot = slot_find_active_in_chain(2);
        if (slot >= 0 && g_spawn_entry_table[slot].ammo != 0 && fast_dec_word_timer((char *)vars + 0x20c)
            && (g_pad_pressed_flags[0] & 0x20)) {
            slot_subtract_value_clamped(2, 1);
            aim.q = 0;
            aim.f[2] = -0.2f;
            aim.f[3] = 1.0f;
            matrix_mul_vec3(&base, &aim, moby->rot_rows);
            FastVecAdd(&base, &base, moby->position);
            PlayMobySound(2, 0, moby);
            projectile_spawn_with_target(&base, moby->rot_rows, vars->unk_18, moby, g_spawn_entry_table[10].upgrade, 1);
            if (g_spawn_entry_table[10].upgrade) {
                muzzle_left.q = 0;
                muzzle_left.f[1] = -0.275f;
                muzzle_left.f[3] = 1.0f;
                matrix_mul_vec3(&base, &muzzle_left, moby->rot_rows);
                FastVecAdd(&base, &base, moby->position);
                projectile_spawn_with_target(&base, moby->rot_rows, vars->unk_18, moby, g_spawn_entry_table[10].upgrade, 0);
                shot_dir.q = 0;
                shot_dir.f[1] = 0.275f;
                shot_dir.f[3] = 1.0f;
                matrix_mul_vec3(&base, &shot_dir, moby->rot_rows);
                FastVecAdd(&base, &base, moby->position);
                projectile_spawn_with_target(&base, moby->rot_rows, vars->unk_18, moby, g_spawn_entry_table[10].upgrade, 0);
            }
            vars->timer_20C = g_ship_shot_var_word_a;
            vars->timer_218 = 7;
        }
    }

    {
        int slot = slot_find_active_in_chain(4);
        if (slot >= 0 && g_spawn_entry_table[slot].ammo != 0 && fast_dec_word_timer((char *)vars + 0x210)
            && (g_pad_pressed_flags[0] & 0x20)) {
            slot_subtract_value_clamped(4, 1);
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

    index = slot_find_active_in_chain(7);
    if (index >= 0 && g_spawn_entry_table[index].ammo != 0 && (g_pad_pressed_flags[0] & 0x80)) {
        char *shot_vars = (char *)(g_ship_shot_voice_id * 112 + (int)g_sound_state);
        if (*(char **)((u8 *)shot_vars + 0x88) != moby || !*(unsigned char *)((u8 *)shot_vars + 0x74))
            g_ship_shot_voice_id = snd_play_from_class_bank(0x11, 4, moby, 0xfbf);
        if (++vars->timer_34 >= 8) {
            vars->timer_34 = 8;
            fast_dec_word_timer(&g_spawn_entry_table[index].ammo);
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
            ++g_spawn_entry_table[index].ammo;
            if (g_spawn_entry_table[index].ammo > g_spawn_entry_table[index].maximum)
                g_spawn_entry_table[index].ammo = g_spawn_entry_table[index].maximum;
        }
    }

    if (!fast_dec_word_timer(&vars->timer_218))
        vars->unk_214 = actuator_play_waves(g_ship_l05_rumble_waves);
}
