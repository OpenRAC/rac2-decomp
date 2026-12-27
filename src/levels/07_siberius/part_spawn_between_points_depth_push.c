#include "common.h"
#include "game/gameplay.h"
/* part_spawn_between_points_depth_push (112 bytes): spawns a record through level_build_spawn_record (here
   level_build_spawn_record) with two zeroed vectors whose z is +-0.4 of the z distance
   between the two points, and returns what the spawner returns. */

/* Spawns an effect between two points, pushing it forward and back along the depth axis by 40
   percent of the gap between them. */
void *part_spawn_between_points_depth_push(void *owner, float *start_pos, float *end_pos, void *extra, int option, void *extra_data, unsigned int extra_flags) {
    float start_velocity[4];
    float end_velocity[4];
    float depth_speed;
    qzero_nc(start_velocity);
    qzero_nc(end_velocity);
    depth_speed = (end_pos[2] - start_pos[2]) * 0.4f;
    start_velocity[2] = depth_speed;
    end_velocity[2] = -depth_speed;
    return level_build_spawn_record(owner, start_pos, start_velocity, end_pos, end_velocity, extra, option, extra_data, extra_flags);
}
