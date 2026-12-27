#include "common.h"
#include "structs/path.h"
#include "structs/collision.h"
#include "structs/vector.h"
#include "game/collision.h"
#include "pvars/trooper.h"
#include "structs/moby.h"


extern LevelPath *g_paths_l12[];

extern char g_str_guard_line_of_sight[];
extern CollisionHit g_collision_hit_l12;
extern void STUB_printf(void *);

/* Checks whether the guard's line of sight to its target is blocked. Returns 1 when something
   is in the way. */
s32 guard_is_line_of_sight_blocked(Moby *moby, s32 checkHitKind, s32 useAnchor, s32 crouched)
{
    TrooperVars *vars = moby->pvars;
    VecQuad pos[1];
    VecQuad aim[1];
    VecQuad probe[1];
    s32 blocked;

    if (vars->is_blind != 0)
        return 1;
    pos[0] = *(VecQuad *)moby->position;
    if (useAnchor != 0 && vars->path != -1 && vars->move.path_goal != -1)
        pos[0] = *(VecQuad *)&g_paths_l12[vars->path]->points[vars->move.path_goal].x;
    if (crouched != 0)
        ((float *)pos)[2] += 1.0f;
    else
        ((float *)pos)[2] += 1.76f;
    aim[0] = *(VecQuad *)vars->aim.moby->position;
    blocked = 0;
    ((float *)aim)[2] += 1.18f;
    if (CollLine(pos, aim, 0, moby, 0) == 0 || (Moby *)g_collision_hit_l12.moby == vars->aim.moby)
        blocked = 1;
    STUB_printf(g_str_guard_line_of_sight);
    if (checkHitKind != 0 && blocked == 0) {
        probe[0] = *(VecQuad *)((u8 *)&g_collision_hit_l12 + 0x20);
        if (coll_test_point(probe, 1, moby, 0.5f) != 0) {
            Moby *h = (Moby *)g_collision_hit_l12.moby;
            if (h == 0 || h->pclass == 0 || h->pclass->type != 5)
                blocked = 1;
        }
    }
    return blocked;
}
