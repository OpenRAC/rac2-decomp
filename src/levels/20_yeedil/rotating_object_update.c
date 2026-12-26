#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RotatingObjectVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 range;
    /* 0x74 */ f32 speed;
    /* 0x78 */ s32 timer;
    /* 0x7C */ u32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ void *unk_84;
    /* 0x88 */ void *child;
    /* 0x8C */ u8 pad_8C[0x4];
    /* 0x90 */ s32 slot;
} RotatingObjectVars;

typedef int Quadword __attribute__((mode(TI)));
typedef union { Quadword q; float f[4]; } Vector;
typedef struct PoolRecord64 PoolRecord64;
extern unsigned char g_sound_state[];
extern void moby_set_state(unsigned char *, unsigned char, int);
extern void moby_init_child_from_parent(void *, void *);
extern int flag_set_first_pending(unsigned char *);
extern int fast_dec_word_timer(int *);
extern float FastAddRotations(float, float);
extern int PlayMobySound(int, int, char *);
extern void snd_stop_voice(int);
extern int hero_is_current_selected_id(int);
extern PoolRecord64 *cam_alloc_override_slot(int);
extern void cam_end_override(unsigned char *);
extern void object_fill_settings_block(char *);
extern void FastVecSub(void *, const void *, const void *);
extern void mat_combine_and_store(void *, const void *, const void *, const void *);
extern void glow_flicker_update(void *, float *, int);
extern void DeleteMoby(void *);
extern void FastVecScale(void *, const void *, float);
extern void FastVecAdd(void *, const void *, const void *);
extern void func_002A0F48(void *);
extern Vector g_camera_l20_position;

/* Updates moby class 4464: a rotating object that turns for a set time, plays a sound while turning, and keeps a copy of itself and any riders moving with it. */
void rotating_object_update(Moby *moby) {
    Vector oldPosition, oldRotation, delta, offset;
    RotatingObjectVars *state = moby->pvars;
    unsigned char *child;
    unsigned char *slot;
    int index;
    oldPosition.q = *(Quadword *)moby->position;
    oldRotation.q = *(Quadword *)moby->rot;
    switch (moby->state) {
    case 0: {
        float speed = state->speed * 0.017453294f;
        float range = 6.2831854820251465f;
        float one = 1.0f;
        unsigned int saved_value;
        state->unk_5C |= 1;
        state->range = range;
        state->speed = speed;
        saved_value = moby->unk_BC;
        state->unk_60 = 0;
        state->unk_68 = 0;
        state->unk_80 = 0;
        state->unk_7C = saved_value;
        state->unk_64 = one;
        state->unk_6C = one;
        moby_set_state(moby, 1, -1);
        break;
    }
    case 1:
        if ((unsigned)moby->unk_BC != state->unk_7C) {
            if (!state->child) {
                if (!(state->child = CreateMoby(moby->oclass)))
                    goto clone_failed;
            }
            {
                moby_init_child_from_parent(state->child, 0);
                *(unsigned short *)(((unsigned char *)state->child) + 0x34) |= 2;
                *(int *)(((unsigned char *)state->child) + 0x98) = 0;
                (((unsigned char *)state->child))[0x23] = 0;
            }
clone_failed:
            {
                float sign = -1.0f;
                if (g_hero.motion.pos[1] <= moby->position[1]) sign = 1.0f;
                state->unk_64 = sign;
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(moby)) state->timer = (int)(state->range / state->speed);
        if (!fast_dec_word_timer((int *)&state->timer)) {
            moby->rot[2] = FastAddRotations(moby->rot[2], state->speed);
            slot = state->slot * 0x70 + g_sound_state;
            if (*(unsigned char **)(slot + 0x88) != moby || !slot[0x74])
                state->slot = PlayMobySound(1, 4, (char *)moby);
        } else {
            moby->unk_BC = *(unsigned char *)&state->unk_7C;
            moby_set_state(moby, 1, -1);
            index = state->slot;
            if (index != -1) {
                unsigned char *stoppedSlot = index * 0x70 + g_sound_state;
                if (*(unsigned char **)(stoppedSlot + 0x88) == moby && stoppedSlot[0x74])
                    snd_stop_voice(index);
            }
            state->slot = -1;
        }
        break;
    }
    if (hero_is_current_selected_id((int)moby) && !state->unk_80) {
        state->unk_84 = cam_alloc_override_slot(5);
        state->unk_80 = 1;
        object_fill_settings_block((char *)moby);
    } else if (!hero_is_current_selected_id((int)moby) && state->unk_80) {
        cam_end_override(state->unk_84);
        state->unk_80 = 0;
    }
    FastVecSub(&delta, moby->position, &oldPosition);
    mat_combine_and_store((unsigned char *)state + 0x20, &delta, &oldRotation, moby->rot);
    child = state->child;
    if (child) {
        glow_flicker_update(child, (float *)((unsigned char *)state + 0x8C), moby->state == 2);
        child = state->child;
        if (!child[0x23]) {
            DeleteMoby(child);
            state->child = 0;
        } else {
            *(Quadword *)(child + 0xF0) = *(Quadword *)moby->rot;
            FastVecSub(&offset, &g_camera_l20_position, moby->position);
            FastVecScale(&offset, &offset, 0.01f);
            FastVecAdd(((unsigned char *)state->child) + 0x10, &offset, moby->position);
            func_002A0F48(state->child);
        }
    }
}
