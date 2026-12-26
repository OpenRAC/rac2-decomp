#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"

/* Moves an object using its controller; vector fields cover complete quadwords.
 * The two volatile reads at controller +0x90 reproduce distinct retail accesses.
 * AAA00 returns float even though this caller ignores it. Its declaration keeps
 * the observed EE argument banks; native ports must use a consistent interface.
 */


extern float g_controller_velocity_limit __attribute__((sda));

/* The float argument is the second declared parameter: that order fixes the instruction order of the call setup. */
extern float math_approach_target_with_direction_mode(void *, float, void *, float, float, float, int);

/* Works out the speed of an object from its controller: it speeds up toward the target or slows down, and rises or falls with gravity. */
void moby_update_controller_velocity(Moby *self, MoveController *ctl, void *target, float x)
{
    float local[4] __attribute__((aligned(16)));
    float local2[4] __attribute__((aligned(16)));
    float h, scale, dist, dot, len, len2, diff, g90;

    if (!(ctl->flags & 0x10))
        math_approach_target_with_direction_mode(&self->rot[2], x, &ctl->turn_velocity, ctl->turn_accel, ctl->turn_braking, ctl->max_turn_speed, 0);
    h = FastDiffRots(self->rot[2], x);
    if (!(ctl->flags & 0x10) && ctl->walk_angle < h) {
        vec_clear_128(local);
        if (h - ctl->walk_angle > ctl->turn_velocity * 30.0f)
            ctl->inner_flags |= 2;
    } else {
        ctl->inner_flags &= ~2;
        dist = vec_distance_xy(self->position, target);
        ctl->target_distance = dist;
        if (dist <= ctl->arrive_distance) {
            vec_clear_128(local);
        } else {
            scale = square_root(2.0f * (dist - ctl->arrive_distance) * ctl->braking);
            if (ctl->max_speed < scale)
                scale = ctl->max_speed;
            h = x;
            if (ctl->blocked_frames != 0) {
                x = FastAddRotations(fast_arc_tan(ctl->wall_point[0] - self->position[0], ctl->wall_point[1] - self->position[1]), 3.14159f);
                h = fast_subtract_rotations(h, x);
                if (g_controller_velocity_limit < h)
                    h = g_controller_velocity_limit;
                else if (h < -g_controller_velocity_limit)
                    h = -g_controller_velocity_limit;
                h = FastAddRotations(h, x);
            }
            local[0] = FastCos(h) * scale;
            local[1] = FastSin(h) * scale;
            local[2] = 0;
        }
    }
    FastVecSub(local2, local, ctl->velocity);
    local2[2] = 0;
    dot = FastVecDot(local, ctl->velocity);
    if (0.0f < dot)
        vec_clamp_length(local2, ctl->accel);
    else
        vec_clamp_length(local2, ctl->braking);
    FastVecAdd(ctl->velocity, ctl->velocity, local2);
    len = vec_length_xy(ctl->velocity);
    ctl->speed = len;
    if (ctl->flags & 4)
        return;
    g90 = ctl->ground_height;
    if (g90 < self->position[2]) {
        if (ctl->air_frames < 2) {
            if (self->position[2] - g90 < 0.15f) {
                len2 = vec_length_xy(ctl->ground_normal);
                if (DEG(5) < fast_arc_tan(ctl->ground_normal[2], len2)) {
                    if (-FastVecDot(ctl->velocity, ctl->ground_normal) < ctl->velocity[2])
                        ctl->velocity[2] = -FastVecDot(ctl->velocity, ctl->ground_normal);
                }
            }
        }
        ctl->velocity[2] = ctl->velocity[2] - ctl->gravity;
        if (ctl->ground_frames == 0)
            ctl->result |= 0x20;
    } else {
        diff = g90 - self->position[2];
        if (diff < ctl->velocity[2])
            ctl->velocity[2] = diff;
        else if (ctl->velocity[2] < 0.0f)
            ctl->velocity[2] = 0.0f;
        math_approach_target_with_braking(&ctl->velocity[2], ctl->ground_height - self->position[2], PER_SEC_SQ(40), PER_SEC_SQ(40), 1.0f);
    }
}
