#include "include_asm.h"

#include "common.h"
#include "pvars/joba_drone.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hit_info.h"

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
    JobaDroneVars *vars = moby->pvars;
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
        *(s32 *)&vars->blocks.move = (int)&vars->move.radius;
        moby->scale *= 0.75f;
        vars->slot = -1;
        vars->info.look_range = FloatToInt(15.0f);
        vars->info.look_height = FloatToInt(12.0f);
        vars->unk_1D0 =
            math_random_float_range(-vars->unk_1D0, vars->unk_1D0) *
            0.01745329424738884f;
        moby->update_dist = 0x80;
        vars->unk_1D4 = 1;
        vars->unk_1D8 *= 0.020000001f;
        moby_set_controller_speed_limits(moby, 0.040000003f, 2.0000002f,
                      0.0016755164f, 0.12566373f);
        vars->move.flags |= 4;
        vars->move.radius = 0.75f;
        vars->move.max_step_up = 0.75f;
        *(s32 *)&vars->move.clearance = 0;
        vars->move.max_step_down = 0.5f;
        vars->move.max_slope = 1.134464144706726f;
        vars->move.walk_angle = 0.523598849773407f;
        vars->move.gravity = 0.004f;
        get_moby_color(moby, &vars->unk_1F0, &vars->unk_1F4, &vars->unk_1F8);
        vars->info.weight = 3;
        *(s32 *)&vars->info.aim_height = 0;
        vars->unk_1EC = 0;
        drone_reset_to_idle_pal(moby);
    }
    if (vars->mode == 0 && moby->state != 0xE &&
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
        if (snd_is_voice_playing_for_owner(moby, vars->slot) == 0)
            vars->slot = PlayMobySound(1, 4, moby);
    } else {
        if (snd_is_voice_playing_for_owner(moby, vars->slot)) {
            voice_index = vars->slot;
            if (voice_index != -1) {
                voice = VOICE_ROW(voice_index);
                if ((char *)voice->voice.moby == moby && voice->voice.state != VOICE_FREE)
                    snd_stop_voice(voice_index);
            }
            vars->slot = -1;
        }
    }
    if (vars->mode != 0)
        vars->move.flags &= ~0x10;
    else
        vars->move.flags |= 0x10;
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
    vars->info.health -= aim_damage;
    if (aim_damage != 0.0f) {
        if (moby->state != 3 && moby->state != 0xE) {
            vec_scale_to_length((char *)push, slot + 0x10, 1.2f);
            vec_random_direction(jitter, -0.2f, 0.2f);
            FastVecAdd(push, push, jitter);
            if (vars->mode == 0) {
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
            FastVecAdd(vars->move.velocity, vars->move.velocity, push);
            vec_random_direction(jitter, 0.0025132746f, 0.010053098f);
            vars->unk_1B0[0] = FastAddRotations(vars->unk_1B0[0], jitter[0]);
            vars->unk_1B0[1] = FastAddRotations(vars->unk_1B0[1], jitter[1]);
            vars->unk_1B0[2] = FastAddRotations(vars->unk_1B0[2], jitter[2]);
            gfx_start_color_fade_pal(moby, &vars->unk_050);
            moby_set_state(moby, 0xD, 4);
        }
    }
    if (vars->mode != 0) {
        matrix_from_basis_rows((char *)vars + 0x170, moby->rot_rows);
        gravity_get_up_direction(moby->position, (char *)vars + 0x1A0, 0);
        if (arena_is_point_in_inner_zone(moby->parent, (u8 *)moby->position) == 0) {
            vars->info.health = 0;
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
    if (moby->state >= 2 && vars->info.morph == 2)
        drone_reset_to_idle_pal(moby);
    drone_update_lock_on(moby);
}
