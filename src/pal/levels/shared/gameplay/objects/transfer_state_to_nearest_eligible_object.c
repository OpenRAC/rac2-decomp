#include "names.h"
/* func_PAL_L09_003FCF28, the PAL copy of func_L09_003F8598: the same C, where the frame count stored at 0x2E0 is scaled for 50 Hz. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TransferStateToNearestEligibleObjectVars {
    /* 0x00 */ u8 pad_00[0x2B0];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ s32 unk_2B4;
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ s32 target_index;
    /* 0x2C4 */ u8 pad_2C4[0xC];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ s32 unk_2D4;
    /* 0x2D8 */ u8 pad_2D8[0x148];
    /* 0x420 */ s32 unk_420;
    /* 0x424 */ s32 unk_424;
} TransferStateToNearestEligibleObjectVars;

typedef int TI128 __attribute__((mode(TI)));

extern int g_max_l09_group_id __attribute__((sda));

/* An absolute view of the canonical pool pointer; its extent stays unknown. */
extern unsigned char *D_L09_001B285C_base[] __asm__("D_L09_001B285C") __attribute__((sda));

extern unsigned short *g_track_entry_table[];

extern unsigned char *g_path_l09_table[];

extern int g_trooper_spawn_delay_max __attribute__((sda));

extern float vec_distance_xy(void *, void *);

extern int trooper_legs_find_largest_value(unsigned char *);

extern int trooper_legs_count_with_value(unsigned char *, int);

/* Hands this trooper's path settings to the nearest eligible trooper and starts it moving (PAL: 50 Hz timings). */
void transfer_state_to_nearest_eligible_object_pal(Moby *object) {
    TransferStateToNearestEligibleObjectVars *source_data = object->pvars;
    TI128 position;
    unsigned short *list;
    Moby *candidate;
    unsigned char *pool;
    unsigned char *candidate_data;
    Moby *best;
    unsigned char *best_data;
    int frame;
    int target_index;
    float best_distance;
    float distance;
    int group;

    target_index = source_data->target_index;
    if (target_index == -1)
        return;
    qcopy(&position, g_path_l09_table[target_index] + 0x10);
    list = g_track_entry_table[object->group];
    best = 0;
    best_distance = 100000.0f;
    for (;
         object->group != MOBY_NO_GROUP && object->group <= g_max_l09_group_id && list != 0 &&
         ((list != 0 && (short)list[-1] >= 0) || list == g_track_entry_table[object->group]);
         list++) {
        pool = D_L09_001B285C_base[0];
        candidate = pool + ((*list & 0x7FFF) << 8);
        if (candidate == 0)
            break;
        candidate_data = candidate->pvars;
        distance = vec_distance_xy(candidate->position, &position);
        if (candidate_data == 0)
            continue;
        if ((candidate_data[0x302] & 1) == 0)
            continue;
        if (source_data->unk_420 != -1) {
            group = trooper_legs_find_largest_value(object) + 1;
            if (group != *(int *)(candidate_data + 0x420))
                continue;
            if (trooper_legs_count_with_value(candidate, group) >= *(int *)(candidate_data + 0x42C))
                continue;
        }
        if (source_data->unk_424 != 0 && source_data->unk_424 != *(int *)(candidate_data + 0x424))
            continue;
        if (distance < best_distance) {
            best_distance = distance;
            best = candidate;
        }
    }
    if (best != 0) {
        best_data = best->pvars;
        frame = g_trooper_spawn_delay_max;
        *(int *)(best_data + 0x2B0) = source_data->unk_2B0;
        *(int *)(best_data + 0x2B4) = source_data->unk_2B4;
        *(int *)(best_data + 0x2B8) = source_data->unk_2B8;
        *(int *)(best_data + 0x2BC) = source_data->unk_2BC;
        *(int *)(best_data + 0x2C0) = source_data->target_index;
        *(int *)(best_data + 0x2D0) = source_data->unk_2D0;
        *(int *)(best_data + 0x2D4) = source_data->unk_2D4;
        *(unsigned short *)(best_data + 0x2E0) = ((s32)(frame) * 5 + 2) / 6;
        *(int *)(best_data + 0x2DC) = source_data->target_index;
        best_data[0x2EA] = 1;
        best_data[0x302] = (best_data[0x302] | 2) & 0xFE;
        best_data[0x303] = ((unsigned char *)source_data)[0x303];
        best->flags = best->flags & ~MOBY_NO_UPDATE;
        best_data[0x31D] = 1;
        best_data[0x31C] = 1;
    }
}
