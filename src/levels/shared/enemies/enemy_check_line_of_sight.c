#include "common.h"
#include "structs/moby.h"
#include "pvars/trooper.h"
#include "structs/vector.h"
#include "game/collision.h"


extern s32 *g_path_l09_table[];

extern char g_collision_hit_object[];

/* Checks whether the enemy has a clear line to its target. Returns 1 if something blocks the view. */
s32 enemy_check_line_of_sight(Moby *moby, s32 checkSolid, s32 fromPathPoint, s32 lowShot)
{
    TrooperVars *vars = moby->pvars;
    VecQuad pos[1];
    VecQuad aim[1];
    VecQuad probe[1];
    s32 blocked;

    if (vars->is_blind != 0)
        return 1;
    pos[0] = *(VecQuad *)moby->position;
    if (fromPathPoint != 0 && vars->path != -1 && vars->move.path_goal != -1)
        pos[0] = *(VecQuad *)((char *)g_path_l09_table[vars->path] + vars->move.path_goal * 16 + 0x10);
    if (lowShot != 0)
        ((float *)pos)[2] += 1.0f;
    else
        ((float *)pos)[2] += 1.76f;
    aim[0] = *(VecQuad *)vars->aim.moby->position;
    blocked = 0;
    ((float *)aim)[2] += 1.18f;
    if (CollLine(pos, aim, 0, moby, 0) == 0 || *(Moby **)g_collision_hit_object == vars->aim.moby)
        blocked = 1;
    if (checkSolid != 0 && blocked == 0) {
        probe[0] = *(VecQuad *)(g_collision_hit_object + 8);
        if (coll_test_point(probe, 1, moby, 0.5f) != 0) {
            Moby *hit = *(Moby **)g_collision_hit_object;
            if (hit == 0 || hit->pclass == 0 || *(s16 *)((char *)hit->pclass + 0x46) != 5)
                blocked = 1;
        }
    }
    return blocked;
}
