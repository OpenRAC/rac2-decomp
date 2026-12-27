#include "common.h"
#include "structs/path.h"
#include "game/math.h"
#include "game/collision.h"

typedef struct RecordView {
    unsigned char prefix_00[0x10];
    short n10;
    short n12;
    short n14;
    short n16;
    unsigned char pad_18[4];
    int *list1C;
    int *list20;
    int *list24;
    int *list28;
} RecordView;

extern char *g_areas_l00[] __attribute__((sda));
extern char *D_L00_001B1B00_sda __attribute__((sda));
extern LevelPath *g_paths_alt[];

extern int is_point_in_sphere(void *a, void *b);

/* Tells whether a point is inside the region with the given index, by testing its bounds and then each of its shapes. */
int coll_point_inside_region(void *pos, int index)
{
    char *base;
    RecordView *rec;
    int off;
    int i;
    LevelPath *shape;

    if (index < 0)
        return 0;
    base = g_areas_l00[0];
    if (index >= *(int *)base)
        return 0;
    off = index * 0x30 + 0x20;
    if (is_point_in_sphere(pos, base + off) == 0)
        return 0;
    rec = (RecordView *)(D_L00_001B1B00_sda + off);
    for (i = 0; i < rec->n12; i++) {
        if (IsPointInCuboid(pos, rec->list20[i]) != 0)
            return 1;
    }
    for (i = 0; i < rec->n14; i++) {
        if (coll_is_point_inside_unit_sphere(pos, rec->list24[i]) != 0)
            return 1;
    }
    for (i = 0; i < rec->n16; i++) {
        if (coll_point_inside_record_volume(pos, rec->list28[i]) != 0)
            return 1;
    }
    for (i = 0; i < rec->n10; i++) {
        shape = g_paths_alt[rec->list1C[i]];
        if (point_in_path_xy(pos, shape->points, shape->count) != 0)
            return 1;
    }
    return 0;
}
