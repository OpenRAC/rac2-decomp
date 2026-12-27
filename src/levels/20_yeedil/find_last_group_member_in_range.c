#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "vector_math.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FindLastGroupMemberInRangeVars {
    /* 0x00 */ u8 pad_00[0x21C];
    /* 0x21C */ s32 unk_21C;
    /* 0x220 */ u8 pad_220[0x1C];
    /* 0x23C */ s32 unk_23C;
    /* 0x240 */ s32 unk_240;
} FindLastGroupMemberInRangeVars;

extern char *g_moby_group_lists_l20[];
extern int g_moby_group_count_l20;
extern Moby *g_moby_pool_start_l20;

/* Walks the id lists that arg0's state names for arg1's class (0xD0F: two lists,
   0x119E/0x12EF: one) and returns the last moby, not flagged at +0x34 bit 0, for which
   vec_distance_xy(moby + 0x10, arg0 + 0x10) < 1025.0f; 0 if none.  Built with -G8 and
   split addresses: the list limit and the moby bank are single absolute loads, the
   list table is reached through a %hi/%lo pair. */
/* Looks through the groups linked to the given object and returns the last enabled member that is close to this enemy, or 0 if none is. */
char *FindLastGroupMemberInRange(Moby *moby, Moby *owner) {
    FindLastGroupMemberInRangeVars *state = moby->pvars;
    /* Retail's frame has 0x20 bytes of locals for this list; only two slots are used. */
    int group_ids[8];
    int list_count = 0;
    Moby *best;
    float range;
    int i;

    switch (owner->oclass) {
    case MOBY_CLASS_MEGACORP_TROOPER_LEGS:
        list_count = 2;
        group_ids[0] = state->unk_21C;
        group_ids[1] = state->unk_240;
        break;
    case MOBY_CLASS_YEEDIL_SMALL_ENEMY:
    case MOBY_CLASS_TARGETED_PROJECTILE_BURSTS:
        list_count = 1;
        group_ids[0] = state->unk_23C;
        break;
    }
    range = 1025.0f;
    best = 0;
    for (i = 0; i < list_count; i++) {
        u16 *record;

        for (record = (u16 *)g_moby_group_lists_l20[group_ids[i]];
             (group_ids[i] & 0xFF) != 0xFF && g_moby_group_count_l20 >= group_ids[i] && record != 0 &&
             (*(s16 *)(record - 1) >= 0 || record == (u16 *)g_moby_group_lists_l20[group_ids[i]]);
             record++) {
            Moby *member = &g_moby_pool_start_l20[*record & 0x7FFF];

            if (member == 0) {
                break;
            }
            if (!(member->flags & MOBY_HIDDEN)) {
                if (vec_distance_xy(member->position, moby->position) < range) {
                    best = member;
                }
            }
        }
    }
    return (char *)best;
}
