#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SwayUpdatePiecesVars {
    /* 0x00 */ u8 pad_00[0x80];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ s32 timer;
} SwayUpdatePiecesVars;

extern s32 func_002F3220(char *, float);
extern int fast_dec_word_timer(void *);
extern s32 func_003D77F8(char *);
extern s32 moby_is_state_two_no_children(char *);
extern s32 arena_start_announcer_message(char *, s32);
typedef int TI128 __attribute__((mode(TI)));
extern int g_frame_l02_counter __attribute__((sda));
extern float g_sway_angle_range[2] __attribute__((sda));
extern char *g_sway_piece_table __attribute__((sda));
extern int math_random_int_range(int, int);
extern float math_random_float_range(float, float);
extern float ApproachValue(float *, float, float);
extern void euler_rotation_basis(float *, float *);
extern void mat_multiply_rotation(char *, char *, float *);
extern s32 arena_register_spawned_enemy(char *, char *);
extern s32 g_group_max_index[] __attribute__((sda));
extern s32 g_group_max_index[] __attribute__((sda));
extern s16 moby_get_vars_counter(char *);
extern s32 moby_get_busy_flag(char *);

/* Runs func_L02_003F5430 first when bit 0 of D_L02_001B30C8 is set. The angle at +0x88 is stepped
   (func_002AA2E8, 0.05 degree) towards the target at +0x8C when func_00282948 reports the timer at
   +0x90 idle or just run out, and towards zero while it is still counting down. When the target lies
   between zero and the angle, the timer gets a random 30..90 and the target a random size with the
   opposite sign. The angle is then the third word of a vector func_002833F0 turns into a matrix,
   which multiplies the 64-byte records of D_L02_001B3B00 that the entries of the list at +0x40 name,
   for each bit set in the mask at +0x84. */
void sway_update_pieces_pal(Moby *moby) {
    SwayUpdatePiecesVars *state = moby->pvars;
    float matrix[12];
    float angle_copy[4];
    float angle_vec[4];
    s32 i;
    s16 *piece_index_ptr;

    if (g_frame_l02_counter & 1)
        sway_update_piece_mask(moby);
    if (fast_dec_word_timer((char *)state + 0x90) != 0) {
        ApproachValue(&state->unk_88, state->unk_8C, 0.0012566373f);
        if ((state->unk_88 >= state->unk_8C && state->unk_8C >= 0.0f) ||
            (state->unk_88 <= state->unk_8C && state->unk_8C <= 0.0f)) {
            state->timer = ((s32)(math_random_int_range(0x1E, 0x5A)) * 5 + 2) / 6;
            if (0.0f < state->unk_8C)
                state->unk_8C =
                    -(math_random_float_range(g_sway_angle_range[0], g_sway_angle_range[1]) * 0.0003490659f);
            else
                state->unk_8C =
                    math_random_float_range(g_sway_angle_range[0], g_sway_angle_range[1]) * 0.0003490659f;
        }
    } else {
        ApproachValue(&state->unk_88, 0.0f, 0.0012566373f);
    }
    *(TI128 *)angle_vec = 0;
    angle_vec[2] = state->unk_88;
    *(TI128 *)angle_copy = *(TI128 *)angle_vec;
    euler_rotation_basis(matrix, angle_copy);
    for (i = 0; i < state->unk_80; i++) {
        char *piece_record;
        s32 is_skipped;

        piece_index_ptr = (s16 *)((char *)state + 0x40 + i * 2);
        is_skipped = ((state->unk_84 >> i) & 1) == 0;
        if (is_skipped)
            continue;
        piece_record = g_sway_piece_table + *piece_index_ptr * 64;
        mat_multiply_rotation(piece_record, piece_record, matrix);
    }
}


