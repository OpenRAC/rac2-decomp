#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyApplyHitDamageGameVars {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 timer_28;
    /* 0x2C */ s32 timer_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
} MobyApplyHitDamageGameVars;

extern char *moby_get_hit(char *, int, int);
extern int fast_dec_word_timer(int *);
extern int PlayMobySound(int, int, char *);
extern void gfx_start_color_fade_pal(char *, char *);
extern void vec_add_random_offset(float *, float);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern void gfx_update_color_fade_pal(char *, char *);

/* Checks whether something hit the object. It takes damage from each hit and bursts when its health runs out (PAL copy). */
void moby_apply_hit_damage_game_pal(Moby *object)
{
    MobyApplyHitDamageGameVars *state = object->pvars;
    char *hit = moby_get_hit(object, 0x30001, 0);
    float direction[4];

    fast_dec_word_timer((int *)&state->timer_28);
    fast_dec_word_timer((int *)&state->timer_2C);
    if (hit != 0 && (*(int *)(hit + 0x20) != state->unk_34 ||
                     state->timer_28 == 0)) {
        state->unk_34 = *(int *)(hit + 0x20);
        state->timer_28 = 25;
        if (state->timer_2C == 0) {
            if (*(unsigned short *)(hit + 0x28) == 0x101 && state->unk_30 == 0) {
                state->timer_2C = 83;
                state->unk_30 = 1;
            } else {
                state->unk_30 = 0;
            }
        }
        PlayMobySound(0, 0, object);
        state->unk_24 -= *(float *)(hit + 0x2C);
        gfx_start_color_fade_pal(object, state);
        if (state->unk_24 < 0.0f) {
            vec_add_random_offset(direction, 0.6f);
            SpawnExplosionEffects_pal(object, direction, 0, 0.0f, 0.0f, 0, 0, 0,
                         4.0f, 3.0f, 9.0f, 1.0f, 2, 12.0f, 1, 1, -1, 0, 0x810001);
            object->state = 6;
        }
    }
    ((unsigned char *)object)[0xA8] = 0xFF;
    gfx_update_color_fade_pal(object, state);
}


/* func_PAL_0030FCE8 is defined in 0030F2B0-spring.c. */

