#include "common.h"
#include "structs/cuboid.h"
#include "pvars/space.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/vehicles.h"

/* The -G8 sibling of moby_start_movement_state.c: with -G8 the level globals are re-materialised at each use, as in retail. */

extern Moby *g_moby_list_head_l05;
extern Cuboid *g_cuboids_l05;

/* On its first frame, spawns a wave of small enemies of three kinds around the spawner. */
void space_spawn_enemy_wave(Moby *obj)
{
    long long buf[2];
    SpaceVars *info;
    unsigned char *list;
    Cuboid *entry;
    int i;

    if (obj->state != 0)
        return;
    info = obj->pvars;
    obj->state = 1;
    list = g_moby_list_head_l05;
    while (list != 0) {
        if (*(short *)(list + 0xAA) == 0x12B3) {
            obj->light = *(long long *)(list + 0x38);
            break;
        }
        list = *(unsigned char **)(list + 0x28);
    }
    entry = &g_cuboids_l05[info->start_point];
    entry->position[3] = 1.0f;
    for (i = 0; i < info->third_count; i++) {
        math_random_point_in_box_transformed(buf, entry);
        space_debris_spawn_piece(obj, buf, 0x956);
    }
    list = g_moby_list_head_l05;
    while (list != 0) {
        if (*(short *)(list + 0xAA) == 0x12B6) {
            obj->light = *(long long *)(list + 0x38);
            break;
        }
        list = *(unsigned char **)(list + 0x28);
    }
    for (i = 0; i < info->second_count; i++) {
        math_random_point_in_box_transformed(buf, entry);
        space_debris_spawn_piece(obj, buf, 0x953);
    }
    for (i = 0; i < info->first_count; i++) {
        math_random_point_in_box_transformed(buf, entry);
        space_debris_spawn_piece(obj, buf, 0x954);
    }
    DeleteMoby(obj);
}
