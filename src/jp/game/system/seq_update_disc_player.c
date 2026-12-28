#include "common.h"
#include "structs/music.h"
#include "units.h"
#include "game/math.h"
#include "game/save.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "structs/pad.h"
#include "globals/disc_player_seq_state.h"
#include "structs/disc_table.h"
#include "game/system.h"

/* Rows registered by text_set_fading_layout, ten words each, and the number in use. */
typedef struct {
    int key, first, last, frame, w4, w5, kind, count, w8, delay;
} SeqRow;
typedef struct {
    SeqRow rows[32];
    int count;
} SeqTable;
extern SeqTable g_fading_text_layouts;

extern DiscPlayerSeqState g_fading_text_style;

extern DiscTable g_disc_table;

extern int g_screen_width __attribute__((sda));
extern float g_black_fade __attribute__((sda));
/* The level's state word, a per-level external (see data_advance_to_next_item_group in path_apply_move_step.c). */
extern int g_level_sequence_state __attribute__((sda));

/* Plays the disc player sequence: registers the row table, then streams each row's frames from disc and advances until the
   sequence ends. The Japanese release has one language, so all rows are fixed. */
void seq_update_disc_player_jp(void)
{
    int i;

    if (g_pad_state.pressed & PAD_R2) {
        if (g_level_sequence_state == 0) {
            g_fading_text_style.row = 1;
            g_level_sequence_state = 1;
        }
        game_mode_end(0, 0);
    }
    switch (g_fading_text_style.state) {
    case 0:
        if (g_music_state.read_state)
            break;
        i = 0;
        text_set_fading_layout(0x1CF4, 0x1CF5, 0x1D1E, 1, 40, 120, 1, 9, 32, 100, i++);
        text_set_fading_layout(0x1CF4, 0x1D1F, 0x1D41, 2, 40, 120, 1, 9, 32, 100, i++);
        text_set_fading_layout(0x1D42, 0x1D43, 0x1D43, 3, 100, 160, 0, 1, 54, 200, i++);
        text_set_fading_layout(0x1DBC, 0x1DBD, 0x1DBD, 4, 100, 160, 0, 1, 36, 200, i++);
        text_set_fading_layout(0x1D44, 0x1D46, 0x1D49, 5, 60, 120, 0, 5, 56, 300, i++);
        text_set_fading_layout(0x1D44, 0x1D5F, 0x1D63, 6, 60, 120, 0, 2, 130, 300, i++);
        text_set_fading_layout(0x1D44, 0x1D70, 0x1D74, 7, 60, 120, 0, 3, 100, 300, i++);
        text_set_fading_layout(0x1D4A, 0x1D4B, 0x1D4E, 8, 60, 120, 1, 9, 32, 100, i++);
        text_set_fading_layout(0x1D50, 0x1D51, 0x1D5D, 9, 60, 120, 1, 9, 32, 100, i++);
        text_set_fading_layout(0x1DED, 0x1DED, 0x1DED, 10, 200, 512, 0, 0, 36, 200, i++);
        text_set_fading_layout(0x1DBE, 0x1DBF, 0x1DCE, 11, 60, 120, 0, 3, 100, 200, i++);
        text_set_fading_layout(0x1DBE, 0x1D81, 0x1D86, 12, 60, 120, 0, 3, 100, 200, i++);
        text_set_fading_layout(0x1DCF, 0x1D46, 0x1D46, 13, 200, 512, 0, 1, 36, 200, i++);
        text_set_fading_layout(0x1DEB, 0x1DEE, 0x1DF5, 14, 60, 120, 0, 8, 36, 300, i++);
        text_set_fading_layout(0x1DD1, 0x1DD2, 0x1DE9, 15, 60, 120, 1, 8, 32, 100, i++);
        text_set_fading_layout(0x1DD1, 0x1DEA, 0x1DEA, 16, 60, 120, 0, 1, 128, 350, i++);
        text_set_fading_layout(0x1E04, 0x1E04, 0x1E04, 0, 200, 512, 0, 1, 128, 350, i++);
        g_fading_text_layouts.count = i;
        g_fading_text_style.frame = 0;
        g_fading_text_style.buffer_index = 0;
        g_fading_text_style.ready = 0;
        g_fading_text_style.row = -1;
        g_fading_text_style.subrow = -1;
        g_fading_text_style.timer = 90;
        g_fading_text_style.step = 10;
        g_fading_text_style.base = 310;
        g_fading_text_style.duration = (float)g_screen_width * 2.2f;
        g_fading_text_style.rate = 0.16129032f;
        g_fading_text_style.repeats = 5;
        g_fading_text_style.speed = 0.03f;
        g_fading_text_style.limit = 18;
        load_start_disc_read(g_fading_text_style.buffers[2], g_disc_table.slides_text.sector + g_disc_table.bonus_base,
                      g_disc_table.slides_text.size);
        g_fading_text_style.state = 1;
        break;
    case 1:
        if (g_music_state.read_state)
            break;
        if (fast_dec_word_timer(&g_fading_text_style.timer)) {
            load_relocate_data_table_offsets();
            g_fading_text_style.state = 2;
        }
        break;
    case 2: {
        if (g_fading_text_style.frame >= 20)
            g_fading_text_style.frame %= 20;
        load_start_disc_read(g_fading_text_style.buffers[g_fading_text_style.buffer_index],
                      g_disc_table.slides[g_fading_text_style.frame].sector + g_disc_table.bonus_base,
                      g_disc_table.slides[g_fading_text_style.frame].size);
        g_fading_text_style.state = 3;
        break;
    }
    case 3: {
        if (g_music_state.read_state)
            break;
        g_fading_text_style.ready = 1;
        g_fading_text_style.buffer_index ^= 1;
        if (data_advance_to_next_item_group()) {
            g_fading_text_style.state = 4;
            switch (g_fading_text_layouts.rows[g_fading_text_style.row].kind) {
            case 0:
                g_fading_text_style.timer = g_fading_text_layouts.rows[g_fading_text_style.row].delay;
                break;
            case 1:
            case 2:
                g_fading_text_style.timer = g_fading_text_style.base + g_fading_text_style.step * (g_fading_text_layouts.rows[g_fading_text_style.row].count - 1);
                break;
            }
        } else {
            g_fading_text_style.state = 5;
        }
        break;
    }
    case 4: {
        ApproachValue(&g_black_fade, 0.0f, PER_SEC(4));
        if (data_query_shared_block()) {
            g_fading_text_style.state = 2;
            g_fading_text_style.frame = g_fading_text_layouts.rows[g_fading_text_style.row].frame;
        }
        break;
    }
    case 5:
        game_mode_end(0, 0);
        break;
    }
    UpdateSoundVoices();
}
