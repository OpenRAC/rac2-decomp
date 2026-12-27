#include "common.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "pvars/keyed_group.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/math.h"

/* keyed_group_update_pal, the PAL copy of keyed_group_update: the same C, where the reloaded key
   counter is the key word, read whole and scaled to 50 Hz. The walks also pair up differently:
   retail keeps the first in $a2 and the other two in $a1, so the first has its own pointer and
   the other two share one. */

extern unsigned short *g_moby_group_lists_l14[];
extern Moby *g_moby_pool_start_l14 __attribute__((sda));
extern int g_moby_group_count_l14 __attribute__((sda));
extern void moby_update_keyframe_span_blend_pal(char *self);
extern void moby_store_pos_lookup_links(char *self);
extern void ring_state_advance_pal(char *self);
extern void moby_clear_linked_flag(char *self);
extern void moby_send_colors_to_linked(char *self);
extern void moby_set_child_fade_colors_pal(char *self);

/* The key state of an object that steers a group (+0x14 the current key, +0x16 the key index,
   +0x34 the key word). The last walk stores through this struct, as in the template: loop.c can
   then hoist the two level globals and the constants out of that loop. */
typedef struct {
    unsigned char pad[0x14];
    unsigned short cur;
    unsigned short index;
} L14Key;

/* Updates a moby that steers a group (PAL): copies its key colours to the group's class-0xB19 members, runs the state handlers, counts down the key timer and passes the current key on to the members. */
void keyed_group_update_pal(Moby *moby)
{
    KeyedGroupVars *vars = moby->pvars;
    unsigned short *walk;
    unsigned short *key_walk;
    Moby *member;

    switch (moby->state) {
    case 0:
        for (walk = g_moby_group_lists_l14[moby->group];
             moby->group != MOBY_NO_GROUP && moby->group <= g_moby_group_count_l14 && walk != 0 &&
             ((walk != 0 && (short)walk[-1] >= 0) || walk == g_moby_group_lists_l14[moby->group]);
             walk++) {
            member = &g_moby_pool_start_l14[*walk & 0x7FFF];
            if (member == 0)
                break;
            if (member->oclass == MOBY_CLASS_KEYED_GROUP) {
                KeyedGroupVars *member_vars = member->pvars;

                member_vars->red_a = vars->red_a;
                member_vars->green_bits_42 = vars->green_bits_42;
                member_vars->blue_a = vars->blue_a;
                member_vars->red_b = vars->red_b;
                member_vars->green_bits_48 = vars->green_bits_48;
                member_vars->blue_b = vars->blue_b;
            }
        }
        moby_store_pos_lookup_links((char *)moby);
        break;
    case 2:
        if (flag_set_first_pending(moby) != 0) {
            moby_set_child_fade_colors_pal(moby);
            moby_clear_linked_flag((char *)moby);
        }
        break;
    case 1:
        if (flag_set_first_pending(moby) != 0)
            moby_send_colors_to_linked(moby);
        moby_update_keyframe_span_blend_pal((char *)moby);
        break;
    }
    if (vars->wrap_count != 0) {
        if (FastDecTimer(&vars->timer) != 0) {
            vars->timer = PAL_FRAMES(vars->wrap_count);
            for (key_walk = g_moby_group_lists_l14[moby->group];
                 moby->group != MOBY_NO_GROUP && moby->group <= g_moby_group_count_l14 && key_walk != 0 &&
                 ((key_walk != 0 && (short)key_walk[-1] >= 0) || key_walk == g_moby_group_lists_l14[moby->group]);
                 key_walk++) {
                member = &g_moby_pool_start_l14[*key_walk & 0x7FFF];
                if (member == 0)
                    break;
                if (member->oclass == MOBY_CLASS_KEYED_GROUP)
                    *(unsigned short *)(member->pvars + 0x16) = 0;
            }
        }
        for (key_walk = g_moby_group_lists_l14[moby->group];
             moby->group != MOBY_NO_GROUP && moby->group <= g_moby_group_count_l14 && key_walk != 0 &&
             ((key_walk != 0 && (short)key_walk[-1] >= 0) || key_walk == g_moby_group_lists_l14[moby->group]);
             key_walk++) {
            member = &g_moby_pool_start_l14[*key_walk & 0x7FFF];
            if (member == 0)
                break;
            if (member->oclass == MOBY_CLASS_KEYED_GROUP)
                ((L14Key *)((unsigned char *)member->pvars))->cur = vars->timer;
        }
    }
    ring_state_advance_pal((char *)moby);
}
