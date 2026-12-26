#include "include_asm.h"
#include "common.h"
#include "pvars/desert_dune_monster.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern float coll_find_ground_height_floor(void *position, float first, float second, float floor);
extern int GetCollHitMaterial(void);

/* Works out the ground heights under the object and keeps a floor height at least a little above a minimum. */
void moby_update_ground_probe(Moby *moby)
{
    float aim[4] __attribute__((aligned(16)));
    DesertDuneMonsterVars *vars = moby->pvars;

    qcopy(aim, moby->position);
    aim[2] = aim[2] + 20.0f;
    vars->height = coll_find_ground_height_floor(aim, vars->spawn_position[2] + 10.0f, vars->spawn_position[2] - 3.0f, vars->reaction.min_height);
    if (GetCollHitMaterial() == 0)
        vars->height = vars->height + 2.0f;
    {
        float height = vars->height + 6.5f;
        vars->target_z = height > g_hero.motion.pos[2] ? height : g_hero.motion.pos[2];
    }
}
