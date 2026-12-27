#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/collision.h"
#include "pvars/siberius_shooter_entity.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/collision.h"


extern CollisionHit g_collision_hit_l07;
/* `sda` on an incomplete array: the one-instruction address the assembler expands absolute. */
extern Vec4 g_zero_vector_l07 __attribute__((sda));

/* With no platform recorded at +0x314, probe from 2 above to 3 below the object and record a hit
   object whose flags have bit 1; otherwise carry the object along with its platform (states 7 and
   11 use coll_apply_push_to_object) and, in mode 3, recompute its height on it. In that branch the position
   and +0xF0 vector are written `arg + 0x10` / `arg + 0xF0` at each use, without a variable:
   gcse then shares them through the copies retail has. */
void entity_ride_platform_snap_height(Moby *moby)
{
    SiberiusShooterEntityVars *vars = moby->pvars;
    float probe_start[4] __attribute__((aligned(16)));
    float probe_end[4] __attribute__((aligned(16)));
    float local_offset[4] __attribute__((aligned(16)));
    char *platform = vars->platform;
    char *pos;

    if (platform == 0) {
        pos = moby->position;
        vec_copy(probe_start, pos);
        vec_copy(probe_end, pos);
        probe_start[2] += 2.0f;
        probe_end[2] -= 3.0f;
        if (CollLine(probe_start, probe_end, 0, moby, 0) && g_collision_hit_l07.moby != 0) {
            if (moby_get_ride(g_collision_hit_l07.moby)->flags & 2) {
                vars->platform = g_collision_hit_l07.moby;
                FastVecSub(local_offset, pos, (vars->platform) + 0x10);
                vec_transform_by_object_or_given(vars->platform, local_offset, local_offset, 0);
                vars->floor_height = local_offset[2] - 1.0f;
                moby_get_attachment_rotation_angles(moby, vars->platform, pos, moby->rot, vars->platform_position, vars->platform_rotation);
            }
            vars->move.flags |= 0x100;
        }
    } else {
        vec_copy(vars->home, moby->position);
        if (moby->state == SIBERIUS_SHOOTER_WAITS_FOR_GROUP || moby->state == 11)
            coll_apply_push_to_object(moby, platform, vars->platform_position, vars->platform_rotation, moby->position, moby->rot);
        else
            moby_transform_point_and_rotation_by_parent(moby, platform, moby->position, moby->rot, moby->position, moby->rot);
        euler_rotation_basis(moby->rot_rows, moby->rot);
        mat_align_to_dir(moby->rot_rows, (vars->platform) + 0xE0, 0);
        mat_get_euler_angles(moby->rot_rows, moby->rot);
        if (moby->behavior == SIBERIUS_SHOOTER_WAS_HIT) {
            FastVecSub(probe_start, moby->position, (vars->platform) + 0x10);
            vec_transform_by_object_or_given(vars->platform, probe_start, probe_start, 0);
            probe_start[2] = vars->floor_height;
            matrix_mul_vec3(probe_start, probe_start, (vars->platform) + 0xC0);
            vars->reaction.min_height = probe_start[2] + ((Moby *)vars->platform)->position[2];
            if (moby->position[2] < vars->reaction.min_height)
                moby_queue_hit(moby, g_hero.moby, 0x10000, moby->position, &g_zero_vector_l07, 7.0f);
        }
    }
}
