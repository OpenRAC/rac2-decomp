#include "names.h"
/* func_PAL_L10_0041AD3C, the PAL copy of func_L05_004170C8 in levels 10 and 15: the same C as
   func_PAL_L05_0041BD98, where the move time 2000000 becomes 1666667 and both random 180..240
   delays are scaled by 5/6 for 50 Hz. */
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FeltzinFollowerUpdateVars {
    /* 0x00 */ u8 pad_00[0x1B0];
    /* 0x1B0 */ s32 unk_1B0;
    /* 0x1B4 */ s32 unk_1B4;
    /* 0x1B8 */ s32 unk_1B8;
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ s32 sound_1C0;
    /* 0x1C4 */ s32 sound_1C4;
    /* 0x1C8 */ s32 timer;
} FeltzinFollowerUpdateVars;

extern void *state_get_stored_pointer_value(void);
extern void moby_init_spawned_effect_pal(void *);
extern void level_append_object(int, int, int, int);
extern void moby_reset_counters_and_flag(void *);
extern char *moby_get_motion_data(void *);
extern void follower_set_state(void *, unsigned int);
extern void follower_set_push_vector(void *, void *);
extern int follower_has_reached_target(void *);
extern void follower_l05_update_pal(void *);
extern void moby_check_player_in_view_and_range(void *, int, float);
extern float fast_vec_dist(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float FastVecDot(void *, void *);
extern int fast_dec_word_timer(void *);
extern int snd_play_from_class_bank(int, int, void *, int);
extern float math_random_float_range(float, float);
extern int FloatToInt(float);
extern void moby_spawn_tail_marks_pal(void *);
extern int g_route_l05_flag __attribute__((sda));
extern int g_gate_l05_path_index NOT_SDA;
extern char *g_gate_l05_path_table[];
extern char *g_feltzin_target_mobys MACRO_ADDR;
extern SoundVoices g_sound_state;

typedef struct { u8 pad[0x11C]; int mode; } Movement;
/* Updates the Feltzin gate follower: waits for its start, walks the gate path to the end, then reacts to nearby targets with sounds (PAL: 50 Hz timings). */
void feltzin_follower_update_pal(Moby *actor)
{
    Vec4 direction, facing;
    FeltzinFollowerUpdateVars *state = actor->pvars;
    u8 *movement;
    char *path;
    int one, mode;
    if (actor->state == 0) {
        actor->update_dist = 0xFF;
        if (state_get_stored_pointer_value() == 0)
            return;
        moby_init_spawned_effect_pal(actor);
        if (state->unk_1B4 != 0)
            level_append_object((int)actor, (int)moby_reset_counters_and_flag, 0, 0);
        g_route_l05_flag = 0;
        return;
    }
    movement = (u8 *)moby_get_motion_data(actor);
    if (*(int *)(movement + 0x110) == 0)
        return;
    path = g_gate_l05_path_table[g_gate_l05_path_index];
    one = 1;
    follower_set_state(actor, 11);
    if (state->unk_1B8 == 0) {
        state->unk_1B8 = one;
        state->unk_1BC = one;
        qcopy(actor->position, path + 0x10);
        state->unk_1BC = 2;
        follower_set_push_vector(actor, path + 0x20);
        FastVecSub(movement + 0x90, movement + 0x60, actor->position);
        vec_scale_to_length(movement + 0x90, movement + 0x90, 1.0f);
        *(int *)(movement + 0x130) = 1666667;
    } else if (follower_has_reached_target(actor) != 0) {
        int next = state->unk_1BC;
        if (next >= *(int *)path)
            g_route_l05_flag = one;
        else {
            state->unk_1BC = next + 1;
            follower_set_push_vector(actor, path + (next * 16 + 16));
            *(int *)(movement + 0x130) = 1666667;
        }
    }
    if (g_route_l05_flag == 0) {
        follower_l05_update_pal(actor);
        moby_check_player_in_view_and_range(actor, 1, 32.0f);
    }
    mode = *(int *)(movement + 0x110);
    if (mode == 1) {
        if (state->unk_1B0 != -1) {
            u8 *other;
            ((Movement *)movement)->mode = mode;
            other = (u8 *)g_feltzin_target_mobys + (state->unk_1B0 << 8);
            *(u8 **)(movement + 0x120) = other;
            if (fast_vec_dist(other + 0x10, actor->position) < 15.0f) {
                float alignment;
                FastVecSub(&direction, actor->position, *(u8 **)(movement + 0x120) + 0x10);
                vec_scale_to_length(&direction, &direction, 1.0f);
                vec_scale_to_length(&facing, *(u8 **)(movement + 0x120) + 0xC0, 1.0f);
                alignment = FastVecDot(&facing, &direction);
                if (alignment > 0.4f) {
                    if (fast_dec_word_timer((u8 *)state + 0x1C8) != 0) {
                        state->sound_1C4 = snd_play_from_class_bank(14, 0, actor, 0xFBF);
                        state->timer = ((s32)FloatToInt(math_random_float_range(180.0f, 240.0f)) * 5 + 2) / 6;
                    }
                } else if (alignment < -0.4f && fast_dec_word_timer((u8 *)state + 0x1C8) != 0) {
                    snd_play_from_class_bank(11, 0, actor, 0xFBF);
                    state->timer = ((s32)FloatToInt(math_random_float_range(180.0f, 240.0f)) * 5 + 2) / 6;
                }
            }
        }
        moby_spawn_tail_marks_pal(actor);
    }
    {
        VoicePoolRow *sound = VOICE_ROW(state->sound_1C0);
        if ((u8 *)sound->voice.moby != actor || sound->voice.state == VOICE_FREE)
            state->sound_1C0 = snd_play_from_class_bank(0, 6, actor, 0xF82);
    }
}
