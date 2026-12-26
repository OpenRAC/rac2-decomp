#include "common.h"
#include "pal_units.h"
#include "game/collision.h"
#include "vector_math.h"

#include "pvars/robot_guard.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float g_enemy_path_speed __attribute__((sda));
extern u8 g_path_zone_table[];

/* Moves the enemy along a path toward the next point and says when it has reached the end (PAL: 50 Hz step). */
int AdvanceAlongPath_pal(Moby *moby, u8 *path) {
    RobotGuardVars *vars = moby->pvars;
    u8 *zone = *(u8 **)(g_path_zone_table + (vars->path << 2));
    float entry[4];
    float dir[4];
    float rot[4];
    float len;
    u8 *src;

    if (vars->entry_point > 0) {
        src = (u8 *)(vars->entry_point << 4);
        src += (s32)path;
        src += 0x10;
    }
    else
        src = zone + 0x10;
    qcopy(entry, src);
    if (vars->entry_point > 0) {
        FastVecSub(rot, path + ((vars->entry_point << 4) + 0x10),
                      path + (vars->entry_point << 4));
        vec_copy(dir, rot);
        len = FastVecLength(dir);
        if (g_enemy_path_speed * PAL_SPEED(PER_SEC(1)) < len)
            vec_scale_to_length(dir, dir, g_enemy_path_speed * PAL_SPEED(PER_SEC(1)));
        FastVecAdd(moby->position, moby->position, dir);
    } else {
        FastVecSub(rot, zone + 0x10, path + (*(s32 *)path << 4));
        vec_copy(dir, rot);
        len = FastVecLength(dir);
        if (g_enemy_path_speed * PAL_SPEED(PER_SEC(1)) < len)
            vec_scale_to_length(dir, dir, g_enemy_path_speed * PAL_SPEED(PER_SEC(1)));
        FastVecAdd(moby->position, moby->position, dir);
    }
    if (fast_vec_dist(moby->position, entry) <= 0.5f) {
        s32 index = vars->entry_point;

        if (index == -1)
            return 1;
        if (*(s32 *)path - 1 == index) {
            float ground;

            vars->entry_point = -1;
            ground = coll_probe_ground_height_below(zone + 0x10, 0, 0.5f);
            if (*(float *)(zone + 0x18) - ground < 10.0f)
                *(float *)(zone + 0x18) = ground + 0.5f;
        } else {
            vars->entry_point = index + 1;
        }
    }
    return 0;
}
