#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PathPuzzle4Vars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s16 selected;
    /* 0x54 */ u8 pad_54[0x8];
    /* 0x5C */ s16 unk_5C;
} PathPuzzle4Vars;

extern struct { u8 pad[0x148]; f32 x, y; } g_pad_state;
extern f32 g_puzzle_node_directions[][4];
extern f32 g_path_puzzle_stick_axes[][4];
extern void matrix_mul_vec3(void *, void *, void *);
extern f32 FastVecDot(void *, void *);
extern f32 fast_arc_tan(f32, f32);
extern f32 FastDiffRots(f32, f32);
/* Reads the stick direction and picks the open node that lies closest to it; returns 1 when one was chosen. */
int path_puzzle_select_node_from_stick(Moby *moby) {
    f32 node_dir[4] __attribute__((aligned(16)));
    PathPuzzle4Vars *vars = moby->pvars;
    f32 x = -g_pad_state.x;
    f32 y = -g_pad_state.y;
    f32 angle, best, dot_x, dot_y, node_angle, angle_diff;
    int selected, i, index;
    if (x*x + y*y < 0.9f) return 0;
    best = 1.57f;
    angle = fast_arc_tan(x, y);
    selected = -1;
    for (i = 0; i < 8 && ((u8 *)vars)[0x40+i] != 255; i++) {
        index = ((u8 *)vars)[0x40+i];
        matrix_mul_vec3(node_dir, g_puzzle_node_directions[index], moby->rot_rows);
        dot_x = FastVecDot(node_dir, g_path_puzzle_stick_axes[0]);
        dot_y = FastVecDot(node_dir, g_path_puzzle_stick_axes[1]);
        node_angle = fast_arc_tan(dot_x, dot_y);
        angle_diff = FastDiffRots(node_angle, angle);
        if (angle_diff < best) { selected = index; best = angle_diff; }
    }
    index = vars->unk_5C;
    if (index != vars->unk_50) {
        matrix_mul_vec3(node_dir, g_puzzle_node_directions[index], moby->rot_rows);
        dot_x = FastVecDot(node_dir, g_path_puzzle_stick_axes[0]);
        dot_y = FastVecDot(node_dir, g_path_puzzle_stick_axes[1]);
        node_angle = fast_arc_tan(dot_x, dot_y);
        angle_diff = FastDiffRots(node_angle, angle);
        if (angle_diff < best) selected = index;
    }
    if (selected != -1) { vars->selected = selected; return 1; }
    return 0;
}

