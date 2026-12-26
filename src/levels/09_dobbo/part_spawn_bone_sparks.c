#include "names.h"
/* func_L09_00403700 (152 bytes): while the object is in state 7, sparks four of its bones
   through func_002A8D70 with the controller's byte as the second coordinate. */
#include "common.h"
#include "pvars/dobbo_path_enemy.h"
#include "structs/moby.h"

extern int coll_test_hit_at_bone(float x, float y, float z, void *object, int bone, int mode, int first, int second, int third);

/* Makes sparks come off four of the object while it is in state 7. */
void part_spawn_bone_sparks(Moby *obj) {
    DobboPathEnemyVars *vars = obj->pvars;
    s32 i;

    if (obj->state == 7) {
        for (i = 0; i < 4; i++)
            coll_test_hit_at_bone(0.17f, vars->info.damage, 1.0f, obj, i, 0x4000001, 0, 1, 0);
    }
}
