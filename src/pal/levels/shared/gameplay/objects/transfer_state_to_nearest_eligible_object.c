#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"
/* transfer_state_to_nearest_eligible_object_pal, the PAL copy of TransferStateToNearestEligibleObject: the same C, where the frame count stored at 0x2E0 is scaled for 50 Hz. */
#include "pvars/trooper.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int g_max_l09_group_id __attribute__((sda));

/* An absolute view of the canonical pool pointer; its extent stays unknown. */
extern unsigned char *D_L09_001B285C_base[] __asm__("D_L09_001B285C") __attribute__((sda));

extern unsigned short *g_track_entry_table[];

extern unsigned char *g_path_l09_table[];

extern int g_trooper_spawn_delay_max __attribute__((sda));


extern int trooper_legs_find_largest_value(unsigned char *);

extern int trooper_legs_count_with_value(unsigned char *, int);

/* Hands this trooper's path settings to the nearest eligible trooper and starts it moving (PAL: 50 Hz timings). */
void transfer_state_to_nearest_eligible_object_pal(Moby *object) {
    TrooperVars *source_data = object->pvars;
    VecQuad position;
    unsigned short *list;
    Moby *candidate;
    unsigned char *pool;
    TrooperVars *candidate_data;
    Moby *best;
    TrooperVars *best_data;
    int frame;
    int target_index;
    float best_distance;
    float distance;
    int group;

    target_index = source_data->woken_path;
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
        if ((candidate_data->wake_flags & 1) == 0)
            continue;
        if (source_data->squad != -1) {
            group = trooper_legs_find_largest_value(object) + 1;
            if (group != candidate_data->squad)
                continue;
            if (trooper_legs_count_with_value(candidate, group) >= candidate_data->min_squad)
                continue;
        }
        if (source_data->squad_id != 0 && source_data->squad_id != candidate_data->squad_id)
            continue;
        if (distance < best_distance) {
            best_distance = distance;
            best = candidate;
        }
    }
    if (best != 0) {
        best_data = best->pvars;
        frame = g_trooper_spawn_delay_max;
        best_data->entry_path = source_data->entry_path;
        best_data->start_path = source_data->start_path;
        best_data->fight_path = source_data->fight_path;
        best_data->after_entry_path = source_data->after_entry_path;
        best_data->woken_path = source_data->woken_path;
        best_data->sleep_area = source_data->sleep_area;
        best_data->awake_area = source_data->awake_area;
        best_data->alert_timer = PAL_FRAMES(frame);
        best_data->path = source_data->woken_path;
        best_data->was_woken = 1;
        best_data->wake_flags = (best_data->wake_flags | 2) & 0xFE;
        best_data->keeps_moving = source_data->keeps_moving;
        best->flags = best->flags & ~MOBY_NO_UPDATE;
        best_data->hidden = 1;
        best_data->command = 1;
    }
}
