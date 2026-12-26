#include "common.h"
#include "units.h"
#include "game/math.h"
#include "game/save.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "structs/pad.h"
#include "globals/disc_player_seq_state.h"
#include "structs/disc_table.h"
/* seq_update_disc_player is kept apart from path_apply_move_step.c because it calls data_query_shared_block, which that
   unit defines but which only the boot program places: in the levels the call goes to each
   level's own copy, so it has to stay an external reference here. */

/* Rows registered by table_set_slot_values, ten words each, and the number in use. */
typedef struct {
    int key, first, last, frame, w4, w5, kind, count, w8, delay;
} SeqRow;
typedef struct {
    SeqRow rows[32];
    int count;
} SeqTable;
extern SeqTable g_disc_player_seq_table;

extern DiscPlayerSeqState g_disc_player_seq_state;

extern DiscTable g_disc_table;

extern short g_sequence_active_flag;
extern int g_screen_width __attribute__((sda));
extern float g_screen_fade __attribute__((sda));
/* The level's state word, a per-level external (see data_advance_to_next_item_group in path_apply_move_step.c). */
extern int g_level_sequence_state __attribute__((sda));
extern void table_set_slot_values(int, int, int, int, int, int, int, int, int, int, unsigned);
extern void load_relocate_data_table_offsets(void);
extern int data_advance_to_next_item_group(void);
extern int data_query_shared_block(void);

/* Runs the disc-streamed picture sequence: loads rows and frames from disc step by step and times each one. */
void seq_update_disc_player(void)
{
    if (g_pad_state.pressed & PAD_R2) {
        if (g_level_sequence_state == 0) {
            g_disc_player_seq_state.row = 1;
            g_level_sequence_state = 1;
        }
        game_mode_end(0, 0);
    }
    switch (g_disc_player_seq_state.state) {
    case 0:
        if (g_sequence_active_flag)
            break;
        table_set_slot_values(0x33C0, 0x33C1, 0x33EA, 1, 40, 120, 1, 9, 32, 100, 0);
        table_set_slot_values(0x33C0, 0x33EB, 0x340D, 2, 40, 120, 1, 9, 32, 100, 1);
        table_set_slot_values(0x340E, 0x340F, 0x340F, 3, 100, 160, 0, 1, 54, 200, 2);
        table_set_slot_values(0x3488, 0x3489, 0x3489, 4, 100, 160, 0, 1, 36, 200, 3);
        table_set_slot_values(0x3410, 0x3412, 0x341E, 5, 40, 120, 0, 5, 56, 300, 4);
        table_set_slot_values(0x3410, 0x3420, 0x3422, 6, 40, 120, 0, 5, 56, 300, 5);
        table_set_slot_values(0x3410, 0x3424, 0x3426, 7, 40, 120, 0, 5, 56, 300, 6);
        table_set_slot_values(0x3410, 0x342D, 0x342E, 8, 40, 120, 0, 5, 56, 300, 7);
        table_set_slot_values(0x342F, 0x3430, 0x3453, 9, 60, 120, 1, 9, 32, 100, 8);
        table_set_slot_values(0x34B9, 0x34B9, 0x34B9, 10, 200, 512, 0, 0, 36, 200, 9);
        table_set_slot_values(0x348A, 0x348B, 0x348C, 11, 60, 120, 0, 2, 130, 200, 10);
        table_set_slot_values(0x348A, 0x348D, 0x348D, 12, 60, 120, 0, 1, 260, 200, 11);
        table_set_slot_values(0x348A, 0x348E, 0x348F, 13, 60, 120, 0, 2, 130, 200, 12);
        table_set_slot_values(0x348A, 0x3490, 0x3493, 14, 60, 120, 0, 2, 130, 200, 13);
        table_set_slot_values(0x348A, 0x3494, 0x3494, 15, 60, 120, 0, 3, 100, 200, 14);
        table_set_slot_values(0x348A, 0x3495, 0x349A, 16, 60, 120, 0, 2, 130, 200, 15);
        table_set_slot_values(0x349B, 0x3412, 0x3412, 17, 200, 512, 0, 1, 36, 200, 16);
        table_set_slot_values(0x34B7, 0x3412, 0x3412, 0, 80, 512, 0, 1, 36, 550, 17);
        table_set_slot_values(0x349D, 0x349E, 0x34B5, 18, 60, 120, 1, 8, 32, 100, 18);
        table_set_slot_values(0x349D, 0x34B6, 0x34B6, 19, 60, 120, 0, 1, 128, 350, 19);
        table_set_slot_values(0x34D0, 0x34D0, 0x34D0, 0, 200, 512, 0, 1, 128, 350, 20);
        g_disc_player_seq_table.count = 21;
        g_disc_player_seq_state.frame = 0;
        g_disc_player_seq_state.buffer_index = 0;
        g_disc_player_seq_state.ready = 0;
        g_disc_player_seq_state.row = -1;
        g_disc_player_seq_state.subrow = -1;
        g_disc_player_seq_state.timer = 90;
        g_disc_player_seq_state.step = 10;
        g_disc_player_seq_state.base = 310;
        g_disc_player_seq_state.duration = (float)g_screen_width * 2.2f;
        g_disc_player_seq_state.rate = 0.16129032f;
        g_disc_player_seq_state.repeats = 5;
        g_disc_player_seq_state.speed = 0.03f;
        g_disc_player_seq_state.limit = 18;
        load_start_disc_read(g_disc_player_seq_state.buffers[2], g_disc_table.slides_text.sector + g_disc_table.bonus_base,
                      g_disc_table.slides_text.size);
        g_disc_player_seq_state.state = 1;
        break;
    case 1:
        if (g_sequence_active_flag)
            break;
        if (fast_dec_word_timer(&g_disc_player_seq_state.timer)) {
            load_relocate_data_table_offsets();
            g_disc_player_seq_state.state = 2;
        }
        break;
    case 2: {
        if (g_disc_player_seq_state.frame >= 20)
            g_disc_player_seq_state.frame %= 20;
        load_start_disc_read(g_disc_player_seq_state.buffers[g_disc_player_seq_state.buffer_index],
                      g_disc_table.slides[g_disc_player_seq_state.frame].sector + g_disc_table.bonus_base,
                      g_disc_table.slides[g_disc_player_seq_state.frame].size);
        g_disc_player_seq_state.state = 3;
        break;
    }
    case 3: {
        if (g_sequence_active_flag)
            break;
        g_disc_player_seq_state.ready = 1;
        g_disc_player_seq_state.buffer_index ^= 1;
        if (data_advance_to_next_item_group()) {
            g_disc_player_seq_state.state = 4;
            switch (g_disc_player_seq_table.rows[g_disc_player_seq_state.row].kind) {
            case 0:
                g_disc_player_seq_state.timer = g_disc_player_seq_table.rows[g_disc_player_seq_state.row].delay;
                break;
            case 1:
            case 2:
                g_disc_player_seq_state.timer = g_disc_player_seq_state.base + g_disc_player_seq_state.step * (g_disc_player_seq_table.rows[g_disc_player_seq_state.row].count - 1);
                break;
            }
        } else {
            g_disc_player_seq_state.state = 5;
        }
        break;
    }
    case 4: {
        ApproachValue(&g_screen_fade, 0.0f, PER_SEC(4));
        if (data_query_shared_block()) {
            g_disc_player_seq_state.state = 2;
            g_disc_player_seq_state.frame = g_disc_player_seq_table.rows[g_disc_player_seq_state.row].frame;
        }
        break;
    }
    case 5:
        game_mode_end(0, 0);
        break;
    }
    UpdateSoundVoices();
}
