#include "include_asm.h"

#include "common.h"
#include "pvars/cycling_platform.h"
#include "pvars/elevator.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern void moby_set_state(int, int, int);
extern void FastVecSub(void *, void *, void *);
extern int flag_set_first_pending(char *);
extern int flag_is_third_pending_set(char *);
extern float math_step_value_toward_target(char *, char *, float, float, float, float);
extern int PlayMobySound(int, int, char *);
extern int flag_set_first_pending(char *);
extern int flag_is_third_pending_set(char *);
extern float math_step_value_toward_target(char *, char *, float, float, float, float);
extern int hero_is_current_selected_id(char *);
extern float math_fabs(float);
extern int snd_is_voice_playing_for_owner(char *, int);
extern int PlayMobySound(int, int, char *);
extern void snd_stop_voice(int);
extern int moby_is_hit_by_player_or_aim(char *);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern SoundVoices g_sound_state;

/* Updates an elevator that slides between two heights with a sound, and carries anything standing on it (PAL: 50 Hz speed). */
void elevator_l20_update_pal(Moby *moby) {
    Vec4 pos, rot, delta;
    ElevatorVars *state = moby->pvars;
    qcopy(&pos, moby->position);
    qcopy(&rot, moby->rot);
    switch (moby->state) {
    case 0:
        state->ride.flags |= 1;
        {
            float target=state->upper_y;
            float start=moby->position[1];
            state->acceleration = 0.0014000001f;
            state->lower_y = start;
            state->middle_y = (start+target)*0.5f;
        }
        if (state->is_allowed == 0) state->is_moving=0;
        else state->is_moving=1;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if (flag_is_third_pending_set(moby)) {
            if (hero_is_current_selected_id(moby) || (moby->position[1]-state->middle_y)*(g_hero.motion.pos[1]-state->middle_y) < 0.0f) {
                if (state->is_moving==0) moby_set_state(moby,2,-1);
                else moby_set_state(moby,3,-1);
                if (!snd_is_voice_playing_for_owner(moby,state->slot_index)) state->slot_index=PlayMobySound(0,4,moby);
            }
        }
        break;
    case 2:
        if (flag_set_first_pending(moby)) state->speed=0;
        if (math_fabs(state->upper_y-moby->position[1]) < 0.03f) {
            int i=state->slot_index;
            if (i != -1) {
                VoicePoolRow *slot = VOICE_ROW(i);
                if ((char *)slot->voice.moby==moby && slot->voice.state) snd_stop_voice(i);
            }
            state->slot_index=-1;
            if (!moby_is_hit_by_player_or_aim(moby)) {
                state->is_moving=1;
                moby->position[1]=state->upper_y;
                moby_set_state(moby,1,-1);
            }
        } else math_step_value_toward_target(&moby->position[1],&state->speed,state->upper_y,state->acceleration,state->acceleration,0.24000001f);
        break;
    case 3:
        if (flag_set_first_pending(moby)) state->speed=0;
        if (math_fabs(moby->position[1]-state->lower_y) < 0.03f) {
            int i=state->slot_index;
            if (i != -1) {
                VoicePoolRow *slot = VOICE_ROW(i);
                if ((char *)slot->voice.moby==moby && slot->voice.state) snd_stop_voice(i);
            }
            state->slot_index=-1;
            if (!moby_is_hit_by_player_or_aim(moby)) {
                state->is_moving=0;
                moby->position[1]=state->lower_y;
                moby_set_state(moby,1,-1);
            }
        } else math_step_value_toward_target(&moby->position[1],&state->speed,state->lower_y,state->acceleration,state->acceleration,0.24000001f);
        break;
    }
    FastVecSub(&delta,moby->position,&pos);
    mat_combine_and_store(&state->ride,&delta,&rot,moby->rot);
}

extern int fast_dec_word_timer(void *);
extern void moby_set_flag_bit(char *, int);
extern void yeedil_destroy_group_protopets_pal(char *);

/* func_PAL_L20_0044CEB0, the PAL copy of func_L20_004473B0: the same C, with the four timers at
   0x74-0x80 scaled to 50 Hz when the object starts (case 0). */
void cycling_platform_update_pal(Moby *moby) {
    CyclingPlatformVars *state;
    VecQuad pos, rot, delta;
    float accel;

    state = moby->pvars;
    qcopy(&pos, moby->position);
    qcopy(&rot, moby->rot);
    switch (moby->state) {
    case 0:
        qcopy(state->start_position, moby->position);
        state->ride.flags |= 1;
        state->duration = (state->duration * 5 + 2) / 6;
        state->start_delay = (state->start_delay * 5 + 2) / 6;
        state->lower_delay = (state->lower_delay * 5 + 2) / 6;
        state->upper_delay = (state->upper_delay * 5 + 2) / 6;
        moby_set_flag_bit(moby, 1);
        moby_set_state((int)moby, 4, -1);
        break;
    case 1:
        if (flag_set_first_pending(moby) != 0) {
            state->velocity = 0;
            state->timer = state->duration;
        }
        if (fast_dec_word_timer(&state->timer) != 0) {
            moby_set_state((int)moby, 2, -1);
        }
        {
            int duration = state->duration;
            float speed = state->speed;
            float start = state->start_position[2] + speed;
            accel = (speed * 4.0f) / (float)(duration * duration);
            math_step_value_toward_target(&moby->position[2], &state->velocity, start, accel,
                          accel, accel * (float)duration);
        }
        break;
    case 2:
        if (flag_set_first_pending(moby) != 0) {
            state->timer = state->start_delay;
        }
        if (fast_dec_word_timer(&state->timer) != 0) {
            moby_set_state((int)moby, 3, -1);
        }
        break;
    case 3:
        if (flag_set_first_pending(moby) != 0) {
            state->velocity = 0;
            state->timer = state->lower_delay;
        }
        if (fast_dec_word_timer(&state->timer) != 0) {
            moby_set_state((int)moby, 4, -1);
        }
        {
            int duration = state->duration;
            float speed = state->speed;
            float start = state->start_position[2];
            accel = (speed * 4.0f) / (float)(duration * duration);
            math_step_value_toward_target(&moby->position[2], &state->velocity, start, accel,
                          accel, accel * (float)duration);
        }
        break;
    case 4:
        if (flag_set_first_pending(moby) != 0) {
            state->timer = state->upper_delay;
        }
        if (fast_dec_word_timer(&state->timer) != 0) {
            moby_set_state((int)moby, 1, -1);
        }
        break;
    }
    if (flag_is_third_pending_set(moby) == 0) {
        if (0.0f < state->target_z) {
            yeedil_destroy_group_protopets_pal(moby);
            state->target_z = -1000.0f;
        }
    }
    FastVecSub(&delta, moby->position, &pos);
    mat_combine_and_store(&state->ride, &delta, &rot, moby->rot);
}

