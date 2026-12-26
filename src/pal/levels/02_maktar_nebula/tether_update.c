#include "include_asm.h"

#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TetherVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ u8 pad_20[0x20];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u8 pad_4C[0x8];
    /* 0x54 */ void *unk_54;
    /* 0x58 */ s32 sound;
} TetherVars;

extern char *g_moby_l02_pool;
extern SoundVoices g_sound_state;
extern unsigned short g_tether_link_id NOT_SDA;
extern float g_tether_capture_distance __attribute__((sda));
extern float g_tether_distance_offset __attribute__((sda));
extern float g_tether_turn_step __attribute__((sda));
extern float g_tether_turn_limit __attribute__((sda));
extern float g_tether_speed_base __attribute__((sda));
extern float g_tether_speed_scale __attribute__((sda));
extern float g_tether_break_separation __attribute__((sda));
extern float g_tether_strand_params[4] __attribute__((sda, aligned(16)));
extern float effectOffset003E87D8[4] SDATA(D_L02_001B0BF0);
typedef struct { char pad[0x34]; unsigned short flags; } Actor;
extern void moby_set_state(void *, int, int);
extern void moby_init_child_from_parent(void *, void *);
extern float vec_distance_xy(void *, void *);
extern float fast_vec_dist(void *, void *);
extern void moby_set_flag_bit(void *, int);
extern void vec_clear_128(void *);
extern float fast_arc_tan(float, float);
extern float FastAddRotations(float, float);
extern float FastDiffRots(float, float);
extern float math_approach_target_with_direction_mode(void *, void *, int, float, float, float, float);
extern void tether_pull_entity_pal(void *);
extern int PlayMobySound(int, int, void *);
extern void follow_camera_turn_to_point_at(char *, float, float);
extern void follow_camera_start_slide(void);
extern void follow_camera_set_lateral_spring(float, float);
extern int flag_set_first_pending(void *);
extern int tether_swing_entity_pal(void *);
extern void path_enemy_start_fall(void *, void *);
extern void platform_start_fall(void *, void *);
extern float math_fabs(float);
extern void snd_stop_voice(int);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern int flag_is_third_pending_set(void *);
extern void gfx_add_draw_callback_first(void (*)(char *), void *);
extern void DrawMirroredRibbons_pal(char *);

/* Updates a tether actor's capture, release, turning and attached effect. */
void tether_update_pal(Moby *moby) {
    TetherVars *state = moby->pvars;
    Moby *target = g_moby_l02_pool + *(int *)state * 0x100;
    float local[4] __attribute__((aligned(16)));
    switch (moby->state) {
    case 0:
        state->unk_48 = moby->rot[2];
        if (*(int *)state != -1) {
            moby_set_state(moby, 1, -1);
            if (*(short *)(g_moby_l02_pool + *(int *)state * 0x100 + 0xAA) == 0x9BC) {
                char *effect = CreateMoby(0xA61);
                state->unk_54 = effect;
                if (effect) {
                    moby_init_child_from_parent(effect, moby);
                    *(unsigned short *)(((char *)state->unk_54) + 0x34) |= 2;
                }
            }
        } else {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 1:
        if ((target->flags & MOBY_IS_TARGET) && g_hero.lock_moby == target &&
            vec_distance_xy(target->position, moby->position) < g_tether_capture_distance) {
            moby_set_flag_bit(target, 1);
            vec_clear_128(state->unk_10);
            moby_set_state(moby, 2, -1);
            break;
        }
        break;
    case 2:
        {
            float separation;
            float turn_step, turn_limit;
            float angle = FastAddRotations(fast_arc_tan(
                target->position[0] - moby->position[0],
                target->position[1] - moby->position[1]), 3.1415927f);
            if (FastDiffRots(angle, moby->rot[2]) > 1.5707964f)
                angle = FastAddRotations(angle, 3.1415927f);
            turn_step = g_tether_turn_step * 6.981318e-06f;
            turn_limit = g_tether_turn_limit * 0.0003490659f;
            math_approach_target_with_direction_mode(&moby->rot[2], &state->unk_40, 0, angle, turn_step, turn_step * 3.0f, turn_limit);
            tether_pull_entity_pal(moby);
            separation = vec_distance_xy(moby->position, (&g_hero.motion));
            if (g_hero.lock_moby != target || separation > g_tether_break_separation) {
                float distance, scaled_distance;
                g_hero.lock_moby = 0;
                distance = fast_vec_dist(moby->position, (&g_hero.motion)) - g_tether_distance_offset;
                if (distance < 0.0f)
                    distance = 0.0f;
                scaled_distance = distance * 0.020000001f;
                ((Actor *)target)->flags &= 0xEFFF;
                state->unk_44 = g_tether_speed_base * 0.020000001f + g_tether_speed_scale * scaled_distance;
                PlayMobySound(0, 0, moby);
                moby_set_state(moby, 3, -1);
            } else {
                g_hero.locked_on = 2;
                follow_camera_turn_to_point_at(moby->position, 0.78539824f, 0.0f);
                follow_camera_start_slide();
                follow_camera_set_lateral_spring(0.03f, 0.2f);
                if (target->flags & MOBY_IS_TARGET)
                    break;
                moby_set_state(moby, 1, -1);
            }
        }
        break;
    case 3:
        if (flag_set_first_pending(moby)) {
            qzero_nc(state->unk_10);
            PlayMobySound(0, 0, moby);
        }
        if (tether_swing_entity_pal(moby)) {
            moby_set_flag_bit(target, 0);
            if (target->oclass == 0x9BC) {
                path_enemy_start_fall(target, state->unk_10);
                g_tether_link_id = 0xFFFF;
            } else {
                platform_start_fall(target, state->unk_10);
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    if (math_fabs(state->unk_40) > 0.0052359886f) {
        VoicePoolRow *slot = VOICE_ROW(state->sound);
        if ((char *)slot->voice.moby != moby || slot->voice.state == VOICE_FREE)
            state->sound = PlayMobySound(1, 4, moby);
        if (moby->state != 2)
            state->unk_40 = 0;
    } else {
        int voice_index = state->sound;
        if (voice_index != -1) {
            VoicePoolRow *slot = VOICE_ROW(voice_index);
            if ((char *)slot->voice.moby == moby && slot->voice.state)
                snd_stop_voice(voice_index);
        }
        state->sound = -1;
    }
    if (state->unk_54) {
        matrix_mul_vec3(local, effectOffset003E87D8, moby->rot_rows);
        FastVecAdd(((char *)state->unk_54) + 0x10, local, moby->position);
        *(float *)(((char *)state->unk_54) + 0xF8) = moby->rot[2];
        *(float *)(((char *)state->unk_54) + 0x2C) = *(float *)(*(char **)(((char *)state->unk_54) + 0x24) + 0x24) * g_tether_strand_params[3];
    }
    if (flag_is_third_pending_set(target))
        gfx_add_draw_callback_first(DrawMirroredRibbons_pal, moby);
}
