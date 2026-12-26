#include "include_asm.h"

#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hit_info.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaDroneLauncherVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 pad_29[0x5];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x1];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 pad_34[0x14];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x15];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ u8 pad_74[0x18];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ u8 pad_94[0x4];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x64];
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ u8 pad_110[0xA0];
    /* 0x1B0 */ f32 unk_1B0;
    /* 0x1B4 */ f32 unk_1B4;
    /* 0x1B8 */ f32 unk_1B8;
    /* 0x1BC */ u8 pad_1BC[0x14];
    /* 0x1D0 */ f32 unk_1D0;
    /* 0x1D4 */ s32 unk_1D4;
    /* 0x1D8 */ f32 unk_1D8;
    /* 0x1DC */ s32 sound;
    /* 0x1E0 */ u8 pad_1E0[0xC];
    /* 0x1EC */ s16 unk_1EC;
    /* 0x1EE */ u8 pad_1EE[0xE];
    /* 0x1FC */ s16 unk_1FC;
} JobaDroneLauncherVars;

extern float math_random_float_range(float a, float b);
extern void vec_scale_to_length(char *a0, void *a1, float f12);
extern void FastVecAdd(void *a0, void *a1, void *a2);
extern s32 g_hero_l11_input_blocked __attribute__((sda));
extern SoundVoices g_sound_state;
extern char g_camera_l11_position[];
extern int FloatToInt(float);
extern void moby_set_state(void *, int, int);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void get_moby_color(void *, void *, void *, void *);
extern void moby_update_ground_check(void *);
extern float moby_update_aim_target_strength_pal(void *, void *);
extern void *moby_get_hit(void *, unsigned int, int);
extern float fast_vec_dist(void *, void *);
extern int snd_is_voice_playing_for_owner(void *, int);
extern void snd_stop_voice(int);
extern int PlayMobySound(int, int, char *);
extern void matrix_from_basis_rows(void *, void *);
extern void gravity_get_up_direction(void *, void *, int);
extern void gfx_start_color_fade_pal(void *, void *);
extern void vec_random_direction(void *, float, float);
extern void FastVecSub(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern float FastVecLength(void *);
extern float FastAddRotations(float, float);
extern float func_L00_002EE290(void *);
extern void drone_update_lock_on(char *);
extern void drone_reset_to_idle_pal(char *);
extern u8 *arena_get_center_point(u8 *);
extern int arena_is_point_in_inner_zone(u8 *, u8 *);

/* The launcher's state handler: re-arms the shot, aims the head at the level's
   target and hands the launch to the level's helpers. */
void drone_launcher_update_state_pal(Moby *moby)
{
    JobaDroneLauncherVars *vars = moby->pvars;
    float push[4];
    float jitter[4];
    float to_center[4];
    float aim_damage;
    float dot;
    float length;
    int voice_index;
    char *slot;
    VoicePoolRow *voice;
    u8 *effect_obj;

    if (moby->state == 0) {
        vars->unk_18 = (int)&vars->unk_60;
        moby->scale *= 0.75f;
        vars->sound = -1;
        vars->unk_48 = FloatToInt(15.0f);
        vars->unk_4A = FloatToInt(12.0f);
        vars->unk_1D0 =
            math_random_float_range(-vars->unk_1D0, vars->unk_1D0) *
            0.01745329424738884f;
        moby->update_dist = 0x80;
        vars->unk_1D4 = 1;
        vars->unk_1D8 *= 0.020000001f;
        moby_set_controller_speed_limits(moby, 0.040000003f, 2.0000002f,
                      0.0016755164f, 0.12566373f);
        vars->unk_98 |= 4;
        vars->unk_60 = 0.75f;
        vars->unk_68 = 0.75f;
        vars->unk_64 = 0;
        vars->unk_6C = 0.5f;
        vars->unk_70 = 1.134464144706726f;
        vars->unk_90 = 0.523598849773407f;
        vars->unk_8C = 0.004f;
        get_moby_color(moby, (char *)vars + 0x1F0, (char *)vars + 0x1F4, (char *)vars + 0x1F8);
        vars->unk_28 = 3;
        vars->unk_30 = 0;
        vars->unk_1EC = 0;
        drone_reset_to_idle_pal(moby);
    }
    if (vars->unk_1FC == 0 && moby->state != 0xE &&
        g_hero_l11_input_blocked == 0) {
        moby->flags |= MOBY_HAS_SHADOW;
        if (moby->in_view != 0) {
            if (fast_vec_dist(moby->position, g_camera_l11_position) < 24.0f) {
                moby_update_ground_check(moby);
                moby->shadow_range = 0x16;
            }
        }
    } else {
        moby->flags &= ~MOBY_HAS_SHADOW;
    }
    if (moby->behavior >= 2) {
        if (snd_is_voice_playing_for_owner(moby, vars->sound) == 0)
            vars->sound = PlayMobySound(1, 4, moby);
    } else {
        if (snd_is_voice_playing_for_owner(moby, vars->sound)) {
            voice_index = vars->sound;
            if (voice_index != -1) {
                voice = VOICE_ROW(voice_index);
                if ((char *)voice->voice.moby == moby && voice->voice.state != VOICE_FREE)
                    snd_stop_voice(voice_index);
            }
            vars->sound = -1;
        }
    }
    if (vars->unk_1FC != 0)
        vars->unk_98 &= ~0x10;
    else
        vars->unk_98 |= 0x10;
    slot = (char *)moby_get_hit(moby, 0x10000, 0);
    if (slot != 0) {
        effect_obj = *(u8 **)(slot + 0x20);
        if (effect_obj != 0) {
            if (*(short *)(effect_obj + 0xAA) == 0xA03)
                *(int *)(slot + 0x2C) = 0;
            else if (moby->in_view == 0 && *(short *)(effect_obj + 0xAA) == 0xB89)
                *(int *)(slot + 0x2C) = 0;
        }
    }
    aim_damage = moby_update_aim_target_strength_pal(moby, slot);
    moby->hit_slot = MOBY_NO_HIT;
    vars->unk_20 -= aim_damage;
    if (aim_damage != 0.0f) {
        if (moby->state != 3 && moby->state != 0xE) {
            vec_scale_to_length((char *)push, slot + 0x10, 1.2f);
            vec_random_direction(jitter, -0.2f, 0.2f);
            FastVecAdd(push, push, jitter);
            if (vars->unk_1FC == 0) {
                push[2] = math_random_float_range(0.0f, 0.0f) * 0.00040000002f;
                push[3] = HIT_PUSH_MARK;
            } else {
                FastVecSub(to_center, arena_get_center_point(moby->parent),
                              moby->position);
                to_center[2] = 0.0f;
                vec_scale_to_length((char *)to_center, to_center, 1.0f);
                dot = FastVecDot(push, to_center);
                if (dot < 0.0f) {
                    vec_scale_to_length((char *)to_center, to_center, dot);
                    length = FastVecLength(push);
                    FastVecSub(push, push, to_center);
                    vec_scale_to_length((char *)push, push, length);
                }
            }
            FastVecAdd(vars->unk_100, vars->unk_100, push);
            vec_random_direction(jitter, 0.0025132746f, 0.010053098f);
            vars->unk_1B0 = FastAddRotations(vars->unk_1B0, jitter[0]);
            vars->unk_1B4 = FastAddRotations(vars->unk_1B4, jitter[1]);
            vars->unk_1B8 = FastAddRotations(vars->unk_1B8, jitter[2]);
            gfx_start_color_fade_pal(moby, (char *)vars + 0x50);
            moby_set_state(moby, 0xD, 4);
        }
    }
    if (vars->unk_1FC != 0) {
        matrix_from_basis_rows((char *)vars + 0x170, moby->rot_rows);
        gravity_get_up_direction(moby->position, (char *)vars + 0x1A0, 0);
        if (arena_is_point_in_inner_zone(moby->parent, (u8 *)moby->position) == 0) {
            vars->unk_20 = 0;
            moby_set_state(moby, 0xE, 4);
        }
        if (moby->state != 0xE) {
            length = moby->position[2];
            effect_obj = arena_get_center_point(moby->parent);
            FastVecSub(push, moby->position, effect_obj);
            push[2] = 0.0f;
            if (func_L00_002EE290(push) > 225.0f) {
                vec_scale_to_length((char *)push, push, 15.0f);
                effect_obj = arena_get_center_point(moby->parent);
                FastVecAdd(moby->position, push, effect_obj);
                moby->position[2] = length;
            }
        }
    }
    if (moby->state >= 2 && vars->unk_2E == 2)
        drone_reset_to_idle_pal(moby);
    drone_update_lock_on(moby);
}
