#include "common.h"
#include "structs/music.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/math.h"
#include "game/save.h"
#include "game/gameplay.h"
#include "structs/pad.h"
#include "globals/disc_player_seq_state.h"
#include "structs/disc_table.h"

/* seq_update_disc_player_pal, the PAL copy of seq_update_disc_player (src/game/system/seq_update_disc_player.c): the same C, where case 0
   registers its rows with a running slot n, part of them chosen by the language byte, and the
   timings are scaled to 50 Hz. Each row's frame is n + 1 and its slot n: this compiler evaluates
   the arguments left to right, so the trailing n++ is read after n + 1. */

/* Rows registered by table_set_slot_values_pal, ten words each, and the number in use. */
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

extern unsigned char g_pal_region_mode MACRO_ADDR;
extern int g_screen_width __attribute__((sda));
extern float g_black_fade __attribute__((sda));
/* The level's state word, a per-level external (see data_advance_to_next_item_group in path_apply_move_step.c). */
extern int g_level_sequence_state __attribute__((sda));
extern void table_set_slot_values_pal(int, int, int, int, int, int, int, int, int, int, unsigned);
extern void load_relocate_data_table_offsets(void);
extern int data_advance_to_next_item_group(void);
extern int data_query_shared_block(void);
extern s32 UpdateSoundVoices_pal(void);

void seq_update_disc_player_pal(void)
{
    int row_count;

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
        row_count = 0;
        table_set_slot_values_pal(0x1CF4, 0x1CF5, 0x1D1E, row_count + 1, 40, 120, 1, 9, 32, 100, row_count++);
        table_set_slot_values_pal(0x1CF4, 0x1D1F, 0x1D41, row_count + 1, 40, 120, 1, 9, 32, 100, row_count++);
        table_set_slot_values_pal(0x1D42, 0x1D43, 0x1D43, row_count + 1, 100, 160, 0, 1, 54, 200, row_count++);
        table_set_slot_values_pal(0x1DBC, 0x1DBD, 0x1DBD, row_count + 1, 100, 160, 0, 1, 36, 200, row_count++);
        table_set_slot_values_pal(0x1D8C, 0x1D8D, 0x1D93, row_count + 1, 40, 120, 0, 4, 75, 300, row_count++);
        table_set_slot_values_pal(0x1D8C, 0x1D9E, 0x1DA6, row_count + 1, 40, 120, 0, 4, 75, 300, row_count++);
        table_set_slot_values_pal(0x1D8C, 0x1DA7, 0x1DAB, row_count + 1, 40, 120, 0, 3, 100, 300, row_count++);
        table_set_slot_values_pal(0x1D94, 0x1D95, 0x1D9D, row_count + 1, 60, 120, 1, 9, 32, 100, row_count++);
        table_set_slot_values_pal(0x1DED, 0x1DED, 0x1DED, row_count + 1, 200, 512, 0, 0, 36, 200, row_count++);
        switch (g_pal_region_mode) {
        case 0:
        case 1:
            table_set_slot_values_pal(0x1DBE, 0x1DBF, 0x1DC0, row_count + 1, 60, 120, 0, 2, 130, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC1, 0x1DC1, row_count + 1, 60, 120, 0, 1, 260, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC2, 0x1DC3, row_count + 1, 60, 120, 0, 2, 130, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC4, 0x1DC7, row_count + 1, 60, 120, 0, 2, 130, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC8, 0x1DC8, row_count + 1, 60, 120, 0, 3, 100, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC9, 0x1DCE, row_count + 1, 60, 120, 0, 2, 130, 200, row_count++);
            break;
        case 2:
            table_set_slot_values_pal(0x1DBE, 0x1DBF, 0x1DC0, row_count + 1, 60, 120, 0, 1, 260, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC1, 0x1DC1, row_count + 1, 60, 120, 0, 1, 260, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC2, 0x1DC2, row_count + 1, 60, 120, 0, 1, 260, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC3, 0x1DC4, row_count + 1, 60, 120, 0, 2, 130, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC5, 0x1DC5, row_count + 1, 60, 120, 0, 1, 260, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC6, 0x1DC7, row_count + 1, 60, 120, 0, 2, 130, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC8, 0x1DC8, row_count + 1, 60, 120, 0, 3, 100, 200, row_count++);
            break;
        case 3:
            table_set_slot_values_pal(0x1DBE, 0x1DBF, 0x1DC0, row_count + 1, 60, 120, 0, 2, 130, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC1, 0x1DC1, row_count + 1, 60, 120, 0, 1, 260, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC2, 0x1DC3, row_count + 1, 60, 120, 0, 2, 130, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC4, 0x1DC7, row_count + 1, 60, 120, 0, 2, 130, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC8, 0x1DC8, row_count + 1, 60, 120, 0, 3, 100, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC9, 0x1DCD, row_count + 1, 60, 120, 0, 2, 130, 200, row_count++);
            break;
        case 4:
            table_set_slot_values_pal(0x1DBE, 0x1DBF, 0x1DC0, row_count + 1, 60, 120, 0, 2, 130, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC1, 0x1DC1, row_count + 1, 60, 120, 0, 1, 260, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC2, 0x1DC3, row_count + 1, 60, 120, 0, 2, 130, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC4, 0x1DC5, row_count + 1, 60, 120, 0, 2, 130, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC6, 0x1DC8, row_count + 1, 60, 120, 0, 1, 260, 200, row_count++);
            break;
        case 5:
            table_set_slot_values_pal(0x1DBE, 0x1DBF, 0x1DC0, row_count + 1, 60, 120, 0, 2, 130, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC1, 0x1DC1, row_count + 1, 60, 120, 0, 1, 260, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC2, 0x1DC3, row_count + 1, 60, 120, 0, 2, 130, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC4, 0x1DC7, row_count + 1, 60, 120, 0, 2, 130, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DC8, 0x1DC9, row_count + 1, 60, 120, 0, 2, 130, 200, row_count++);
            table_set_slot_values_pal(0x1DBE, 0x1DCA, 0x1DCA, row_count + 1, 60, 120, 0, 1, 260, 200, row_count++);
            break;
        }
        table_set_slot_values_pal(0x1DCF, 0x1D46, 0x1D46, row_count + 1, 200, 512, 0, 1, 36, 200, row_count++);
        table_set_slot_values_pal(0x1DAC, 0x1DAD, 0x1DAF, row_count + 1, 60, 120, 0, 3, 36, 550, row_count++);
        table_set_slot_values_pal(0x1DD1, 0x1DD2, 0x1DE9, row_count + 1, 60, 120, 1, 8, 32, 100, row_count++);
        table_set_slot_values_pal(0x1DD1, 0x1DEA, 0x1DEA, row_count + 1, 60, 120, 0, 1, 128, 350, row_count++);
        table_set_slot_values_pal(0x1E04, 0x1E04, 0x1E04, 0, 200, 512, 0, 1, 128, 350, row_count++);
        g_fading_text_layouts.count = row_count;
        g_fading_text_style.frame = 0;
        g_fading_text_style.buffer_index = 0;
        g_fading_text_style.ready = 0;
        g_fading_text_style.row = -1;
        g_fading_text_style.subrow = -1;
        g_fading_text_style.timer = 75;
        g_fading_text_style.step = 8;
        g_fading_text_style.base = 258;
        g_fading_text_style.duration = (float)g_screen_width * PAL_SPEED(2.2f);
        g_fading_text_style.rate = 0.19379845f;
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
        ApproachValue(&g_black_fade, 0.0f, PAL_SPEED(PER_SEC(4)));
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
    UpdateSoundVoices_pal();
}

typedef struct SlotValueRecord {
    int v[10];
} SlotValueRecord;
extern SlotValueRecord g_fading_text_layouts_l04[];

/* Store ten integer arguments in the indexed record when the unsigned index is below 32; otherwise leave the table unchanged. */
void table_set_slot_values_pal(int key, int first, int last, int frame, int w4, int w5,
                                      int kind, int count, int w8, int delay, unsigned slot)
{
    if (slot >= 32)
        return;
    g_fading_text_layouts_l04[slot].v[0] = key;
    g_fading_text_layouts_l04[slot].v[1] = first;
    g_fading_text_layouts_l04[slot].v[2] = last;
    g_fading_text_layouts_l04[slot].v[3] = frame;
    g_fading_text_layouts_l04[slot].v[4] = w4;
    g_fading_text_layouts_l04[slot].v[5] = w5;
    g_fading_text_layouts_l04[slot].v[6] = kind;
    g_fading_text_layouts_l04[slot].v[7] = count;
    g_fading_text_layouts_l04[slot].v[8] = w8;
    g_fading_text_layouts_l04[slot].v[9] = PAL_FRAMES(delay);
}
