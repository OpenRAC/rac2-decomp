#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SiberiusPathResetVars {
    /* 0x00 */ u8 pad_00[0x94];
    /* 0x94 */ s32 path_index;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x34];
    /* 0xD0 */ f32 unk_D0[4];
    /* 0xE0 */ u8 pad_E0[0x8];
    /* 0xE8 */ f32 unk_E8;
    /* 0xEC */ u8 pad_EC[0x4];
    /* 0xF0 */ f32 unk_F0[4];
} SiberiusPathResetVars;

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
    SiberiusPathResetVars *vars;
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

    if (vars->unk_98 != 0) {
        scale_vector(&scratch, moby_alias, 0.0009765625f);
        path_index = fast_bsphere_check(&scratch, 128.0f);
        if (path_index != -1) {
            qcopy(moby->position, &g_shooter_mount_table[vars->unk_98].bytes[0x30]);
        }
    }

    path_index = vars->path_index;
    path_point = (char *)(path_index * 128 + (int)g_shooter_mount_table);
    pos_x = moby->position[0];
    pos_y = moby->position[1];
    vars->unk_E8 = fast_arc_tan(*(float *)(path_point + 0x30) - pos_x, *(float *)(path_point + 0x34) - pos_y);
    qcopy(vars->unk_F0, moby->position);
    qcopy(vars->unk_D0, &g_shooter_mount_table[vars->path_index].bytes[0x30]);
}
