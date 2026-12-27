#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "vector_math.h"

extern void moby_probe_ground(char *, char *);
extern float math_facing_angle_from_vector(char *, float *, const void *);
extern float vec_get_vertical_offset(char *, char *, char *);
extern void vec_add_transformed_point(char *, char *, float, float, float);
extern char g_spherical_world_center_l13[] MACRO_ADDR;

/* Probes the ground under a creature and updates its grounded and airborne frame counters. Sets
   bits in the flags at state+0x94 when a height limit (1, 2) or the facing angle test (4) fails,
   any of which puts the creature back at old_position, and bit 0x80 when the target is within
   reach. */
void creature_resolve_ground_coll(Moby *moby, MoveController *state, char *target_position,
                       char *old_position, char *snap_to_ground)
{
    int rejected = 0;
    char *position;
    float height;
    moby_probe_ground(moby, state);
    height = fast_vec_dist(moby->position, g_spherical_world_center_l13);
    if (height < state->ground_height - state->max_step_up) {
        state->result |= 2;
        rejected = 1;
    }
    if (((state->flags ^ 1) & 1) && state->air_frames < 5) {
        if (state->ground_height + state->max_step_down < height) {
            state->result |= 1;
            rejected = 1;
        }
    }
    if (state->ground_frames != 0) {
        if (state->max_slope < math_facing_angle_from_vector(moby, (float *)state->ground_normal, 0)) {
            state->result |= 4;
            rejected = 1;
        }
    }
    position = moby->position;
    if (rejected) {
        qcopy(position, old_position);
        moby_probe_ground(moby, state);
        height = fast_vec_dist(position, g_spherical_world_center_l13);
    }
    if (height <= state->ground_height + 0.005f) {
        vec_get_vertical_offset(moby, state->velocity, 0);
        if (snap_to_ground != 0)
            vec_add_transformed_point(moby, position, 0.0f, 0.0f, state->ground_height - height);
        state->air_frames = 0;
        state->ground_frames += 1;
    } else if (state->ground_height + state->max_step_down <= height) {
        state->ground_frames = 0;
        state->air_frames += 1;
    }
    {
        float distance = fast_vec_dist(position, target_position);
        state->target_distance = distance;
        if (distance <= state->arrive_distance)
            state->result |= 0x80;
    }
}
