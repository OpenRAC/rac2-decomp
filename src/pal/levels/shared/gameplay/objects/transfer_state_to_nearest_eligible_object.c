#include "common.h"
#include "structs/path.h"
#include "pal_frames.h"
#include "vector_math.h"
/* transfer_state_to_nearest_eligible_object_pal, the PAL copy of TransferStateToNearestEligibleObject: the same C, where the frame count stored at 0x2E0 is scaled for 50 Hz. */
#include "pvars/trooper.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int g_moby_group_count_l09 __attribute__((sda));

/* An absolute view of the canonical pool pointer; its extent stays unknown. */
extern unsigned char *g_moby_pool_start_l09[] __attribute__((sda));

extern unsigned short *g_moby_group_lists_l09[];

extern LevelPath *g_paths_l09[];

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
    qcopy(&position, (unsigned char *)g_paths_l09[target_index]->points);
    list = g_moby_group_lists_l09[object->group];
    best = 0;
    best_distance = 100000.0f;
    for (;
         object->group != MOBY_NO_GROUP && object->group <= g_moby_group_count_l09 && list != 0 &&
         ((list != 0 && (short)list[-1] >= 0) || list == g_moby_group_lists_l09[object->group]);
         list++) {
        pool = g_moby_pool_start_l09[0];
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
