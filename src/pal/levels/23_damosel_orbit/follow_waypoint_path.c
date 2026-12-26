/* func_PAL_L23_0041D738, the PAL copy of func_L23_004186D0: the same C. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FollowWaypointPathVars {
    /* 0x00 */ u8 pad_00[0x390];
    /* 0x390 */ s16 mode;
    /* 0x392 */ u8 pad_392[0x2];
    /* 0x394 */ s16 unk_394;
    /* 0x396 */ s16 unk_396;
    /* 0x398 */ u8 pad_398[0x8];
    /* 0x3A0 */ f32 unk_3A0[4];
    /* 0x3B0 */ u8 pad_3B0[0x50];
    /* 0x400 */ void *unk_400;
    /* 0x404 */ u8 pad_404[0x2];
    /* 0x406 */ s16 unk_406;
    /* 0x408 */ u8 pad_408[0x180];
    /* 0x588 */ f32 height_offset;
    /* 0x58C */ u8 pad_58C[0x3C];
    /* 0x5C8 */ f32 unk_5C8;
} FollowWaypointPathVars;

/* func_PAL_L23_0041D738 is a unit of its own: it stores the $gp datum D_L23_001B1410 (-G8 by the
   file name) and calls func_L23_0041BFF0, which L23_00416388-g8.c defines.
   Retail recomputes object+16 at each use: gcse's PRE gives those uses one reaching register,
   and the middle endpoint arm's own computation survives with an end-of-arm copy into it. */

typedef int Quad __attribute__((mode(TI)));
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
extern int moby_copy_vector_to_child(char *, Quad *);
extern void mothership_restore_part_flags(char *);
typedef struct { int id[16]; } PathSlots;
typedef struct { char pad[0x230]; int slot[16]; } SlotState;
#define DIR (*(short *)((u8 *)state + 0x392))

/* Advance the selected path segment and send its displacement to the object. */
void FollowWaypointPath_pal(Moby *object, float height) {
    struct { Quad target, raised, secondary, point; float before, after; } local;
    FollowWaypointPathVars *state = object->pvars;
    char *point;
    int *list;
    int index, next;
    float distance;
    short mode;
    char *source = state->unk_400;
    qcopy(&local.target, source);
    qcopy(&local.raised, source);
    mothership_project_point_onto_surface((char *)&local.raised, 0.0f);
    qcopy(&local.secondary, state->unk_400);
    mothership_project_point_onto_surface((char *)&local.secondary, height);
    mothership_check_clear_path(object, object->position, state->unk_400);
    if (state->mode != 0)
        mothership_project_point_onto_surface(state->unk_3A0, state->height_offset);
    if (state->mode == 0) state->mode = 1;
    mode = state->mode;
    state->unk_406 = 0;
    if (mode) {
        switch (mode) {
        case 1:
            mothership_pick_nearest_path_point(object, 1);
            index = state->unk_396;
            list = g_path_lists[((SlotState *)state)->slot[state->unk_394]];
            point = (char *)(index * 16 + (int)list + 16);
            qcopy(&local.point, point);
            state->mode = 2;
            distance = fast_vec_dist((char *)list + (index * 16 + 16), (char *)&local.raised);
            if (state->unk_396 == 0) {
                if (fast_vec_dist((char *)list + 32, (char *)&local.raised) < distance) {
                    DIR = 1;
                    coll_project_point_on_segment(state->unk_3A0, (float *)&local.point,
                        (float *)((char *)list + (state->unk_396 * 16 + 32)), object->position);
                } else {
                    *(Quad *)state->unk_3A0 = local.point;
                    DIR = -1;
                }
            } else if (state->unk_396 == *list - 1) {
                if (fast_vec_dist((char *)list + (*list * 16 - 16), (char *)&local.raised) < distance) {
                    DIR = -1;
                    coll_project_point_on_segment(state->unk_3A0, (float *)&local.point,
                        (float *)((char *)list + (state->unk_396 * 16)), object->position);
                } else {
                    *(Quad *)state->unk_3A0 = local.point;
                    DIR = 1;
                }
            } else {
                local.before = fast_vec_dist((char *)list + (state->unk_396 * 16), (char *)&local.raised);
                local.after = fast_vec_dist((char *)list + (state->unk_396 * 16 + 32), (char *)&local.raised);
                if (local.before < local.after) DIR = -1;
                else DIR = 1;
                coll_project_point_on_segment(state->unk_3A0, (float *)&local.point,
                    (float *)((char *)list + (DIR * 16 + 16)), object->position);
            }
            mothership_project_point_onto_surface(state->unk_3A0, height);
            break;
        case 2:
            if (fast_vec_dist(object->position, state->unk_3A0) < 2.0f) state->mode = 3;
            else qcopy(&local.target, state->unk_3A0);
            break;
        case 3:
            if (fast_vec_dist(object->position, state->unk_3A0) < 2.0f) {
                next = state->unk_396 + DIR;
                if (next < 0) {
                    PathSlots *slots = (PathSlots *)((char *)state + 0x230);
                    int slot = slots->id[state->unk_394];
                    SelectMaskedEncounterTarget(object, g_path_end_masks[slot][0], 1, 1);
                } else {
                    PathSlots *slots = (PathSlots *)((char *)state + 0x230);
                    int slot = slots->id[state->unk_394];
                    if (next >= *g_path_lists[slot])
                        SelectMaskedEncounterTarget(object, g_path_end_masks[slot][1], 1, 1);
                    else state->unk_396 = next;
                }
                {
                    PathSlots *slots = (PathSlots *)((char *)state + 0x230);
                    int slot = slots->id[state->unk_394];
                    char *target = (char *)(state->unk_396 * 16 + (int)g_path_lists[slot] + 16);
                    qcopy(state->unk_3A0, target);
                }
                mothership_project_point_onto_surface(state->unk_3A0, height);
            }
            qcopy(&local.target, state->unk_3A0);
            break;
        case 4:
            state->mode = 0;
            break;
        }
    }
    FastVecSub((char *)&local.point, (char *)&local.target, object->position);
    vec_scale_to_length((char *)&local.point, (char *)&local.point, state->unk_5C8 * 0.020000001f);
    mothership_disable_part_flags(object);
    moby_copy_vector_to_child(object, &local.point);
    mothership_restore_part_flags(object);
    g_boss_drift_active_flag = 1.0f;
}
