#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ElevatorVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ f32 acceleration;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 slot_index;
} ElevatorVars;

/* The private data of the object, as far as this file uses it. */
typedef struct CyclingPlatformVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ f32 speed;
    /* 0x74 */ s32 duration;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 timer;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ f32 unk_8C;
} CyclingPlatformVars;

extern void moby_set_state(int, int, int);
typedef int TI128 __attribute__((mode(TI)));
typedef union {
    TI128 q;
    float f[4];
} Vec4;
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
typedef struct { char pad[0x74]; unsigned char active; char pad2[0x13]; char *owner; } SoundSlot;
extern SoundSlot g_sound_state[];

/* Updates an elevator that slides between two heights with a sound, and carries anything standing on it (PAL: 50 Hz speed). */
void elevator_l20_update_pal(Moby *moby) {
    Vec4 pos, rot, delta;
    ElevatorVars *state = moby->pvars;
    qcopy(&pos, moby->position);
    qcopy(&rot, moby->rot);
    switch (moby->state) {
    case 0:
        state->unk_5C |= 1;
        {
            float target=state->unk_60;
            float start=moby->position[1];
            state->acceleration = 0.0014000001f;
            state->unk_64 = start;
            state->unk_70 = (start+target)*0.5f;
        }
        if (state->unk_78 == 0) state->unk_74=0;
        else state->unk_74=1;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if (flag_is_third_pending_set(moby)) {
            if (hero_is_current_selected_id(moby) || (moby->position[1]-state->unk_70)*(g_hero.motion.pos[1]-state->unk_70) < 0.0f) {
                if (state->unk_74==0) moby_set_state(moby,2,-1);
                else moby_set_state(moby,3,-1);
                if (!snd_is_voice_playing_for_owner(moby,state->slot_index)) state->slot_index=PlayMobySound(0,4,moby);
            }
        }
        break;
    case 2:
        if (flag_set_first_pending(moby)) state->unk_68=0;
        if (math_fabs(state->unk_60-moby->position[1]) < 0.03f) {
            int i=state->slot_index;
            if (i != -1) {
                SoundSlot *slot=(SoundSlot *)((char *)g_sound_state+i*0x70);
                if (slot->owner==moby && slot->active) snd_stop_voice(i);
            }
            state->slot_index=-1;
            if (!moby_is_hit_by_player_or_aim(moby)) {
                state->unk_74=1;
                moby->position[1]=state->unk_60;
                moby_set_state(moby,1,-1);
            }
        } else math_step_value_toward_target(&moby->position[1],&state->unk_68,state->unk_60,state->acceleration,state->acceleration,0.24000001f);
        break;
    case 3:
        if (flag_set_first_pending(moby)) state->unk_68=0;
        if (math_fabs(moby->position[1]-state->unk_64) < 0.03f) {
            int i=state->slot_index;
            if (i != -1) {
                SoundSlot *slot=(SoundSlot *)((char *)g_sound_state+i*0x70);
                if (slot->owner==moby && slot->active) snd_stop_voice(i);
            }
            state->slot_index=-1;
            if (!moby_is_hit_by_player_or_aim(moby)) {
                state->unk_74=0;
                moby->position[1]=state->unk_64;
                moby_set_state(moby,1,-1);
            }
        } else math_step_value_toward_target(&moby->position[1],&state->unk_68,state->unk_64,state->acceleration,state->acceleration,0.24000001f);
        break;
    }
    FastVecSub(&delta,moby->position,&pos);
    mat_combine_and_store((char *)state+0x20,&delta,&rot,moby->rot);
}


extern int fast_dec_word_timer(void *);
extern void moby_set_flag_bit(char *, int);
extern void yeedil_destroy_group_protopets_pal(char *);

/* func_PAL_L20_0044CEB0, the PAL copy of func_L20_004473B0: the same C, with the four timers at
   0x74-0x80 scaled to 50 Hz when the object starts (case 0). */
void cycling_platform_update_pal(Moby *moby) {
    CyclingPlatformVars *state;
    TI128 pos, rot, delta;
    float accel;

    state = moby->pvars;
    qcopy(&pos, moby->position);
    qcopy(&rot, moby->rot);
    switch (moby->state) {
    case 0:
        qcopy(state->unk_60, moby->position);
        state->unk_5C |= 1;
        state->duration = (state->duration * 5 + 2) / 6;
        state->unk_78 = (state->unk_78 * 5 + 2) / 6;
        state->unk_7C = (state->unk_7C * 5 + 2) / 6;
        state->unk_80 = (state->unk_80 * 5 + 2) / 6;
        moby_set_flag_bit(moby, 1);
        moby_set_state((int)moby, 4, -1);
        break;
    case 1:
        if (flag_set_first_pending(moby) != 0) {
            state->unk_88 = 0;
            state->timer = state->duration;
        }
        if (fast_dec_word_timer((char *)state + 0x84) != 0) {
            moby_set_state((int)moby, 2, -1);
        }
        {
            int duration = state->duration;
            float speed = state->speed;
            float start = state->unk_60[2] + speed;
            accel = (speed * 4.0f) / (float)(duration * duration);
            math_step_value_toward_target(&moby->position[2], &state->unk_88, start, accel,
                          accel, accel * (float)duration);
        }
        break;
    case 2:
        if (flag_set_first_pending(moby) != 0) {
            state->timer = state->unk_78;
        }
        if (fast_dec_word_timer((char *)state + 0x84) != 0) {
            moby_set_state((int)moby, 3, -1);
        }
        break;
    case 3:
        if (flag_set_first_pending(moby) != 0) {
            state->unk_88 = 0;
            state->timer = state->unk_7C;
        }
        if (fast_dec_word_timer((char *)state + 0x84) != 0) {
            moby_set_state((int)moby, 4, -1);
        }
        {
            int duration = state->duration;
            float speed = state->speed;
            float start = state->unk_60[2];
            accel = (speed * 4.0f) / (float)(duration * duration);
            math_step_value_toward_target(&moby->position[2], &state->unk_88, start, accel,
                          accel, accel * (float)duration);
        }
        break;
    case 4:
        if (flag_set_first_pending(moby) != 0) {
            state->timer = state->unk_80;
        }
        if (fast_dec_word_timer((char *)state + 0x84) != 0) {
            moby_set_state((int)moby, 1, -1);
        }
        break;
    }
    if (flag_is_third_pending_set(moby) == 0) {
        if (0.0f < state->unk_8C) {
            yeedil_destroy_group_protopets_pal(moby);
            state->unk_8C = -1000.0f;
        }
    }
    FastVecSub(&delta, moby->position, &pos);
    mat_combine_and_store((char *)state + 0x20, &delta, &rot, moby->rot);
}


