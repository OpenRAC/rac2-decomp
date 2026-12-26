#include "common.h"
#include "structs/vector.h"

extern char *g_path_l05_entry_table MACRO_ADDR;
extern char *g_feltzin_target_mobys MACRO_ADDR;
extern char g_ship_record_position[] MACRO_ADDR;
extern VecQuad g_projectile_pos_scratch;
extern void FastVecScale(char *, char *, char *, float);
extern void FastVecAdd(char *, char *, char *);
extern int coll_process_hit(char *, float, int, char *, int);

/* Builds the object's 0x30 block from a bound record and, when the lookup succeeds,
   its colour constant. */
/* Moves the ship's saved position back by a given amount and sets the ship's color if the model lookup works. */
void ship_update_record_transform(char *object, float strength)
{
    float local[4];
    char *entry = (char *)((*(short *)(object + 0x84) << 5) + (int)g_path_l05_entry_table);
    char *sub = *(char **)(entry + 0x1C);
    char *record = g_feltzin_target_mobys + (*(int *)(sub + 0x20) << 8);

    FastVecScale((char *)local, object, entry, -strength);
    FastVecAdd(g_ship_record_position, g_ship_record_position, (char *)local);
    if (coll_process_hit(object + 0x30, 0.25f, 0x10, record, 0) != 0)
        *(VecQuad *)(object + 0x30) = *(VecQuad *)&g_projectile_pos_scratch;
}
