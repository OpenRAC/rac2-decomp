/* func_PAL_L23_0041D738, the PAL copy of func_L23_004186D0: the same C. */
#include "common.h"
#include "pvars/mothership.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* func_PAL_L23_0041D738 is a unit of its own: it stores the $gp datum D_L23_001B1410 (-G8 by the
   file name) and calls func_L23_0041BFF0, which L23_00416388-g8.c defines.
   Retail recomputes object+16 at each use: gcse's PRE gives those uses one reaching register,
   and the middle endpoint arm's own computation survives with an end-of-arm copy into it. */

typedef unsigned long long Mask;
extern int *g_path_lists[];
extern Mask g_path_end_masks[][2];
extern float g_boss_drift_active_flag __attribute__((sda));
extern void mothership_project_point_onto_surface(char *, float);
extern int mothership_check_clear_path(char *, char *, char *);
extern void mothership_pick_nearest_path_point(char *, int);
extern float fast_vec_dist(char *, char *);
extern float coll_project_point_on_segment(float *, const float *, const float *, const float *);
extern void SelectMaskedEncounterTarget(char *, Mask, int, int);
extern void FastVecSub(char *, char *, char *);
extern void vec_scale_to_length(char *, char *, float);
extern void mothership_disable_part_flags(char *);
extern int moby_copy_vector_to_child(char *, VecQuad *);
extern void mothership_restore_part_flags(char *);
typedef struct { int id[16]; } PathSlots;
typedef struct { char pad[0x230]; int slot[16]; } SlotState;

/* Advance the selected path segment and send its displacement to the object. */
void FollowWaypointPath_pal(Moby *object, float height) {
    struct { VecQuad target, raised, secondary, point; float before, after; } local;
    MothershipVars *state = object->pvars;
    char *point;
    int *list;
    int index, next;
    float distance;
    short mode;
    char *source = state->clear_target;
    qcopy(&local.target, source);
    qcopy(&local.raised, source);
    mothership_project_point_onto_surface((char *)&local.raised, 0.0f);
    qcopy(&local.secondary, state->clear_target);
    mothership_project_point_onto_surface((char *)&local.secondary, height);
    mothership_check_clear_path(object, object->position, state->clear_target);
    if (state->mode != 0)
        mothership_project_point_onto_surface(state->path_goal, state->height_offset);
    if (state->mode == 0) state->mode = 1;
    mode = state->mode;
    state->unk_406 = 0;
    if (mode) {
        switch (mode) {
        case 1:
            mothership_pick_nearest_path_point(object, 1);
            index = state->path_point;
            list = g_path_lists[((SlotState *)state)->slot[state->path_slot]];
            point = (char *)(index * 16 + (int)list + 16);
            qcopy(&local.point, point);
            state->mode = 2;
            distance = fast_vec_dist((char *)list + (index * 16 + 16), (char *)&local.raised);
            if (state->path_point == 0) {
                if (fast_vec_dist((char *)list + 0x20, (char *)&local.raised) < distance) {
                    (state->path_step) = 1;
                    coll_project_point_on_segment(state->path_goal, (float *)&local.point,
                        (float *)((char *)list + (state->path_point * 16 + 32)), object->position);
                } else {
                    *(VecQuad *)state->path_goal = local.point;
                    (state->path_step) = -1;
                }
            } else if (state->path_point == *list - 1) {
                if (fast_vec_dist((char *)list + (*list * 16 - 16), (char *)&local.raised) < distance) {
                    (state->path_step) = -1;
                    coll_project_point_on_segment(state->path_goal, (float *)&local.point,
                        (float *)((char *)list + (state->path_point * 16)), object->position);
                } else {
                    *(VecQuad *)state->path_goal = local.point;
                    (state->path_step) = 1;
                }
            } else {
                local.before = fast_vec_dist((char *)list + (state->path_point * 16), (char *)&local.raised);
                local.after = fast_vec_dist((char *)list + (state->path_point * 16 + 32), (char *)&local.raised);
                if (local.before < local.after) (state->path_step) = -1;
                else (state->path_step) = 1;
                coll_project_point_on_segment(state->path_goal, (float *)&local.point,
                    (float *)((char *)list + ((state->path_step) * 16 + 16)), object->position);
            }
            mothership_project_point_onto_surface(state->path_goal, height);
            break;
        case 2:
            if (fast_vec_dist(object->position, state->path_goal) < 2.0f) state->mode = 3;
            else qcopy(&local.target, state->path_goal);
            break;
        case 3:
            if (fast_vec_dist(object->position, state->path_goal) < 2.0f) {
                next = state->path_point + (state->path_step);
                if (next < 0) {
                    PathSlots *slots = (PathSlots *)(state->path_ids);
                    int slot = slots->id[state->path_slot];
                    SelectMaskedEncounterTarget(object, g_path_end_masks[slot][0], 1, 1);
                } else {
                    PathSlots *slots = (PathSlots *)(state->path_ids);
                    int slot = slots->id[state->path_slot];
                    if (next >= *g_path_lists[slot])
                        SelectMaskedEncounterTarget(object, g_path_end_masks[slot][1], 1, 1);
                    else state->path_point = next;
                }
                {
                    PathSlots *slots = (PathSlots *)(state->path_ids);
                    int slot = slots->id[state->path_slot];
                    char *target = (char *)(state->path_point * 16 + (int)g_path_lists[slot] + 16);
                    qcopy(state->path_goal, target);
                }
                mothership_project_point_onto_surface(state->path_goal, height);
            }
            qcopy(&local.target, state->path_goal);
            break;
        case 4:
            state->mode = 0;
            break;
        }
    }
    FastVecSub((char *)&local.point, (char *)&local.target, object->position);
    vec_scale_to_length((char *)&local.point, (char *)&local.point, state->speed_now * 0.020000001f);
    mothership_disable_part_flags(object);
    moby_copy_vector_to_child(object, &local.point);
    mothership_restore_part_flags(object);
    g_boss_drift_active_flag = 1.0f;
}
