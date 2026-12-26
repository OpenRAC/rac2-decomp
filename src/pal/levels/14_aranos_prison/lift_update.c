#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AranosPrisonLiftVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 sound;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 acceleration;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ s32 cuboid_index;
} AranosPrisonLiftVars;

typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
extern void FastVecSub(void *dst, void *a, void *b);
typedef struct { char pad[0x74]; unsigned char active; char pad2[0x13]; char *owner; } PrisonLiftVoice;
extern char g_sound_state[];
extern int flag_set_first_pending(char *self);
extern int hero_is_current_selected_id(char *);
extern int IsPointInCuboid(void *, int);
extern int snd_is_voice_playing_for_owner(char *, int);
extern int PlayMobySound(int, int, char *);
extern void snd_stop_voice(int);
extern int moby_is_hit_by_player_or_aim(char *);
extern void moby_set_state(void *, int, int);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern void FastVecSub(void *dst, void *a, void *b);
extern char g_sound_state[];
extern int flag_set_first_pending(char *self);
extern void gfx_add_draw_callback_third(void (*f)(char *), char *arg);

/* A lift that travels between its start height (0x68) and its target (0x64): state 0 sets it
   up, state 1 waits for the hero (or a trigger) and starts it with its travel sound, states 2
   and 3 ease it up and down and stop the sound on arrival. Riders follow its movement. */
void lift_l14_update_pal(Moby *moby)
{
    Vec pos, rot, delta;
    AranosPrisonLiftVars *state = moby->pvars;
    int sound;

    qcopy(&pos, moby->position);
    qcopy(&rot, moby->rot);
    switch (moby->state) {
    case 0:
        state->unk_5C |= 1;
        {
            float target = state->unk_64;
            float start = moby->position[2];
            state->sound = -1;
            state->acceleration = 0.0014000001f;
            state->unk_68 = start;
            state->unk_70 = 0;
            state->unk_80 = (start + target) * 0.5f;
        }
        if (state->unk_60 == 0) state->unk_6C = 0;
        else state->unk_6C = 1;
        moby->state = 1;
        break;
    case 1:
        if (g_hero.vehicle_mode == HERO_AS_CLANK && state->unk_84) {
            if (state->unk_6C == 1) {
                moby_set_state(moby, 2, -1);
                state->sound = PlayMobySound(0, 4, moby);
            }
        } else if (hero_is_current_selected_id(moby)
                   || ((moby->position[2] - state->unk_80) * (g_hero.motion.pos[2] - state->unk_80) < 0.0f
                       && state->unk_70)) {
            if (state->unk_6C == 0) {
                moby_set_state(moby, 3, -1);
                if (!snd_is_voice_playing_for_owner(moby, state->sound))
                    state->sound = PlayMobySound(0, 4, moby);
            } else {
                moby_set_state(moby, 2, -1);
                if (!snd_is_voice_playing_for_owner(moby, state->sound))
                    state->sound = PlayMobySound(0, 4, moby);
            }
        }
        break;
    case 2:
        if (flag_set_first_pending(moby)) {
            state->unk_78 = 0.0f;
            (state->unk_70)++;
        }
        if (state->unk_64 - moby->position[2] < 0.03f) {
            sound = state->sound;
            if (sound != -1) {
                PrisonLiftVoice *voice = (PrisonLiftVoice *)(g_sound_state + sound * 0x70);
                if (voice->owner == moby && voice->active) snd_stop_voice(sound);
            }
            state->sound = -1;
            if (!moby_is_hit_by_player_or_aim(moby)) {
                state->unk_6C = 0;
                moby->position[2] = state->unk_64;
                moby_set_state(moby, 1, -1);
            }
        } else math_step_value_toward_target(&moby->position[2], &state->unk_78, state->unk_64, state->acceleration, state->acceleration, 0.120000005f);
        break;
    case 3:
        if (flag_set_first_pending(moby)) {
            state->unk_78 = 0.0f;
            (state->unk_70)++;
        }
        if (moby->position[2] - state->unk_68 < 0.03f) {
            sound = state->sound;
            if (sound != -1) {
                PrisonLiftVoice *voice = (PrisonLiftVoice *)(g_sound_state + sound * 0x70);
                if (voice->owner == moby && voice->active) snd_stop_voice(sound);
            }
            state->sound = -1;
            if (!moby_is_hit_by_player_or_aim(moby)) {
                state->unk_6C = 1;
                moby->position[2] = state->unk_68;
                moby_set_state(moby, 1, -1);
            }
        } else {
            int ridden = hero_is_current_selected_id(moby) != 0;
            int away = IsPointInCuboid((Vec *)&g_hero.motion, state->cuboid_index) == 0;
            if (ridden || away)
                math_step_value_toward_target(&moby->position[2], &state->unk_78, state->unk_68, state->acceleration, state->acceleration, 0.120000005f);
        }
        break;
    }
    FastVecSub(&delta, moby->position, &pos);
    mat_combine_and_store((char *)state + 0x20, &delta, &rot, moby->rot);
}

