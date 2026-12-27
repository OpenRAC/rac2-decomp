#include "common.h"
#include "pvars/yeedil_boss.h"
#include "pal_frames.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/hero.h"

#include "pvars/cycling_platform.h"
#include "pvars/elevator.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* Updates an elevator that slides between two heights with a sound, and carries anything standing on it (PAL: 50 Hz speed). */
void elevator_update_l20_pal(Moby *moby) {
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
        moby_set_state(moby,YEEDIL_BOSS_STANDS,-1);
        break;
    case YEEDIL_BOSS_STANDS:
        if (flag_is_third_pending_set(moby)) {
            if (hero_is_current_selected_id(moby) || (moby->position[1]-state->middle_y)*(g_hero.motion.pos[1]-state->middle_y) < 0.0f) {
                if (state->is_moving==0) moby_set_state(moby,YEEDIL_BOSS_HOLDS_ORB,-1);
                else moby_set_state(moby,YEEDIL_BOSS_JUMPS,-1);
                if (!snd_is_voice_playing_for_owner(moby,state->slot_index)) state->slot_index=PlayMobySound(0,4,moby);
            }
        }
        break;
    case YEEDIL_BOSS_HOLDS_ORB:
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
                moby_set_state(moby,YEEDIL_BOSS_STANDS,-1);
            }
        } else math_step_value_toward_target(&moby->position[1],&state->speed,state->upper_y,state->acceleration,state->acceleration,0.24000001f);
        break;
    case YEEDIL_BOSS_JUMPS:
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
                moby_set_state(moby,YEEDIL_BOSS_STANDS,-1);
            }
        } else math_step_value_toward_target(&moby->position[1],&state->speed,state->lower_y,state->acceleration,state->acceleration,0.24000001f);
        break;
    }
    FastVecSub(&delta,moby->position,&pos);
    moby_ride_from_poses(&state->ride,&delta,&rot,moby->rot);
}

extern void yeedil_destroy_group_protopets_pal(char *);

/* cycling_platform_update_pal, the PAL copy of cycling_platform_update: the same C, with the four timers at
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
        state->duration = PAL_FRAMES(state->duration);
        state->start_delay = PAL_FRAMES(state->start_delay);
        state->lower_delay = PAL_FRAMES(state->lower_delay);
        state->upper_delay = PAL_FRAMES(state->upper_delay);
        moby_set_flag_bit(moby, 1);
        moby_set_state(moby, YEEDIL_BOSS_CHASES, -1);
        break;
    case YEEDIL_BOSS_STANDS:
        if (flag_set_first_pending(moby) != 0) {
            state->velocity = 0;
            state->timer = state->duration;
        }
        if (fast_dec_word_timer(&state->timer) != 0) {
            moby_set_state(moby, YEEDIL_BOSS_HOLDS_ORB, -1);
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
    case YEEDIL_BOSS_HOLDS_ORB:
        if (flag_set_first_pending(moby) != 0) {
            state->timer = state->start_delay;
        }
        if (fast_dec_word_timer(&state->timer) != 0) {
            moby_set_state(moby, YEEDIL_BOSS_JUMPS, -1);
        }
        break;
    case YEEDIL_BOSS_JUMPS:
        if (flag_set_first_pending(moby) != 0) {
            state->velocity = 0;
            state->timer = state->lower_delay;
        }
        if (fast_dec_word_timer(&state->timer) != 0) {
            moby_set_state(moby, YEEDIL_BOSS_CHASES, -1);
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
    case YEEDIL_BOSS_CHASES:
        if (flag_set_first_pending(moby) != 0) {
            state->timer = state->upper_delay;
        }
        if (fast_dec_word_timer(&state->timer) != 0) {
            moby_set_state(moby, YEEDIL_BOSS_STANDS, -1);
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
    moby_ride_from_poses(&state->ride, &delta, &rot, moby->rot);
}
