#include "common.h"
#include "units.h"
#include "game/math.h"
#include "game/save.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "structs/pad.h"
#include "globals/disc_player_seq_state.h"
#include "structs/disc_table.h"

/* seq_update_disc_player_us2, the USA v2.00 copy of seq_update_disc_player: the same C, with the row table's text
   ids moved and the middle rows chosen by language (g_currentLanguage, g_language). The arms
   register different numbers of rows, so a running counter indexes them, and the rows after the
   arms take their frame numbers from it. */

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
extern unsigned char g_language __attribute__((sda));
extern int g_screen_width __attribute__((sda));
extern float g_screen_fade __attribute__((sda));
/* The level's state word, a per-level external (see data_advance_to_next_item_group in path_apply_move_step.c). */
extern int g_level_sequence_state __attribute__((sda));
extern void table_set_slot_values(int, int, int, int, int, int, int, int, int, int, unsigned);
extern void load_relocate_data_table_offsets(void);
extern int data_advance_to_next_item_group(void);
extern int data_query_shared_block(void);

/* Plays the disc player sequence: registers the row table, then streams each row's frames from disc and advances until the sequence ends (USA v2.00: text ids moved, rows chosen by language). */
void seq_update_disc_player_us2(void)
{
    int i;
    int frame;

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
        /* The running index `i` numbers the rows; most rows' frame (the fourth argument) is the
           next index, which after the language arms depends on the arm taken. */
        i = 0;
        table_set_slot_values(0x3478, 0x3479, 0x34A2, 1, 40, 120, 1, 9, 32, 100, i++);
        table_set_slot_values(0x3478, 0x34A3, 0x34C5, 2, 40, 120, 1, 9, 32, 100, i++);
        table_set_slot_values(0x34C6, 0x34C7, 0x34C7, 3, 100, 160, 0, 1, 54, 200, i++);
        table_set_slot_values(0x3540, 0x3541, 0x3541, 4, 100, 160, 0, 1, 36, 200, i++);
        table_set_slot_values(0x34C8, 0x34CA, 0x34D6, 5, 40, 120, 0, 5, 56, 300, i++);
        table_set_slot_values(0x34C8, 0x34D8, 0x34DA, 6, 40, 120, 0, 5, 56, 300, i++);
        table_set_slot_values(0x34C8, 0x34DC, 0x34DE, 7, 40, 120, 0, 5, 56, 300, i++);
        table_set_slot_values(0x34C8, 0x34E5, 0x34E6, 8, 40, 120, 0, 5, 56, 300, i++);
        table_set_slot_values(0x34E7, 0x34E8, 0x350B, 9, 60, 120, 1, 9, 32, 100, i++);
        table_set_slot_values(0x3571, 0x3571, 0x3571, 10, 200, 512, 0, 0, 36, 200, i++);
        switch (g_language) {
        case 0:
        case 1:
            table_set_slot_values(0x3542, 0x3543, 0x3544, 11, 60, 120, 0, 2, 130, 200, i++);
            table_set_slot_values(0x3542, 0x3545, 0x3545, 12, 60, 120, 0, 1, 260, 200, i++);
            table_set_slot_values(0x3542, 0x3546, 0x3547, 13, 60, 120, 0, 2, 130, 200, i++);
            table_set_slot_values(0x3542, 0x3548, 0x354B, 14, 60, 120, 0, 2, 130, 200, i++);
            table_set_slot_values(0x3542, 0x354C, 0x354C, 15, 60, 120, 0, 3, 100, 200, i++);
            table_set_slot_values(0x3542, 0x354D, 0x3552, 16, 60, 120, 0, 2, 130, 200, i++);
            break;
        case 2:
            table_set_slot_values(0x3542, 0x3543, 0x3544, 11, 60, 120, 0, 1, 260, 200, i++);
            table_set_slot_values(0x3542, 0x3545, 0x3545, 12, 60, 120, 0, 1, 260, 200, i++);
            table_set_slot_values(0x3542, 0x3546, 0x3546, 13, 60, 120, 0, 1, 260, 200, i++);
            table_set_slot_values(0x3542, 0x3547, 0x3548, 14, 60, 120, 0, 2, 130, 200, i++);
            table_set_slot_values(0x3542, 0x3549, 0x3549, 15, 60, 120, 0, 1, 260, 200, i++);
            table_set_slot_values(0x3542, 0x354A, 0x354B, 16, 60, 120, 0, 2, 130, 200, i++);
            table_set_slot_values(0x3542, 0x354C, 0x354C, 17, 60, 120, 0, 3, 100, 200, i++);
            break;
        case 3:
            table_set_slot_values(0x3542, 0x3543, 0x3544, 11, 60, 120, 0, 2, 130, 200, i++);
            table_set_slot_values(0x3542, 0x3545, 0x3545, 12, 60, 120, 0, 1, 260, 200, i++);
            table_set_slot_values(0x3542, 0x3546, 0x3547, 13, 60, 120, 0, 2, 130, 200, i++);
            table_set_slot_values(0x3542, 0x3548, 0x354B, 14, 60, 120, 0, 2, 130, 200, i++);
            table_set_slot_values(0x3542, 0x354C, 0x354C, 15, 60, 120, 0, 3, 100, 200, i++);
            table_set_slot_values(0x3542, 0x354D, 0x3551, 16, 60, 120, 0, 2, 130, 200, i++);
            break;
        case 4:
            table_set_slot_values(0x3542, 0x3543, 0x3544, 11, 60, 120, 0, 2, 130, 200, i++);
            table_set_slot_values(0x3542, 0x3545, 0x3545, 12, 60, 120, 0, 1, 260, 200, i++);
            table_set_slot_values(0x3542, 0x3546, 0x3547, 13, 60, 120, 0, 2, 130, 200, i++);
            table_set_slot_values(0x3542, 0x3548, 0x3549, 14, 60, 120, 0, 2, 130, 200, i++);
            table_set_slot_values(0x3542, 0x354A, 0x354C, 15, 60, 120, 0, 1, 260, 200, i++);
            break;
        case 5:
            table_set_slot_values(0x3542, 0x3543, 0x3544, 11, 60, 120, 0, 2, 130, 200, i++);
            table_set_slot_values(0x3542, 0x3545, 0x3545, 12, 60, 120, 0, 1, 260, 200, i++);
            table_set_slot_values(0x3542, 0x3546, 0x3547, 13, 60, 120, 0, 2, 130, 200, i++);
            table_set_slot_values(0x3542, 0x3548, 0x354B, 14, 60, 120, 0, 2, 130, 200, i++);
            table_set_slot_values(0x3542, 0x354C, 0x354D, 15, 60, 120, 0, 2, 130, 200, i++);
            table_set_slot_values(0x3542, 0x354E, 0x354E, 16, 60, 120, 0, 1, 260, 200, i++);
            break;
        }
        frame = i + 1;
        table_set_slot_values(0x3553, 0x34CA, 0x34CA, frame, 200, 512, 0, 1, 36, 200, i++);
        frame = i + 1;
        table_set_slot_values(0x356F, 0x34CA, 0x34CA, frame, 80, 512, 0, 1, 36, 550, i++);
        frame = i + 1;
        table_set_slot_values(0x3555, 0x3556, 0x356D, frame, 60, 120, 1, 8, 32, 100, i++);
        frame = i + 1;
        table_set_slot_values(0x3555, 0x356E, 0x356E, frame, 60, 120, 0, 1, 128, 350, i++);
        table_set_slot_values(0x3588, 0x3588, 0x3588, 0, 200, 512, 0, 1, 128, 350, i++);
        g_disc_player_seq_table.count = i;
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
