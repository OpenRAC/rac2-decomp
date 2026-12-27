#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"

extern int g_pause_block_counter __attribute__((sda));

/* Store the observed raw 32-bit input in the GP-relative cell.
   The original owner and semantic value remain unknown. */
extern unsigned int g_pad_raw_input_value;

extern int g_frame_countdown_value __attribute__((sda));

extern int g_game_mode_delay;

/* Tells whether the counter is above zero. */
int level_is_counter_positive(void)
{
    return g_pause_block_counter > 0;
}

/* Stores a raw input value. */
void pad_set_raw_input_value(unsigned int value)
{
    g_pad_raw_input_value = value;
}

/* Counts a timer down by one and keeps it from going below zero. */
void level_decrement_counter_clamped(void)
{
    int value = (int)((unsigned int)g_frame_countdown_value - 1);
    g_frame_countdown_value = value;
    if (value < 0)
        g_frame_countdown_value = 0;
}

/* Waits so many frames before a requested game mode starts. */
void level_set_game_mode_delay(int value)
{
    g_game_mode_delay = value;
}

extern int g_current_game_mode_l00;
extern int g_previous_game_mode_l00;
extern int g_requested_game_mode_l00;
extern int g_game_mode_stack_depth_l00 __attribute__((sda));
extern int g_requested_mode_done_flag_l00 __attribute__((sda));

/* records the raw input in the absolute state block, parks a -2 marker beside it
   and clears the two small-data cells that follow.  The two identical stores are
   written in the order this cc1 emits them (it swaps them otherwise). */
/* Resets the input state with a new value. */
void pad_reset_input_state(int value)
{
    g_current_game_mode_l00 = value;
    g_requested_game_mode_l00 = -2;
    g_previous_game_mode_l00 = value;
    g_game_mode_stack_depth_l00 = 0;
    g_requested_mode_done_flag_l00 = 0;
}

/* The record at 0x88 of the second argument decides: arm it with the four
   sub-addresses and light bit 0x40 on the record's 0x94 word when it takes. */

typedef struct {
    /* 0x00 */ u8 pad_00[0x88];
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u8 pad_8C[0x8];
    /* 0x94 */ s32 unk_94;
} MobyStartAttachmentRecord;

/* Starts the attachment on the object when it has one, and marks it as started. */
void moby_start_attachment(Moby *object, char *owner)
{
    MobyStartAttachmentRecord *record = owner;

    if (record->unk_88 != 0) {
        if (moby_transform_point_and_rotation_by_parent(object, record->unk_88, object->position, object->rot,
                                object->position, object->rot) != 0)
            record->unk_94 = record->unk_94 | 0x40;
    }
}
