#include "common.h"
#include "structs/gs.h"
#include "structs/hero.h"
#include "enums/game_mode.h"
#include "structs/music.h"
#include "structs/memcard.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/render.h"
#include "structs/menu.h"
#include "structs/map_overlay.h"
#include "globals/page_preview.h"
#include "globals/is_pal_video.h"
#include "globals/lock_update_pause_menu_state.h"
#include "structs/disc_table.h"
#include "structs/text_window.h"
#include "structs/ui/menu_picture_draw.h"

extern void text_draw_window_small_kr(void *layout, u64 style, void *text, int length);

/* A menu page: the page the back button opens and the menu taking input. */

extern MenuSystem g_menu_system;

/* rac1-decomp src/game/pause.c: func_0021EDD8 */
/* The select sits in a `static inline short` helper so that it stays a
   branch: jump.c turns an if into movz/movn only when its arm sets a
   full register, and the inline's short return value is a subreg. */

extern DisplayBuffers g_screen_adjust_offsets;

extern unsigned char g_item_owned_flags[];
extern unsigned char g_game_flag_table[];
extern void SetupGifPaging(int);
extern unsigned long long load_texture_file(int);

/* Draws the menu panel. Modes 0 and 1 print message 0x2E00 (or the menu's override) centred
   in the panel, as a black shadow and then in colour one pixel up and left, and return 2
   (1 when the panel's 0x100 flag is clear). Other modes draw the chosen texture and return 16,
   or 1 when flag 4 is set and the chosen row's entry is not available. */
int menu_picture_draw_kr(MenuPanel *menu)
{
    unsigned long long texture;
    unsigned char *text;
    MenuRow *row;
    int message;

    if (menu->active < 0 || game_mode_is_requested(GAME_MODE_SPACE)) return 0;
    if (menu->mode < 2) {
        if (!(menu->flags & 0x100)) return 1;
        if (g_memcard_state.card[0].type == CARD_TYPE_PS2
            && !(g_memcard_state.state < CARD_FORMAT && g_memcard_state.job < 0 && g_menu_system.card_idle_frames > 10)) {
            SetupGifPaging(0);
            message = 0x2c96;
            if (g_menu_system.card_op_pending) message = g_menu_system.card_op_text;
            text = GetLocalizedString(message);
            {
                TextWindow window = {1, menu->height + 1, 1, menu->width + 1,
                                           menu->width >> 1, 5, 0, 0, 19, 5};
                text_draw_window_small_kr(&window, 0x80000000L, text, -1);
                window.anchor_y = (menu->height - window.rendered_height) >> 1;
                window.flags ^= 4;
                text_draw_window_small_kr(&window, 0x80000000L, text, -1);
                window.top--;
                window.bottom--;
                window.left--;
                window.right--;
                window.anchor_x--;
                window.anchor_y--;
                text_draw_window_small_kr(&window, 0x80FFA888L, text, -1);
            }
            DoGifPaging();
        }
        return 2;
    }
    if (menu->flags & 4) {
        unsigned int selection = (menu->mode < 4) ^ 1;
        row = &((MenuOwner *)g_menu_system.current)->rows->rows[menu->choice[selection]];
        if (row->type == 0) {
            short id = row->id;
            if (!g_item_owned_flags[id]) return 1;
        }
        if (row->type == 1 && !g_game_flag_table[row->id]) return 1;
    }
    SetupGifPaging(0);
    if (menu->mode < 4) texture = load_texture_file(menu->texture[0]);
    else texture = load_texture_file(menu->texture[1]);
    if (menu->placement & 8)
        DrawTexturedQuad(menu->x, menu->y, menu->width, menu->height, 0, 0,
                      menu->u_width, menu->v_height, 0x80808080ULL, texture);
    else
        DrawTexturedQuad(0, 0, g_screen_adjust_offsets.target_width, g_screen_adjust_offsets.target_height, 0, 0,
                      menu->u_width, menu->v_height, 0x80808080ULL, texture);
    DoGifPaging();
    return 16;
}

/* The stream block g_disc_table seen as its two tables of five {start, length} reads,
   picked by g_language modulo 5. */
/* The frame counter as an incomplete sda array: retail's tied absolute macro load. */

/* rac1-decomp src/game/pause.c: func_00222D70 */
