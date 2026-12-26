#include "names.h"
/* func_L23_0041B188 is a unit of its own: it reads $gp data (-G8).  Each branch keeps its own
   block-local pointer to the slot ids, which lets gcse's copy at the join stay out of the call in
   the step < 0 branch.  The kind-2 mask is read through `second`, a pointer to the table's second
   mask: `masks + 8` stays a sum of its own until combine moves the +8 into the ld displacement,
   which leaves the table base as the first operand of the addu, as in func_L23_00418FD0. */
#include "common.h"
#include "pvars/mothership.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float g_boss_timer_value __attribute__((sda));
extern float g_boss_path_half_width __attribute__((sda));
extern float g_boss_path_target_distance __attribute__((sda));
extern float g_boss_path_max_deviation __attribute__((sda));
extern float g_boss_drift_active_flag __attribute__((sda));
extern VecQuad g_boss_drift_vector;
extern char g_path_end_masks[];
extern int *g_path_lists[];

extern void mothership_project_point_onto_surface(char *, float);
extern float math_fabs(float);
extern float fast_vec_dist(char *, char *);
extern void SelectMaskedEncounterTarget(char *, u64, int, int);
extern void FastVecSub(char *, char *, char *);
extern void vec_scale_to_length(char *, char *, float);
extern void FastVecAdd(char *, char *, char *);

/* Moves the boss along its path toward the next point, reverses or picks a new path at the ends, and eases it back toward the middle. */
void boss_drift_along_path(Moby *obj) {
    MothershipVars *state = obj->pvars;
    char *slots;
    int *list;
    VecQuad vec;
    float x, mid, dev;
    int side, flip, step, slot;

    mothership_project_point_onto_surface(state->path_goal, state->height_offset);
    mid = g_boss_timer_value;
    x = state->target_distance;
    if (mid + g_boss_path_half_width <= x || x <= mid - g_boss_path_half_width) {
        flip = 0;
        if (mid - g_boss_path_half_width < x) {
            side = 3;
            dev = math_fabs(x - mid);
            if ((u32)state->attack_kind >= 2) {
                flip = 1;
                state->path_step = -state->path_step;
            }
            state->attack_kind = 1;
        } else {
            side = 2;
            dev = math_fabs(x - mid);
            if (state->attack_kind != 0 && state->attack_kind != 2) {
                flip = 1;
                state->path_step = -state->path_step;
            }
            state->attack_kind = 2;
        }
        if (flip != 0 || fast_vec_dist(obj->position, state->path_goal) < g_boss_path_target_distance) {
            step = state->path_point + state->path_step;
            if (step < 0) {
                char *ids = state->path_ids;

                SelectMaskedEncounterTarget(obj, *(u64 *)(g_path_end_masks + (*(int *)(ids + (state->path_slot << 2)) << 4)), side, 1);
            } else {
                char *ids = state->path_ids;

                slot = *(int *)(ids + (state->path_slot << 2));
                list = g_path_lists[slot];
                if (step >= *list) {
                    char *masks = g_path_end_masks;
                    char *second = masks + 8;

                    SelectMaskedEncounterTarget(obj, *(u64 *)(second + (slot << 4)), side, 1);
                } else
                    state->path_point = step;
            }
            slots = state->path_ids;
            qcopy(state->path_goal, (char *)g_path_lists[*(int *)(slots + (state->path_slot << 2))] + state->path_point * 16 + 0x10);
            mothership_project_point_onto_surface(state->path_goal, state->height_offset);
        }
        FastVecSub((char *)&vec, state->path_goal, obj->position);
        dev = dev * 0.0625f;
        if (g_boss_path_max_deviation < dev)
            dev = g_boss_path_max_deviation;
        else if (dev < g_boss_path_max_deviation * 0.05f)
            dev = g_boss_path_max_deviation * 0.05f;
        vec_scale_to_length((char *)&vec, (char *)&vec, dev);
        qcopy(&g_boss_drift_vector, &vec);
        FastVecAdd(obj->position, obj->position, (char *)&vec);
        mothership_project_point_onto_surface(obj->position, state->height_offset);
    }
    g_boss_drift_active_flag = 1.0f;
}
