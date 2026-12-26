#include "include_asm.h"

#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SwingingMoverVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 cuboid_index;
    /* 0x78 */ s32 sound;
    /* 0x7C */ f32 angle_step;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ s32 timer;
    /* 0x90 */ f32 unk_90[4];
    /* 0xA0 */ f32 unk_A0[4];
    /* 0xB0 */ f32 unk_B0[4];
    /* 0xC0 */ f32 unk_C0[4];
} SwingingMoverVars;

extern char *g_moby_l14_pool __attribute__((sda));
extern SoundVoices g_sound_state;
extern void moby_set_state(void *, int, int);
extern void FastVecSub(void *dst, void *a, void *b);
extern float FastVecLength(void *);
extern void FastVecCross(void *dst, void *a, void *b);
extern int moby_count_used_child_slots(char *);
extern int flag_set_first_pending(void *);
extern int IsPointInCuboid(void *, int);
extern void moby_wake_children(char *);
extern int fast_dec_word_timer(int *);
extern int hero_is_current_selected_id(void *);
extern float fast_vec_dist(void *, void *);
extern int PlayMobySound(int, int, void *);
extern void snd_stop_voice(int);
extern void moby_place_from_group_matrices(char *, float);
extern void moby_clear_dead_linked(char *);
extern void mat_combine_and_store(void *, void *, void *, void *);

/* A two-position mover. State 0 stores its two end points (which one is the current
   position depends on word 0x70) and each linked entity's distance to them; state 1 waits on
   func_002ACBC8; states 3 and 4 re-arm the timer at 0x8C and, once func_L00_00324120 says so
   or the player has moved to the other side of the object, start the turn (states 5 and 6),
   which steps func_L14_003DE360 until the angle at 0x80 reaches 0 or pi/2 and then stops the
   object's sound. */
void swinging_mover_update_pal(Moby *self)
{
    float pos[4] __attribute__((aligned(16)));
    float rot[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float d1[4] __attribute__((aligned(16)));
    float d2[4] __attribute__((aligned(16)));
    SwingingMoverVars *vars = self->pvars;
    char **ent;
    float *dist;
    int i;
    float length;
    int side;
    VoicePoolRow *sound;

    qcopy(pos, self->position);
    qcopy(rot, self->rot);

    switch ((unsigned char)(s8)self->state) {
    case 0:
        self->flags |= MOBY_OWN_MATRIX;
        vars->angle_step = 0.0087266471f;
        vars->sound = -1;
        vars->unk_5C |= 1;
        if (vars->unk_70 != 0) {
            qcopy(vars->unk_90, self->position);
            qcopy(vars->unk_A0, vars->unk_60);
            vars->unk_80 = 1.5707964f;
            moby_set_state(self, 4, -1);
        } else {
            qcopy(vars->unk_A0, self->position);
            qcopy(vars->unk_90, vars->unk_60);
            vars->unk_80 = 0.0f;
            moby_set_state(self, 3, -1);
        }
        qcopy(vars->unk_B0, vars->unk_A0);
        vars->unk_B0[2] = vars->unk_90[2];
        FastVecSub(d1, vars->unk_A0, vars->unk_B0);
        vars->unk_84 = FastVecLength(d1);
        FastVecSub(d2, vars->unk_90, vars->unk_B0);
        vars->unk_88 = FastVecLength(d2);
        FastVecCross(vars->unk_C0, d2, d1);
        ent = (char **)((char *)vars + 0xE0);
        dist = (float *)((char *)vars + 0xF0);
        /* The four linked-entity ids are the words at st+0xD0, just before the distances at
           st+0xF0, so each one is read eight words back from its distance. */
        for (i = 3; i >= 0; i--) {
            if (*(int *)(dist - 8) > 0) {
                *ent = g_moby_l14_pool + (*(int *)(dist - 8) << 8);
                FastVecSub(d1, *ent + 0x10, vars->unk_B0);
                length = FastVecLength(d1);
                if ((unsigned char)(s8)self->state == 4) {
                    dist[0] = length;
                    dist[4] = vars->unk_84 - vars->unk_88 + length;
                } else {
                    dist[4] = length;
                    dist[0] = vars->unk_88 - vars->unk_84 + length;
                }
            } else {
                *ent = 0;
            }
            ent++;
            dist++;
        }
        if (moby_count_used_child_slots(self) != 0 && vars->cuboid_index >= 0) {
            moby_set_state(self, 1, -1);
        }
        break;
    case 1:
        flag_set_first_pending(self);
        if (IsPointInCuboid(&g_hero.motion, vars->cuboid_index) != 0) {
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        moby_set_state(self, 3, -1);
    case 3:
    case 4:
        if (flag_set_first_pending(self) != 0) {
            moby_wake_children(self);
            vars->timer = 83;
        }
        fast_dec_word_timer((int *)&vars->timer);
        if (hero_is_current_selected_id(self) == 0) {
            if (!(fast_vec_dist(g_hero.motion.pos, self->position) < 30.0f)) {
                break;
            }
            /* Which end the player is nearer; the object's own nearer end must differ. */
            side = fast_vec_dist(g_hero.motion.pos, vars->unk_90) > fast_vec_dist(g_hero.motion.pos, vars->unk_A0);
            if ((side ^ (fast_vec_dist(self->position, vars->unk_90) > fast_vec_dist(self->position, vars->unk_A0))) == 0) {
                break;
            }
        }
        if (moby_count_used_child_slots(self) == 0 && vars->timer <= 0) {
            if ((unsigned char)(s8)self->state == 4) {
                moby_set_state(self, 5, -1);
            } else {
                moby_set_state(self, 6, -1);
            }
        }
        break;
    case 5:
        if (flag_set_first_pending(self) != 0) {
            vars->sound = PlayMobySound(0, 4, self);
        }
        if (vars->unk_80 > 0.0f) {
            moby_place_from_group_matrices(self, -vars->angle_step);
        } else {
            if (vars->sound >= 0) {
                if (vars->sound != -1) {
                    sound = VOICE_ROW(vars->sound);
                    if ((char *)sound->voice.moby == self && sound->voice.state) {
                        snd_stop_voice(vars->sound);
                    }
                }
                vars->sound = -1;
            }
            if (hero_is_current_selected_id(self) == 0) {
                moby_set_state(self, 3, -1);
            }
        }
        break;
    case 6:
        if (flag_set_first_pending(self) != 0) {
            vars->sound = PlayMobySound(0, 4, self);
        }
        if (vars->unk_80 < 1.5707964f) {
            moby_place_from_group_matrices(self, vars->angle_step);
        } else {
            if (vars->sound >= 0) {
                if (vars->sound != -1) {
                    sound = VOICE_ROW(vars->sound);
                    if ((char *)sound->voice.moby == self && sound->voice.state) {
                        snd_stop_voice(vars->sound);
                    }
                }
                vars->sound = -1;
            }
            if (hero_is_current_selected_id(self) == 0) {
                moby_set_state(self, 4, -1);
            }
        }
        break;
    }
    moby_clear_dead_linked(self);
    FastVecSub(delta, self->position, pos);
    mat_combine_and_store((char *)vars + 0x20, delta, rot, self->rot);
}
