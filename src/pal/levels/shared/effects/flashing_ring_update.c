#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FlashingRingUpdateVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ s32 timer_0C;
    /* 0x10 */ s32 timer_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x38];
    /* 0x50 */ s32 unk_50;
} FlashingRingUpdateVars;

extern void moby_release_and_reset_impact_slot(char *);
extern void anim_start_blended_pal(char *, int, int, int);
extern void anim_start_immediate(char *, int, int);
extern int fast_dec_word_timer(char *);
extern const int g_flashing_ring_color_a __attribute__((sda));
extern const int g_flashing_ring_color_b __attribute__((sda));
extern int fast_dec_word_timer(char *);

/* brings the ring out of the ground, then lets it spin and hand itself over */
void flashing_ring_update_pal(Moby *moby)
{
    FlashingRingUpdateVars *vars;

    vars = moby->pvars;
    moby_release_and_reset_impact_slot(moby);

    switch (moby->state) {
    case 0:
        moby->position[2] = moby->position[2] + 1.0f;
        vars->unk_14 = moby->rot[0];
        moby->state = 1;
        if (moby->next_seq != 0)
            anim_start_blended_pal(moby, 0, 0, 0xA);
        vars->unk_50 = 0;
        moby->flags |= MOBY_IS_TARGET;
        break;
    case 1:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) != 0) {
            if (moby->next_seq != 0)
                anim_start_immediate(moby, 0, 0);
        }
        if (moby->unk_BC == 0)
            break;
        moby->flags &= ~MOBY_IS_TARGET;
        anim_start_immediate(moby, 1, 0);
        if (vars->unk_00 != 0) {
            vars->timer_10 = 8;
            moby->state = 2;
            vars->timer_0C = ((s32)(vars->unk_04) * 5 + 2) / 6;
        } else {
            moby->state = 2;
            moby->glow_color = g_flashing_ring_color_b;
            vars->timer_0C = 0;
        }
        break;
    case 2:
        if (vars->unk_00 != 0) {
            if (fast_dec_word_timer((char *)vars + 0x10) != 0) {
                if (moby->glow_color == g_flashing_ring_color_a)
                    moby->glow_color = g_flashing_ring_color_b;
                else
                    moby->glow_color = g_flashing_ring_color_a;
                vars->timer_10 = 8;
            }
            if (fast_dec_word_timer((char *)vars + 0xC) != 0)
                moby->unk_BC = 0;
        }
        if ((moby->anim_flags & MOBY_ANIM_ENDED) != 0) {
            if (moby->next_seq == 1)
                anim_start_immediate(moby, 2, 0);
        }
        if (moby->unk_BC != 0)
            break;
        if ((moby->anim_flags & MOBY_ANIM_ENDED) != 0) {
            moby->flags |= MOBY_IS_TARGET;
            anim_start_immediate(moby, 3, 0);
            moby->state = 1;
            moby->glow_color = g_flashing_ring_color_a;
        }
        break;
    }
}
