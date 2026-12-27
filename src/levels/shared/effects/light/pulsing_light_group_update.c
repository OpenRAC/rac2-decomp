#include "common.h"
#include "units.h"
#include "pvars/pulsing_light_group.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/hero.h"

/* pulsing_light_group_update is a unit of its own: -g (config/cflags.txt) gives the line label that
   puts retail's two-nop floor in front of each div.s (docs/build/compiler-notes.md, "Division/root
   scheduling and padding"), and -G8 reads the frame counter through $gp. */

extern u8 *g_moby_pool_start_l12[3] __attribute__((sda)); /* entity base, read bare (lui/lw) */
extern s16 *g_moby_group_lists_l12[];
extern int g_level_frame_count_l12 __attribute__((sda));
extern char g_str_pulsing_light_debug_a[], g_str_pulsing_light_debug_b[];
extern void STUB_printf(void *, int);

/* State 0 packs two colours from the byte values in words 0-3 and 4-7 into words 10 and 11
 * and counts the target ids in words 12-15 (up to four, ended by -1) into word 9; state 1,
 * once moby_count_group_not_in_state reports two or more for its group (+0x21), sets the colour (+0x78) of each
 * group member whose +0x31 flag is set; states 1 and 2 set it on the counted targets. The colour
 * comes from PulseColor with words 10 and 11 and a phase angle of g_level_frame_count_l12 modulo
 * the period in word 8. */
/* Makes a group of lights pulse between two colours once the group is switched on. */
void pulsing_light_group_update(Moby *obj) {
    PulsingLightGroupVars *vars = obj->pvars;
    int i;
    int n;
    int first;
    int second;
    s16 *ids;
    u8 *member;
    int period;
    float phase;

    switch (obj->state) {
    case 0:
        n = 0;
        first = vars->alpha_a << 24; first |= vars->blue_a << 16; first |= vars->green_a << 8; first |= vars->red_a;
        vars->color_a = first;
        second = vars->alpha_b << 24; second |= vars->blue_b << 16; second |= vars->green_b << 8; second |= vars->red_b;
        vars->color_b = second;
        vars->has_started = 0;
        if (vars->group != -1) {
            vars->has_started = 1;
            do {
                if (++n >= 4) break;
                if (((int *)vars)[12 + n] == -1) break;
                vars->has_started++;
            } while (1);
        }
        if (vars->has_started) {
            STUB_printf(g_str_pulsing_light_debug_a, obj->uid);
            moby_set_state(obj, 2, -1);
        } else {
            STUB_printf(g_str_pulsing_light_debug_b, obj->uid);
            moby_set_state(obj, 1, -1);
        }
        break;
    case 1:
        if (moby_count_group_not_in_state(obj->group, -1) >= 2) {
            ids = g_moby_group_lists_l12[obj->group];
            do {
                member = g_moby_pool_start_l12[0] + ((*(u16 *)ids & 0x7FFF) << 8);
                if (member[0x31]) {
                    period = vars->period;
                    phase = IntToFloat(g_level_frame_count_l12 % period) * (2 * PI) / IntToFloat(period) - PI;
                    *(int *)(member + 0x78) = PulseColor(vars->color_a, vars->color_b, phase);
                }
            } while (*ids++ >= 0);
        }
    case 2:
        for (i = 0; i < vars->has_started; i++) {
            Moby *target = g_moby_pool_start_l12[0] + (((int *)vars)[12 + i] << 8);
            if (target->in_view) {
                period = vars->period;
                phase = IntToFloat(g_level_frame_count_l12 % period) * (2 * PI) / IntToFloat(period) - PI;
                target->glow_color = PulseColor(vars->color_a, vars->color_b, phase);
            }
        }
        break;
    }
}
