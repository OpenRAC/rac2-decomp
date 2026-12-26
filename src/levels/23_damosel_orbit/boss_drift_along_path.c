#include "names.h"
/* func_L23_0041B188 is a unit of its own: it reads $gp data (-G8).  Each branch keeps its own
   block-local pointer to the slot ids, which lets gcse's copy at the join stay out of the call in
   the step < 0 branch.  The kind-2 mask is read through `second`, a pointer to the table's second
   mask: `masks + 8` stays a sum of its own until combine moves the +8 into the ld displacement,
   which leaves the table base as the first operand of the addu, as in func_L23_00418FD0. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselOrbitBossDriftVars {
    /* 0x00 */ u8 pad_00[0x392];
    /* 0x392 */ s16 unk_392;
    /* 0x394 */ s16 unk_394;
    /* 0x396 */ s16 unk_396;
    /* 0x398 */ u8 pad_398[0x8];
    /* 0x3A0 */ f32 unk_3A0[4];
    /* 0x3B0 */ u8 pad_3B0[0x1D8];
    /* 0x588 */ f32 height_offset;
    /* 0x58C */ u8 pad_58C[0x2C];
    /* 0x5B8 */ f32 unk_5B8;
    /* 0x5BC */ u8 pad_5BC[0x34];
    /* 0x5F0 */ s32 unk_5F0;
} DamoselOrbitBossDriftVars;

typedef int TI128 __attribute__((mode(TI)));

extern float g_boss_timer_value __attribute__((sda));
extern float g_boss_path_half_width __attribute__((sda));
extern float g_boss_path_target_distance __attribute__((sda));
extern float g_boss_path_max_deviation __attribute__((sda));
extern float g_boss_drift_active_flag __attribute__((sda));
extern TI128 g_boss_drift_vector;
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
    DamoselOrbitBossDriftVars *state = obj->pvars;
    char *slots;
    int *list;
    TI128 vec;
    float x, mid, dev;
    int side, flip, step, slot;

    mothership_project_point_onto_surface(state->unk_3A0, state->height_offset);
    mid = g_boss_timer_value;
    x = state->unk_5B8;
    if (mid + g_boss_path_half_width <= x || x <= mid - g_boss_path_half_width) {
        flip = 0;
        if (mid - g_boss_path_half_width < x) {
            side = 3;
            dev = math_fabs(x - mid);
            if (*(u32 *)((char *)state + 0x5F0) >= 2) {
                flip = 1;
                state->unk_392 = -state->unk_392;
            }
            state->unk_5F0 = 1;
        } else {
            side = 2;
            dev = math_fabs(x - mid);
            if (state->unk_5F0 != 0 && state->unk_5F0 != 2) {
                flip = 1;
                state->unk_392 = -state->unk_392;
            }
            state->unk_5F0 = 2;
        }
        if (flip != 0 || fast_vec_dist(obj->position, state->unk_3A0) < g_boss_path_target_distance) {
            step = state->unk_396 + state->unk_392;
            if (step < 0) {
                char *ids = (char *)state + 0x230;

                SelectMaskedEncounterTarget(obj, *(u64 *)(g_path_end_masks + (*(int *)(ids + (state->unk_394 << 2)) << 4)), side, 1);
            } else {
                char *ids = (char *)state + 0x230;

                slot = *(int *)(ids + (state->unk_394 << 2));
                list = g_path_lists[slot];
                if (step >= *list) {
                    char *masks = g_path_end_masks;
                    char *second = masks + 8;

                    SelectMaskedEncounterTarget(obj, *(u64 *)(second + (slot << 4)), side, 1);
                } else
                    state->unk_396 = step;
            }
            slots = (char *)state + 0x230;
            qcopy(state->unk_3A0, (char *)g_path_lists[*(int *)(slots + (state->unk_394 << 2))] + state->unk_396 * 16 + 0x10);
            mothership_project_point_onto_surface(state->unk_3A0, state->height_offset);
        }
        FastVecSub((char *)&vec, state->unk_3A0, obj->position);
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
