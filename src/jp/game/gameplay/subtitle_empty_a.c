#include "common.h"
#include "enums/game_mode.h"
#include "structs/menu.h"
#include "structs/ui.h"
#include "structs/music.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"
#include "game/text.h"
#include "game/gameplay.h"
#include "game/save.h"
#include "structs/usage_stat.h"
#include "globals/subtitle_state.h"
#include "globals/subtitle_entry.h"
#include "globals/voice_line_request.h"
#include "structs/disc_table.h"
#include "globals/player_bolts.h"
#include "structs/hud.h"
#include "structs/bolt_counter.h"

extern CounterState g_bolt_counter_state __attribute__((sda));
extern int g_current_game_mode[] __attribute__((sda));
extern PlayerBolts g_player_bolts __attribute__((sda));
extern int level_has_value_pair_jp(void);
extern void ui_set_bolt_counter(void *);
extern void hud_reset_bolt_counter_display(void);

/* Moves the shown bolt count (g_player_bolts is the real one) to the real count: a change opens a
 * transition row, 60 frames without a further change commit it, and the pending amount is then
 * applied over 15 frames. */
void UpdateBoltCounter_jp(void)
{
    CounterRow *row;
    int index;
    int falling;
    int previous;
    int delta;

    if (level_has_value_pair_jp())
        return;
    ui_set_bolt_counter(&g_bolt_counter_state.shown);
    if (g_current_game_mode[0] == GAME_MODE_VENDOR && g_player_bolts.bolts < g_bolt_counter_state.shown) {
        hud_reset_bolt_counter_display();
    } else {
        falling = g_bolt_counter_state.falling;
        if (!falling && g_bolt_counter_state.active == -1 && g_player_bolts.bolts < g_bolt_counter_state.shown) {
            index = g_bolt_counter_state.rows[0].state != 0;
            row = &g_bolt_counter_state.rows[index];
            falling = 1;
            row->state = falling;
            row->timer = 0;
            row->age = 0;
            row->value = g_bolt_counter_state.shown - g_player_bolts.bolts;
            g_bolt_counter_state.active = index;
            g_bolt_counter_state.falling = falling;
        } else if (!falling && g_bolt_counter_state.active == -1 && g_bolt_counter_state.shown + g_bolt_counter_state.pending < g_player_bolts.bolts) {
            index = g_bolt_counter_state.rows[0].state != 0;
            row = &g_bolt_counter_state.rows[index];
            row->state = 1;
            row->timer = 0;
            row->age = 0;
            row->value = 0;
            g_bolt_counter_state.active = index;
            g_bolt_counter_state.falling = 0;
        }
    }
    index = g_bolt_counter_state.active;
    if (index != -1) {
        row = &g_bolt_counter_state.rows[index];
        if (row->state != 3) {
            previous = row->value;
            if (previous >= 0) {
                row->value = g_player_bolts.bolts - g_bolt_counter_state.shown + g_bolt_counter_state.pending;
                if (row->value != previous)
                    row->timer = 0;
            }
            row->timer++;
            row->age++;
            if (row->timer > 60) {
                g_bolt_counter_state.pending = row->value;
                g_bolt_counter_state.base = g_bolt_counter_state.shown;
                row->timer = -1;
                row->state = 3;
            }
        }
    }
    if (index != -1 || g_bolt_counter_state.rows[0].state == 3 || g_bolt_counter_state.rows[1].state == 3)
        hud_show_bolts_for(180);
    for (index = 0; index < 2; index++) {
        row = &g_bolt_counter_state.rows[index];
        switch (row->state) {
        case 1:
            if (row->age >= 15)
                row->state = 2;
            break;
        case 3:
            row->timer++;
            delta = (int)((float)g_bolt_counter_state.pending * 0.071428575f);
            g_bolt_counter_state.shown += delta;
            row->value -= delta;
            if (g_bolt_counter_state.falling ? row->value > 0 : row->value < 0)
                row->value = 0;
            if (row->timer >= 15) {
                if (g_bolt_counter_state.shown != g_bolt_counter_state.base + g_bolt_counter_state.pending)
                    g_bolt_counter_state.shown = g_bolt_counter_state.base + g_bolt_counter_state.pending;
                g_bolt_counter_state.pending = 0;
                g_bolt_counter_state.active = -1;
                row->state = 0;
                g_bolt_counter_state.falling = 0;
            }
            break;
        }
    }
}

/* The display mode word beside the HUD scale. */
extern int g_hud_mode __attribute__((sda));

/* A HUD coordinate scaled for the display and rounded to a whole pixel; the display-mode test
   has no effect on the result (as hud_draw_timer_a). */
static __inline__ int hud_coord(float value, float scale, float half, int active)
{
    float scaled = value * scale + half;
    int result = (int)scaled;

    if (result != 0 && g_hud_mode == active)
        scaled = 1.0f;
    return result;
}

extern int g_hud_address __attribute__((section(".sdata")));
