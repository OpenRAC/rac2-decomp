#include "common.h"
#include "structs/map_overlay.h"
#include "structs/ui.h"
#include "structs/gs_packet.h"
#include "globals/scene_playback_state.h"
#include "structs/level_chunks.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/ui.h"
#include "game/math.h"
#include "globals/tie_class_entry.h"
#include "structs/disc_table.h"

extern UiState *g_ui_l00 __attribute__((sda));

extern void hud_update_help_box_l00_kr(int);

extern void hud_update_subsystems_kr(int);

extern void hud_draw_kr(int);

extern int msg_box_init_short_kr(int a, int b, int c);

                    /* 64 bytes */

extern struct { int a, b, c; char *p; } level_map_menu_state;

/* Reads a word from a shared global; when it is non-zero, calls a one-argument helper with that word plus a fixed byte offset. */
void ui_update_help_box_l00_kr(void)
{
    UiState *ui = g_ui_l00;

    if (ui != 0)
        hud_update_help_box_l00_kr(&ui->hud);
}

/* Reads a word from a shared global; when it is non-zero, calls a one-argument helper with that word plus a fixed byte offset. */
void module_call_with_offset_kr(void)
{
    UiState *ui = g_ui_l00;

    if (ui != 0)
        hud_update_subsystems_kr(&ui->hud);
}

/* Reads a word from a shared global; when it is non-zero, calls a one-argument helper with that word plus a fixed byte offset. */
void ui_draw_hud_l00_kr(void)
{
    UiState *ui = g_ui_l00;

    if (ui != 0)
        hud_draw_kr(&ui->hud);
}

/* Reads a bound global word; when it is zero it returns its first argument, otherwise it calls a helper with that value plus a fixed base offset and both of its arguments. */
int ui_show_help_short_l00_kr(void *fallback, int extra)
{
    UiState *ui = g_ui_l00;

    if (ui == 0) return fallback;
    return msg_box_init_short_kr(&ui->hud, fallback, extra);
}
