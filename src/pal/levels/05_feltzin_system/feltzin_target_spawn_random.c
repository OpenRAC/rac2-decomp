#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"

#include "structs/vector.h"
extern u8 *space_spawn_enemy_pal(s32 a0, s32 a1);
extern void follower_start_random_push_pal(u8 *a0);

/* Spawns a target moby at a random joint of the object and points it along that joint. */
void feltzin_target_spawn_random_pal(u8 *moby) {
    VecQuad v[6];
    u8 *pw;
    u8 *px;
    Moby *spawned;
    s32 point_index;

    spawned = space_spawn_enemy_pal(MOBY_CLASS_FELTZIN_ENEMY_C, 1);
    *(VecQuad *)v = 0;
    ((f32 *)v)[2] = 1.0f;
    if (spawned == 0)
        return;
    point_index = math_random_int_range(0, 4);
    pw = (u8 *)&v[1];
    moby_transform_joint_to_world(moby, point_index, pw);
    px = (u8 *)&v[2];
    moby_transform_joint_point(moby, point_index, px);
    qcopy(spawned->position, pw);
    qcopy(spawned->rot_rows, px);
    FastVecCross(spawned->rot_rows[1], spawned->rot_rows, v);
    vec_scale_to_length(spawned->rot_rows[1], spawned->rot_rows[1], 1.0f);
    FastVecCross(spawned->rot_rows[2], spawned->rot_rows[1], spawned->rot_rows);
    follower_start_random_push_pal(spawned);
}
