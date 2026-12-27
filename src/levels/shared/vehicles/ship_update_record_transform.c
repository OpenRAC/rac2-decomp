#include "common.h"
#include "structs/collision.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern Moby *g_camera_defs_l05 MACRO_ADDR;
extern Moby *g_moby_pool_start_l05 MACRO_ADDR;
extern char g_ship_record_position[] MACRO_ADDR;
extern CollisionHit g_collision_hit_l05;
extern void FastVecScale(char *, char *, char *, float);
extern void FastVecAdd(char *, char *, char *);
extern int coll_process_hit(char *, float, int, char *, int);

/* Builds the object's 0x30 block from a bound record and, when the lookup succeeds,
   its colour constant. */
/* Moves the ship's saved position back by a given amount and sets the ship's color if the model lookup works. */
void ship_update_record_transform(char *object, float strength)
{
    float local[4];
    char *entry = (char *)((*(short *)(object + 0x84) << 5) + (int)g_camera_defs_l05);
    char *sub = *(char **)(entry + 0x1C);
    Moby *record = &g_moby_pool_start_l05[*(int *)(sub + 0x20)];

    FastVecScale((char *)local, object, entry, -strength);
    FastVecAdd(g_ship_record_position, g_ship_record_position, (char *)local);
    if (coll_process_hit(object + 0x30, 0.25f, 0x10, record, 0) != 0)
        vec_copy((object + 0x30), ((u8 *)&g_collision_hit_l05 + 0x30));
}
