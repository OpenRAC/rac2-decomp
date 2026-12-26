#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"


/* Spawns a target object at a random point of the given object and gives it a facing. */
void feltzin_target_spawn_random(u8 *moby) {
    VecQuad v[6];
    u8 *pw;
    u8 *px;
    u8 *spawned;
    s32 point_index;

    spawned = SpawnFreeLevelObjectById(0x10F5 /* moby class 4341 */, 1);
    *(VecQuad *)v = 0;
    ((f32 *)v)[2] = 1.0f;
    if (spawned == 0)
        return;
    point_index = math_random_int_range(0, 4);
    pw = (u8 *)&v[1];
    moby_transform_joint_to_world(moby, point_index, pw);
    px = (u8 *)&v[2];
    moby_transform_joint_point(moby, point_index, px);
    qcopy(spawned + 0x10, pw);
    qcopy(spawned + 0xC0, px);
    FastVecCross(spawned + 0xD0, spawned + 0xC0, (u8 *)v);
    vec_scale_to_length(spawned + 0xD0, spawned + 0xD0, 1.0f);
    FastVecCross(spawned + 0xE0, spawned + 0xD0, spawned + 0xC0);
    follower_start_random_push(spawned);
}
