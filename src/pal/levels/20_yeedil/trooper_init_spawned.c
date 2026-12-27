#include "common.h"
#include "structs/moby.h"
#include "pvars/yeedil_trooper.h"
#include "game/moby.h"
#include "game/animation.h"
#include "vector_math.h"

/* Three words handed to the spawner through a pointer to a copy, as the other callers pass their block. */
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} TrooperSpawnedArgs;

extern int trooper_spawn_parts_pal(char *, int);
extern void trooper_destroy_parts(char *);

/* Sets up a spawned object at pos/rot; if it finds its slot it passes the three link words on. */
int trooper_init_spawned_pal(Moby *obj, char *pos, char *rot)
{
    YeedilTrooperVars *vars = obj->pvars;
    u8 *bytes = (u8 *)vars->bytes_270;
    s32 i;
    TrooperSpawnedArgs arg;
    TrooperSpawnedArgs st;
    int ret;

    obj->flags = (obj->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    obj->collision = obj->pclass->collision;
    moby_set_state(obj, 2, 0);
    anim_start_immediate(obj, 2, 0);
    obj->death_count = 0;
    obj->anim_speed = 1.0f;
    for (i = 0; i < 12; i++)
        bytes[i] = math_random_int_range(0x40, 0xFE);
    vars->keeps_distance = 0;
    qcopy(obj->position, pos);
    qcopy(obj->rot, rot);
    obj->parts_left = 0xF;
    refresh_moby_spatial_bounds(obj);
    if (trooper_spawn_parts_pal(obj, 1) == 0) {
        trooper_destroy_parts(obj);
        ret = 0;
    } else {
        vars->info.health = vars->info.max_health;
        vars->reaction.flags = 0;
        anim_start_immediate(vars->child_254, 2, 0);
        st.a = (s32)(void *)vars->child_254;
        st.b = (s32)(void *)vars->child_258;
        st.c = (s32)(void *)vars->child_25C;
        arg = st;
        moby_fuse_linked_objects(obj, pos, rot, &arg, 3);
        ret = 1;
    }
    return ret;
}
