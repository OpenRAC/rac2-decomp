#include "common.h"
#include "pvars/space.h"
#include "structs/moby.h"

/* The -G8 sibling of moby_start_movement_state.c: with -G8 the level globals are re-materialised at each use, as in retail. */

extern unsigned char *g_moby_l05_list_head;
extern unsigned char *g_linked_point_table;
extern int ref_L05_003D0728_00(void *dst, void *src);
extern int ref_L05_003D0728_01(void *obj, void *src, int id);
extern void ref_L05_003D0728_02(void *obj);

/* On its first frame, spawns a wave of small enemies of three kinds around the spawner. */
void space_spawn_enemy_wave(Moby *obj)
{
    long long buf[2];
    SpaceVars *info;
    unsigned char *list;
    unsigned char *entry;
    int i;

    if (obj->state != 0)
        return;
    info = obj->pvars;
    obj->state = 1;
    list = g_moby_l05_list_head;
    while (list != 0) {
        if (*(short *)(list + 0xAA) == 0x12B3) {
            *(long long *)&obj->light = *(long long *)(list + 0x38);
            break;
        }
        list = *(unsigned char **)(list + 0x28);
    }
    entry = g_linked_point_table + (info->start_point << 7);
    *(float *)(entry + 0x3C) = 1.0f;
    for (i = 0; i < info->third_count; i++) {
        ref_L05_003D0728_00(buf, entry);
        ref_L05_003D0728_01(obj, buf, 0x956);
    }
    list = g_moby_l05_list_head;
    while (list != 0) {
        if (*(short *)(list + 0xAA) == 0x12B6) {
            *(long long *)&obj->light = *(long long *)(list + 0x38);
            break;
        }
        list = *(unsigned char **)(list + 0x28);
    }
    for (i = 0; i < info->second_count; i++) {
        ref_L05_003D0728_00(buf, entry);
        ref_L05_003D0728_01(obj, buf, 0x953);
    }
    for (i = 0; i < info->first_count; i++) {
        ref_L05_003D0728_00(buf, entry);
        ref_L05_003D0728_01(obj, buf, 0x954);
    }
    ref_L05_003D0728_02(obj);
}
