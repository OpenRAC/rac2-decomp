#include "common.h"
#include "pvars/launcher_sequence.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void moby_set_state(unsigned char *, int, int);

extern void scale_vector(VecQuad *, char *, float);

extern int fast_bsphere_check(VecQuad *, float);

extern float fast_arc_tan(float, float);

/* The table is indexed in 128-byte records; position starts at offset 0x30. */
typedef struct { char bytes[128]; } EntryECE0;
extern EntryECE0 *g_shooter_mount_table __attribute__((nosda));

/* Resets the object and snaps it to its current path point. It also remembers where it started and which way it must turn to reach the path point. */
void path_reset_follower_to_point(Moby *moby)
{
    VecQuad scratch;
    char *moby_alias = moby;
    LauncherSequenceVars *vars;
    MobyClass *definition;
    unsigned short flags;
    int path_index;
    char *path_point;
    float pos_y, pos_x;

    vars = moby->pvars;
    flags = moby->flags;
    definition = moby->pclass;
    moby->flags = (flags & 0xFFBE) | 0x1000;
    moby->collision = definition->collision;
    moby_set_state((unsigned char *)moby, 3, -1);
    moby->update_dist = 0xFF;
    moby->draw_dist = 0xFF;

    if (vars->mount_cuboid != 0) {
        scale_vector(&scratch, moby_alias, 0.0009765625f);
        path_index = fast_bsphere_check(&scratch, 128.0f);
        if (path_index != -1) {
            qcopy(moby->position, &g_shooter_mount_table[vars->mount_cuboid].bytes[0x30]);
        }
    }

    path_index = vars->path_index;
    path_point = (char *)(path_index * 128 + (int)g_shooter_mount_table);
    pos_x = moby->position[0];
    pos_y = moby->position[1];
    vars->rotation[2] = fast_arc_tan(*(float *)(path_point + 0x30) - pos_x, *(float *)(path_point + 0x34) - pos_y);
    qcopy(vars->offset, moby->position);
    qcopy(vars->anchor, &g_shooter_mount_table[vars->path_index].bytes[0x30]);
}
