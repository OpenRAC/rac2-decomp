#include "include_asm.h"

#include "common.h"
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
    char *vars;

    vars = moby->pvars;
    moby_release_and_reset_impact_slot(moby);

    switch (moby->state) {
    case 0:
        moby->position[2] = moby->position[2] + 1.0f;
        *(float *)(vars + 0x14) = moby->rot[0];
        moby->state = 1;
        if (moby->next_seq != 0)
            anim_start_blended_pal(moby, 0, 0, 0xA);
        *(int *)(vars + 0x50) = 0;
        moby->flags |= 0x1000;
        break;
    case 1:
        if ((moby->anim_flags & 2) != 0) {
            if (moby->next_seq != 0)
                anim_start_immediate(moby, 0, 0);
        }
        if (moby->unk_BC == 0)
            break;
        moby->flags &= 0xEFFF;
        anim_start_immediate(moby, 1, 0);
        if (*(int *)(vars + 0x0) != 0) {
            *(int *)(vars + 0x10) = 8;
            moby->state = 2;
            *(int *)(vars + 0xC) = ((s32)(*(int *)(vars + 0x4)) * 5 + 2) / 6;
        } else {
            moby->state = 2;
            moby->glow_color = g_flashing_ring_color_b;
            *(int *)(vars + 0xC) = 0;
        }
        break;
    case 2:
        if (*(int *)(vars + 0x0) != 0) {
            if (fast_dec_word_timer(vars + 0x10) != 0) {
                if (moby->glow_color == g_flashing_ring_color_a)
                    moby->glow_color = g_flashing_ring_color_b;
                else
                    moby->glow_color = g_flashing_ring_color_a;
                *(int *)(vars + 0x10) = 8;
            }
            if (fast_dec_word_timer(vars + 0xC) != 0)
                moby->unk_BC = 0;
        }
        if ((moby->anim_flags & 2) != 0) {
            if (moby->next_seq == 1)
                anim_start_immediate(moby, 2, 0);
        }
        if (moby->unk_BC != 0)
            break;
        if ((moby->anim_flags & 2) != 0) {
            moby->flags |= 0x1000;
            anim_start_immediate(moby, 3, 0);
            moby->state = 1;
            moby->glow_color = g_flashing_ring_color_a;
        }
        break;
    }
}
