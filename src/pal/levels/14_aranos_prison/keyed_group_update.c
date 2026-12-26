#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct KeyedGroupPalVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ u16 timer;
    /* 0x16 */ u8 pad_16[0x1E];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 pad_38[0x8];
    /* 0x40 */ u16 unk_40;
    /* 0x42 */ u16 unk_42;
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u16 unk_46;
    /* 0x48 */ u16 unk_48;
    /* 0x4A */ u16 unk_4A;
} KeyedGroupPalVars;

/* func_PAL_L14_003E8FB8, the PAL copy of func_L14_003E4BA0: the same C, where the reloaded key
   counter is the key word, read whole and scaled to 50 Hz. The walks also pair up differently:
   retail keeps the first in $a2 and the other two in $a1, so the first has its own pointer and
   the other two share one. */

extern unsigned short *g_group_entity_lists[];
extern unsigned char *g_moby_l14_pool __attribute__((sda));
extern int g_group_link_limit __attribute__((sda));
extern int flag_set_first_pending(char *self);
extern int FastDecTimer(char *p);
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
    KeyedGroupPalVars *vars = moby->pvars;
    unsigned short *walk;
    unsigned short *key_walk;
    Moby *member;

    switch (moby->state) {
    case 0:
        for (walk = g_group_entity_lists[moby->group];
             moby->group != MOBY_NO_GROUP && moby->group <= g_group_link_limit && walk != 0 &&
             ((walk != 0 && (short)walk[-1] >= 0) || walk == g_group_entity_lists[moby->group]);
             walk++) {
            member = g_moby_l14_pool + ((*walk & 0x7FFF) << 8);
            if (member == 0)
                break;
            if (member->oclass == 0xB19) {
                unsigned char *member_vars = member->pvars;

                *(unsigned short *)(member_vars + 0x40) = vars->unk_40;
                *(unsigned short *)(member_vars + 0x42) = vars->unk_42;
                *(unsigned short *)(member_vars + 0x44) = vars->unk_44;
                *(unsigned short *)(member_vars + 0x46) = vars->unk_46;
                *(unsigned short *)(member_vars + 0x48) = vars->unk_48;
                *(unsigned short *)(member_vars + 0x4A) = vars->unk_4A;
            }
        }
        moby_store_pos_lookup_links((char *)moby);
        break;
    case 2:
        if (flag_set_first_pending((char *)moby) != 0) {
            moby_set_child_fade_colors_pal((char *)moby);
            moby_clear_linked_flag((char *)moby);
        }
        break;
    case 1:
        if (flag_set_first_pending((char *)moby) != 0)
            moby_send_colors_to_linked((char *)moby);
        moby_update_keyframe_span_blend_pal((char *)moby);
        break;
    }
    if (vars->unk_34 != 0) {
        if (FastDecTimer(&vars->timer) != 0) {
            vars->timer = (vars->unk_34 * 5 + 2) / 6;
            for (key_walk = g_group_entity_lists[moby->group];
                 moby->group != MOBY_NO_GROUP && moby->group <= g_group_link_limit && key_walk != 0 &&
                 ((key_walk != 0 && (short)key_walk[-1] >= 0) || key_walk == g_group_entity_lists[moby->group]);
                 key_walk++) {
                member = g_moby_l14_pool + ((*key_walk & 0x7FFF) << 8);
                if (member == 0)
                    break;
                if (member->oclass == 0xB19)
                    *(unsigned short *)(member->pvars + 0x16) = 0;
            }
        }
        for (key_walk = g_group_entity_lists[moby->group];
             moby->group != MOBY_NO_GROUP && moby->group <= g_group_link_limit && key_walk != 0 &&
             ((key_walk != 0 && (short)key_walk[-1] >= 0) || key_walk == g_group_entity_lists[moby->group]);
             key_walk++) {
            member = g_moby_l14_pool + ((*key_walk & 0x7FFF) << 8);
            if (member == 0)
                break;
            if (member->oclass == 0xB19)
                ((L14Key *)((unsigned char *)member->pvars))->cur = vars->timer;
        }
    }
    ring_state_advance_pal((char *)moby);
}
