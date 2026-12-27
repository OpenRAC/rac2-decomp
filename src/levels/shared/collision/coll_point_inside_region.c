#include "common.h"
#include "structs/path.h"
#include "game/math.h"
#include "game/collision.h"
#include "structs/area.h"

extern AreaList *g_areas_l00[] __attribute__((sda));
extern char *D_L00_001B1B00_sda __attribute__((sda));
extern LevelPath *g_paths_alt[];

extern int is_point_in_sphere(void *a, void *b);

/* Tells whether a point is inside the region with the given index, by testing its bounds and then each of its shapes. */
int coll_point_inside_region(void *pos, int index)
{
    AreaList *base;
    Area *area;
    int off;
    int i;
    LevelPath *shape;

    if (index < 0)
        return 0;
    base = g_areas_l00[0];
    if (index >= base->count)
        return 0;
    off = index * 0x30 + 0x20;
    if (is_point_in_sphere(pos, (char *)base + off) == 0)
        return 0;
    area = (Area *)(D_L00_001B1B00_sda + off);
    for (i = 0; i < area->cuboid_count; i++) {
        if (IsPointInCuboid(pos, area->cuboids[i]) != 0)
            return 1;
    }
    for (i = 0; i < area->sphere_count; i++) {
        if (coll_is_point_inside_unit_sphere(pos, area->spheres[i]) != 0)
            return 1;
    }
    for (i = 0; i < area->cylinder_count; i++) {
        if (coll_point_inside_record_volume(pos, area->cylinders[i]) != 0)
            return 1;
    }
    for (i = 0; i < area->path_count; i++) {
        shape = g_paths_alt[area->paths[i]];
        if (point_in_path_xy(pos, shape->points, shape->count) != 0)
            return 1;
    }
    return 0;
}
