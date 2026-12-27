#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"


/* The path record at +0x68 of the puzzle object (see InitializePathPuzzle). */
typedef struct {
    u8 order[16];
    u8 visited[16];
    u8 path[16];
    u8 facing[16];
    u8 choices[16];
    s16 current;
    s16 next;
    u8 pad54[8];
    s16 last;
    s16 length;
} PuzzlePath;

extern Vec4f g_puzzle_node_directions[14];
extern int g_path_puzzle_adjacency[14][6];
extern CameraSystem g_camera_l03;
/* Both quaternions are read through the bare-symbol `la` macro (the adjacent lui/addiu
   pairs), which cc1 emits for an sda symbol. */
extern Vec4f g_puzzle_rotation_quat __attribute__((sda));
extern Vec4f g_puzzle_target_quat __attribute__((sda));

/* Works out the orientation the puzzle turns to: the turn that brings its current node onto
   the negated first row of the basis g_camera_basis_vectors_l03, then the roll about that row that
   brings to the front the neighbour chosen for this path length (once, the neighbour lying
   furthest along the basis's third row). Both turns are composed onto the orientation
   g_puzzle_rotation_quat into g_puzzle_target_quat; the matrix at +0xC0, turned for the tests, is rebuilt
   from g_puzzle_rotation_quat. */
void ComputePathPuzzleTurn(Moby *moby) {
    f32 matrix[12];
    Vec4f neg, v, axis, turn, test;
    PuzzlePath *path_state = moby->pvars;
    f32 angle = -1.0f;
    f32 best, x, y;
    int i, n;

    matrix_mul_vec3(&v, &g_puzzle_node_directions[path_state->current], moby->rot_rows);
    FastVecScale(&neg, g_camera_l03.matrix[0], angle);
    best = angle;
    FastVecCross(&axis, &v, &neg);
    axis.w = FastVecDot(&v, &neg);
    angle = fast_arc_tan(axis.w, FastVecLength(&axis)) * 0.5f;
    vec_scale_to_length(&axis, &axis, FastSin(angle));
    axis.w = FastCos(angle);
    quaternion_to_rotation_basis(&axis, matrix);
    multiply_matrix3x3(moby->rot_rows, matrix, moby->rot_rows);

    if (path_state->facing[path_state->length] == 255) {
        i = 0;
        do {
            n = g_path_puzzle_adjacency[path_state->current][i];
            if (n != -1) {
                matrix_mul_vec3(&test, &g_puzzle_node_directions[n], moby->rot_rows);
                x = FastVecDot(&test, g_camera_l03.matrix[2]);
                y = FastVecDot(&test, g_camera_l03.matrix[1]);
                if (x > best) {
                    fast_arc_tan(x, y);
                    best = x;
                    path_state->facing[path_state->length] = n;
                }
            }
        } while (++i < 6);
    }

    matrix_mul_vec3(&test, &g_puzzle_node_directions[path_state->facing[path_state->length]], moby->rot_rows);
    x = FastVecDot(&test, g_camera_l03.matrix[2]);
    y = FastVecDot(&test, g_camera_l03.matrix[1]);
    angle = fast_arc_tan(x, y) * 0.5f;
    vec_scale_to_length(&turn, &neg, FastSin(angle));
    turn.w = FastCos(angle);
    multiply_quaternions(&g_puzzle_target_quat, &g_puzzle_rotation_quat, &axis);
    multiply_quaternions(&g_puzzle_target_quat, &g_puzzle_target_quat, &turn);
    quaternion_to_rotation_basis(&g_puzzle_rotation_quat, moby->rot_rows);
}
