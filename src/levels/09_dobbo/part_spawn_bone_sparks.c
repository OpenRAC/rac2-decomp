#include "common.h"
/* part_spawn_bone_sparks (152 bytes): while the object is in state 7, sparks four of its bones
   through coll_test_hit_at_bone with the controller's byte as the second coordinate. */
#include "pvars/dobbo_path_enemy.h"
#include "structs/moby.h"

extern int coll_test_hit_at_bone(void *object, int bone, float x, float y, int mode, float z, int first, int second, int third);

/* Makes sparks come off four of the object while it is in state 7. */
void part_spawn_bone_sparks(Moby *obj) {
    DobboPathEnemyVars *vars = obj->pvars;
    s32 i;

    if (obj->state == DOBBO_PATH_ENEMY_FLIES_AT_PLAYER) {
        for (i = 0; i < 4; i++)
            coll_test_hit_at_bone(obj, i, 0.17f, vars->info.damage, 0x4000001, 1.0f, 0, 1, 0);
    }
}
