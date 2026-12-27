#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "pvars/camera_point_actor.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"

extern int g_level_frame_count_l02 __attribute__((sda));
extern float g_sway_angle_range[2] __attribute__((sda));
extern char *g_sway_piece_table __attribute__((sda));
extern void mat_multiply_rotation(char *, char *, float *);
extern s32 g_moby_group_count_l02[] __attribute__((sda));
extern s32 g_moby_group_count_l02[] __attribute__((sda));

/* Runs sway_update_piece_mask first when bit 0 of g_level_frame_count_l02 is set. The angle at +0x88 is stepped
   (ApproachValue, 0.05 degree) towards the target at +0x8C when fast_dec_word_timer reports the timer at
   +0x90 idle or just run out, and towards zero while it is still counting down. When the target lies
   between zero and the angle, the timer gets a random 30..90 and the target a random size with the
   opposite sign. The angle is then the third word of a vector euler_rotation_basis turns into a matrix,
   which multiplies the 64-byte records of g_sway_piece_table that the entries of the list at +0x40 name,
   for each bit set in the mask at +0x84. */
void sway_update_pieces_pal(Moby *actor) {
    CameraPointActorVars *state = actor->pvars;
    float matrix[12];
    float rotation[4];
    float angles[4];
    s32 i;
    s16 *idCursor;

    if (g_level_frame_count_l02 & 1)
        sway_update_piece_mask(actor);
    if (fast_dec_word_timer(&state->timer) != 0) {
        ApproachValue(&state->turn, state->turn_limit, PAL_ACCEL(DEG_PER_SEC(3)));
        if ((state->turn >= state->turn_limit && state->turn_limit >= 0.0f) ||
            (state->turn <= state->turn_limit && state->turn_limit <= 0.0f)) {
            state->timer = PAL_FRAMES(math_random_int_range(0x1E, 0x5A));
            if (0.0f < state->turn_limit)
                state->turn_limit =
                    -(math_random_float_range(g_sway_angle_range[0], g_sway_angle_range[1]) * PAL_SPEED(DEG_PER_SEC(1)));
            else
                state->turn_limit =
                    math_random_float_range(g_sway_angle_range[0], g_sway_angle_range[1]) * PAL_SPEED(DEG_PER_SEC(1));
        }
    } else {
        ApproachValue(&state->turn, 0.0f, PAL_ACCEL(DEG_PER_SEC(3)));
    }
    *(VecQuad *)angles = 0;
    angles[2] = state->turn;
    vec_copy(rotation, angles);
    euler_rotation_basis(matrix, rotation);
    for (i = 0; i < state->frames; i++) {
        char *piece;
        s32 skip;

        idCursor = (s16 *)((char *)state + 0x40 + i * 2);
        skip = (((s32)state->skipped_points >> i) & 1) == 0;
        if (skip)
            continue;
        piece = g_sway_piece_table + *idCursor * 64;
        mat_multiply_rotation(piece, piece, matrix);
    }
}
