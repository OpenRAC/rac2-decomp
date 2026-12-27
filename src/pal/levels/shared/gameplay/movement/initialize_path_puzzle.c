#include "common.h"
#include "pvars/timed_path_puzzle.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/moby.h"

/* InitializePathPuzzle_pal, the PAL copy of InitializePathPuzzle: the same C, where the starting timer
   is a word scaled to 50 Hz and set last, with the length cleared first. The function reads the
   starting timer through $gp, and its float tests branch to the label on the mtc1 hazard nop:
   a -G8 unit of its own with -frac2-hazard-labels. */

/* The path record at +0x68 of the puzzle object (the fields UpdateTimedPathPuzzle and
   UpdateChoicePath use from +0x50 on). */
extern Vec4f g_puzzle_node_directions[14];
extern int g_path_puzzle_adjacency[14][6];
extern int g_path_puzzle_duration __attribute__((sda));
extern f32 g_puzzle_rotation_quat[4] __attribute__((sda));
extern void choice_list_build(u8 *);

/* Sets the fourteen node vectors to unit length and lists in each node's row of the shared
   six-entry neighbour table the nodes whose direction is close to its own (dot product above
   0.5, or above -0.1 when none of the node's components is zero); then sets the orientation
   from the angles at +0xF0, builds the path (path_puzzle_generate_route, SelectPathStepNodes) and the
   choice list, and starts the walk at node 0 with the starting timer. */
void InitializePathPuzzle_pal(Moby *moby) {
    TimedPathPuzzleVars *path = moby->pvars;
    u8 *position;
    u8 *rotation;
    Vec4f *node;
    int k, row, col, i, j, n, m;
    f32 dot, threshold;

    for (k = 0; k < 14; k++) {
        vec_scale_to_length(&g_puzzle_node_directions[k], &g_puzzle_node_directions[k], 1.0f);
        path->facing[k] = 255;
    }
    path->facing[14] = 255;
    rotation = moby->rot_rows;
    position = moby->rot;

    for (row = 0; row < 14; row++)
        for (col = 0; col < 6; col++)
            g_path_puzzle_adjacency[row][col] = -1;

    for (i = 0; i < 14; i++) {
        n = 0;
        for (j = 0; j < 14; j++) {
            if (i != j) {
                node = &g_puzzle_node_directions[i];
                dot = FastVecDot(node, &g_puzzle_node_directions[j]);
                threshold = 0.5f;
                if (node->x != 0.0f && node->y != 0.0f && node->z != 0.0f)
                    threshold = -0.1f;
                if (dot > threshold)
                    g_path_puzzle_adjacency[i][n++] = j;
            }
        }
    }

    mat_get_euler_angles(rotation, position);
    mat_build_rotation_from_angles(g_puzzle_rotation_quat, position);
    srand(path->seed);
    path_puzzle_generate_route(moby);
    SelectPathStepNodes(moby);
    choice_list_build(moby);
    path_puzzle_choose_next_node(moby);

    for (m = 0; m < 16; m++) {
        path->order[m] = 255;
        path->visited[m] = 0;
    }
    path->order[0] = 0;
    path->visited[0] = 1;
    path->length = 0;
    path->pending_node = -1;
    path->node = 0;
    path->last_node = 0;
    path->next_node = 0;
    path->cursor = 0;
    path->depth = 0;
    path->time_left = PAL_FRAMES(g_path_puzzle_duration);
}
