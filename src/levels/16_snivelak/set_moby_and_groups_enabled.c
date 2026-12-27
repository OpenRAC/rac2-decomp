#include "common.h"
#include "enums/progress_flag.h"
/*
 * A unit of its own because the moby pool and count are single-instruction macro loads of plain
 * scalars here (MACRO_ADDR), while path_follow_points.c declares the pool as an array. A fixed scalar
 * read does not alias the struct-member stores to part->flags, so loop.c hoists those reads out
 * of the later walks. The $gp form in retail is only the assembler's delay-slot macro load.
 */
#include "structs/moby.h"
#include "pvars/snivelak.h"

typedef struct GroupPartModel {
    u8 pad00[0x10];
    void *bound;
} GroupPartModel;

typedef struct GroupPart {
    u8 pad00[0x24];
    GroupPartModel *model;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0x12];
    float alpha;
    u8 pad4C[0x4C];
    void *bound;
} GroupPart;

extern u16 *g_moby_group_lists_l16[];
extern Moby *g_moby_pool_start_l16 MACRO_ADDR;
extern s32 g_moby_group_count_l16 MACRO_ADDR;
extern u8 g_game_flag_table[];

#define GROUP_HAS_ENTRY(entry, off)                                       \
    ((*(s32 *)(state + off) & 255) != 255 && *(s32 *)(state + off) <= D_L16_001B2B38 &&         \
     (entry) != 0 &&                                                      \
     (((entry) != 0 && (s16)(entry)[-1] >= 0) ||                          \
      (entry) == D_L16_001FB660[*(s32 *)(state + off)]))
#define GROUP_MOBY(index) ((GroupPart *)&D_L16_001B2B1C[(index) & 0x7fff])
#define CHILD(off) ((GroupPart *)*(u8 **)(state + (off)))

/* Turns this moby, its three linked parts and its three moby groups on or off. */
void SetMobyAndGroupsEnabled(Moby *self, s32 enable)
{
    GroupPart *moby = (GroupPart *)self;
    u8 *state = self->pvars;
    GroupPart *part;

    if (enable) {
        {
            u16 *entry = g_moby_group_lists_l16[((SnivelakVars *)state)->unk_184];

            while (GROUP_HAS_ENTRY(entry, 0x184)) {
                part = GROUP_MOBY(*entry++);
                if (!part) break;
                part->flags = (part->flags & 0xffbe) | 0x1000;
                {
                    void *bound = part->model->bound;

                    part->flags &= 0xfffd;
                    part->bound = bound;
                }
            }
        }
        {
            u16 *entry = g_moby_group_lists_l16[((SnivelakVars *)state)->unk_17C];

            while (GROUP_HAS_ENTRY(entry, 0x17c)) {
                part = GROUP_MOBY(*entry);
                if (!part) break;
                part->flags = (part->flags & 0xffbe) | 0x1000;
                part->bound = part->model->bound;
                entry++;
            }
        }
        {
            u16 *entry = g_moby_group_lists_l16[((SnivelakVars *)state)->unk_180];

            while (GROUP_HAS_ENTRY(entry, 0x180)) {
                part = GROUP_MOBY(*entry);
                if (!part) break;
                part->flags = (part->flags & 0xffbe) | 0x1000;
                part->bound = part->model->bound;
                entry++;
            }
        }
        moby->flags = (moby->flags & 0xffbe) | 0x1000;
        moby->bound = moby->model->bound;
        if (CHILD(0x1f0)) {
            CHILD(0x1f0)->flags &= 0xffbe;
            CHILD(0x1f0)->flags |= 0x1000;
            CHILD(0x1f0)->bound = CHILD(0x1f0)->model->bound;
        }
        if (CHILD(0x238)) {
            CHILD(0x238)->flags &= 0xffbe;
            CHILD(0x238)->flags |= 0x1000;
            CHILD(0x238)->bound = CHILD(0x238)->model->bound;
        }
        if (CHILD(0x23c)) {
            CHILD(0x23c)->flags &= 0xffbe;
            CHILD(0x23c)->flags |= 0x1000;
            CHILD(0x23c)->bound = CHILD(0x23c)->model->bound;
        }
    } else {
        {
            u16 *entry = g_moby_group_lists_l16[((SnivelakVars *)state)->unk_184];

            while (GROUP_HAS_ENTRY(entry, 0x184)) {
                part = GROUP_MOBY(*entry++);
                if (!part) break;
                part->bound = 0;
                part->flags = (part->flags & 0xefff) | 0x43;
            }
        }
        {
            u16 *entry = g_moby_group_lists_l16[((SnivelakVars *)state)->unk_17C];

            while (GROUP_HAS_ENTRY(entry, 0x17c)) {
                part = GROUP_MOBY(*entry);
                if (!part) break;
                part->bound = 0;
                part->flags = (part->flags | 0x41) & 0xefff;
                entry++;
            }
        }
        {
            u16 *entry = g_moby_group_lists_l16[((SnivelakVars *)state)->unk_180];

            while (GROUP_HAS_ENTRY(entry, 0x180)) {
                part = GROUP_MOBY(*entry);
                if (!part) break;
                part->bound = 0;
                part->flags = (part->flags | 0x41) & 0xefff;
                entry++;
            }
        }
        if (!g_game_flag_table[PROGRESS_SNIVELAK_SCENE_SEEN]) {
            moby->bound = 0;
            moby->flags = (moby->flags | 0x41) & 0xefff;
            if (CHILD(0x1f0)) {
                CHILD(0x1f0)->flags |= 0x41;
                CHILD(0x1f0)->flags &= 0xefff;
                CHILD(0x1f0)->bound = 0;
            }
            if (CHILD(0x238)) {
                CHILD(0x238)->flags |= 0x41;
                CHILD(0x238)->flags &= 0xefff;
                CHILD(0x238)->bound = 0;
            }
            if (CHILD(0x23c)) {
                CHILD(0x23c)->flags |= 0x41;
                CHILD(0x23c)->flags &= 0xefff;
                CHILD(0x23c)->bound = 0;
            }
            moby->alpha = 0.0f;
            if (CHILD(0x1f0)) CHILD(0x1f0)->alpha = 0.0f;
        }
    }
}
