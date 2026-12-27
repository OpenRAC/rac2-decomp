#include "common.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/hero.h"

/* pulsing_l12_light_group_update_pal, the PAL copy of pulsing_light_group_update: the same C, where the period in word 8
   is scaled to 50 Hz and the frame counter is read with lui/lw instead of through $gp. The scale
   builds in the local's own register (retail's sll/addu/addiu/mflo all target it) only outside a
   loop's preserved subexpressions, so both loops call an inline helper that holds the colour.

   A unit of its own: -g (config/cflags.txt) gives the line label that
   puts retail's two-nop floor in front of each div.s (docs/build/compiler-notes.md, "Division/root
   scheduling and padding"), and -G8 is the template's flag. */

extern u8 *g_moby_pool_start_l12[3] __attribute__((sda)); /* entity base, read bare (lui/lw) */
extern s16 *g_moby_group_lists_l12[];
extern int g_level_frame_count_l12;
extern char g_str_pulsing_light_debug_a[], g_str_pulsing_light_debug_b[];
extern void STUB_printf(void *, int);

static inline int pulse_colour(int *vars) {
    int period = PAL_FRAMES(vars[8]);
    float phase = IntToFloat(g_level_frame_count_l12 % period) * 6.2831855f / IntToFloat(period) - 3.1415927f;

    return PulseColor(vars[10], vars[11], phase);
}

/* State 0 packs two colours from the byte values in words 0-3 and 4-7 into words 10 and 11
 * and counts the target ids in words 12-15 (up to four, ended by -1) into word 9; state 1,
 * once moby_count_group_not_in_state reports two or more for its group (+0x21), sets the colour (+0x78) of each
 * group member whose +0x31 flag is set; states 1 and 2 set it on the counted targets. The colour
 * comes from PulseColor with words 10 and 11 and a phase angle of g_level_frame_count_l12 modulo
 * the period in word 8. */
void pulsing_l12_light_group_update_pal(Moby *moby) {
    int *vars = moby->pvars;
    int i;
    int target_count;
    int first;
    int second;
    s16 *ids;
    u8 *member;

    switch (moby->state) {
    case 0:
        target_count = 0;
        first = vars[3] << 24; first |= vars[2] << 16; first |= vars[1] << 8; first |= vars[0];
        vars[10] = first;
        second = vars[7] << 24; second |= vars[6] << 16; second |= vars[5] << 8; second |= vars[4];
        vars[11] = second;
        vars[9] = 0;
        if (vars[12] != -1) {
            vars[9] = 1;
            do {
                if (++target_count >= 4) break;
                if (vars[12 + target_count] == -1) break;
                vars[9]++;
            } while (1);
        }
        if (vars[9]) {
            STUB_printf(g_str_pulsing_light_debug_a, moby->uid);
            moby_set_state(moby, 2, -1);
        } else {
            STUB_printf(g_str_pulsing_light_debug_b, moby->uid);
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby_count_group_not_in_state(moby->group, -1) >= 2) {
            ids = g_moby_group_lists_l12[moby->group];
            do {
                member = g_moby_pool_start_l12[0] + ((*(u16 *)ids & 0x7FFF) << 8);
                if (member[0x31]) {
                    *(int *)(member + 0x78) = pulse_colour(vars);
                }
            } while (*ids++ >= 0);
        }
    case 2:
        for (i = 0; i < vars[9]; i++) {
            u8 *target = g_moby_pool_start_l12[0] + (vars[12 + i] << 8);
            if (target[0x31]) {
                *(int *)(target + 0x78) = pulse_colour(vars);
            }
        }
        break;
    }
}
