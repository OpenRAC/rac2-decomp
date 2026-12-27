#include "common.h"
#include "vector_math.h"

#include "pvars/path_enemy.h"
#include "structs/moby.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
} AimAtPathCursorAndAdvancePoint;

extern char g_paths_l12[];
extern int moby_step_controller_pal(char *a, char *b, f32 c);

/* Aim pass over the slot the 0x110 record names: measure the two position differences,
   turn them into an angle, hand the slot to the shared pass, and step the 0x224 cursor
   when the pass reports one of the 0x8F bits. */
s32 AimAtPathCursorAndAdvance_pal(char *obj)
{
    Moby *moby = obj;
    PathEnemyVars *vars = moby->pvars;
    char *tbl = g_paths_l12;
    s32 path = *(s32 *)(tbl + vars->zone * 4);
    s32 point_offset = vars->cursor << 4;
    char *source = (char *)point_offset;
    AimAtPathCursorAndAdvancePoint *point;
    int copy[4] __attribute__((aligned(16)));
    f32 dx;
    f32 dy;
    f32 angle;
    s32 cursor;

    source += path;
    source += 0x10;
    qcopy_nc(copy, source);
    point = (char *)path + point_offset;
    dx = point->unk_10 - moby->position[0];
    dy = point->unk_14 - moby->position[1];
    angle = fast_arc_tan(dx, dy);
    if ((moby_step_controller_pal(moby, (char *)path + ((vars->cursor << 4) + 0x10), angle) & 0x8F) != 0) {
        cursor = vars->cursor;
        if (cursor == vars->stop_point)
            return 1;
        vars->cursor = cursor + 1;
    }
    return 0;
}
