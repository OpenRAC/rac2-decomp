#include "include_asm.h"

#include "common.h"
#include "pvars/flashing_ring.h"
#include "structs/moby.h"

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
    FlashingRingVars *vars;

    vars = moby->pvars;
    moby_release_and_reset_impact_slot(moby);

    switch (moby->state) {
    case 0:
        moby->position[2] = moby->position[2] + 1.0f;
        vars->base_pitch = moby->rot[0];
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
        if (moby->command == 0)
            break;
        moby->flags &= ~MOBY_IS_TARGET;
        anim_start_immediate(moby, 1, 0);
        if (vars->is_active != 0) {
            vars->timer_10 = 8;
            moby->state = 2;
            vars->timer_0C = ((s32)(vars->delay) * 5 + 2) / 6;
        } else {
            moby->state = 2;
            moby->glow_color = g_flashing_ring_color_b;
            vars->timer_0C = 0;
        }
        break;
    case 2:
        if (vars->is_active != 0) {
            if (fast_dec_word_timer(&vars->timer_10) != 0) {
                if (moby->glow_color == g_flashing_ring_color_a)
                    moby->glow_color = g_flashing_ring_color_b;
                else
                    moby->glow_color = g_flashing_ring_color_a;
                vars->timer_10 = 8;
            }
            if (fast_dec_word_timer(&vars->timer_0C) != 0)
                moby->command = 0;
        }
        if ((moby->anim_flags & MOBY_ANIM_ENDED) != 0) {
            if (moby->next_seq == 1)
                anim_start_immediate(moby, 2, 0);
        }
        if (moby->command != 0)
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
