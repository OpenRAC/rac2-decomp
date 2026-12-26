#include "common.h"
#include "structs/moby.h"
extern void moby_probe_ground(char *, char *);
extern float fast_vec_dist(void *, void *);
extern float math_facing_angle_from_vector(char *, float *, const void *);
extern float vec_get_vertical_offset(char *, char *, char *);
extern void vec_add_transformed_point(float, float, float, char *, char *);
extern char g_creature_ground_ref_pos[] MACRO_ADDR;

/* Probes the ground under a creature and updates its grounded and airborne frame counters. Sets
   bits in the flags at state+0x94 when a height limit (1, 2) or the facing angle test (4) fails,
   any of which puts the creature back at old_position, and bit 0x80 when the target is within
   reach. */
void creature_resolve_ground_coll(Moby *moby, char *state, char *target_position,
                       char *old_position, char *snap_to_ground)
{
    int rejected = 0;
    char *position;
    float height;
    moby_probe_ground(moby, state);
    height = fast_vec_dist(moby->position, g_creature_ground_ref_pos);
    if (height < *(float *)(state + 0x90) - *(float *)(state + 8)) {
        *(int *)(state + 0x94) |= 2;
        rejected = 1;
    }
    if (((*(int *)(state + 0x38) ^ 1) & 1) && *(short *)(state + 0xc2) < 5) {
        if (*(float *)(state + 0x90) + *(float *)(state + 0xc) < height) {
            *(int *)(state + 0x94) |= 1;
            rejected = 1;
        }
    }
    if (*(short *)(state + 0xc0) != 0) {
        if (*(float *)(state + 0x10) < math_facing_angle_from_vector(moby, (float *)(state + 0x50), 0)) {
            *(int *)(state + 0x94) |= 4;
            rejected = 1;
        }
    }
    position = moby->position;
    if (rejected) {
        qcopy(position, old_position);
        moby_probe_ground(moby, state);
        height = fast_vec_dist(position, g_creature_ground_ref_pos);
    }
    if (height <= *(float *)(state + 0x90) + 0.005f) {
        vec_get_vertical_offset(moby, state + 0xa0, 0);
        if (snap_to_ground != 0)
            vec_add_transformed_point(0.0f, 0.0f, *(float *)(state + 0x90) - height, moby, position);
        *(short *)(state + 0xc2) = 0;
        *(short *)(state + 0xc0) += 1;
    } else if (*(float *)(state + 0x90) + *(float *)(state + 0xc) <= height) {
        *(short *)(state + 0xc0) = 0;
        *(short *)(state + 0xc2) += 1;
    }
    {
        float distance = fast_vec_dist(position, target_position);
        *(float *)(state + 0xcc) = distance;
        if (distance <= *(float *)(state + 0x34))
            *(int *)(state + 0x94) |= 0x80;
    }
}
