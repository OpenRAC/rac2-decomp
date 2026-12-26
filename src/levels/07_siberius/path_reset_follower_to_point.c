#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));

extern void moby_set_state(unsigned char *, int, int);

extern void scale_vector(TI128 *, char *, float);

extern int fast_bsphere_check(TI128 *, float);

extern float fast_arc_tan(float, float);

/* The table is indexed in 128-byte records; position starts at offset 0x30. */
typedef struct { char bytes[128]; } EntryECE0;
extern EntryECE0 *g_shooter_mount_table __attribute__((nosda));

/* Resets the object and snaps it to its current path point. It also remembers where it started and which way it must turn to reach the path point. */
void path_reset_follower_to_point(Moby *moby)
{
    TI128 scratch;
    char *moby_alias = moby;
    char *vars;
    char *definition;
    unsigned short flags;
    int path_index;
    char *path_point;
    float pos_y, pos_x;

    vars = moby->pvars;
    flags = moby->flags;
    definition = moby->pclass;
    moby->flags = (flags & 0xFFBE) | 0x1000;
    moby->collision = *(int *)(definition + 0x10);
    moby_set_state((unsigned char *)moby, 3, -1);
    moby->update_dist = 0xFF;
    moby->draw_dist = 0xFF;

    if (*(int *)(vars + 0x98) != 0) {
        scale_vector(&scratch, moby_alias, 0.0009765625f);
        path_index = fast_bsphere_check(&scratch, 128.0f);
        if (path_index != -1) {
            qcopy(moby->position, &g_shooter_mount_table[*(int *)(vars + 0x98)].bytes[0x30]);
        }
    }

    path_index = *(int *)(vars + 0x94);
    path_point = (char *)(path_index * 128 + (int)g_shooter_mount_table);
    pos_x = moby->position[0];
    pos_y = moby->position[1];
    *(float *)(vars + 0xE8) = fast_arc_tan(*(float *)(path_point + 0x30) - pos_x, *(float *)(path_point + 0x34) - pos_y);
    qcopy(vars + 0xF0, moby->position);
    qcopy(vars + 0xD0, &g_shooter_mount_table[*(int *)(vars + 0x94)].bytes[0x30]);
}
