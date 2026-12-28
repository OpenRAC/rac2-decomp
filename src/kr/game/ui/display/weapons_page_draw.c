#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/draw.h"
#include "structs/ui_kr.h"
#include "game/text.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern void SetupGifPaging(int);
extern int g_centered_text_x_kr __attribute__((sda));
extern int g_centered_text_y_kr[] __attribute__((sda));
extern void ui_draw_weapon_screen_kr(void);
extern UiState *g_ui[] __attribute__((sda));

extern void menu_attach_slot_packets_kr(char *);

/* Draws a line of menu text near the bottom of the screen, then updates and draws the menu's attached panel if there is one. */
int weapons_page_draw_kr(void)
{
    SetupGifPaging(0);
    ui_draw_weapon_screen_kr();
    text_draw_right_aligned_small(g_centered_text_x_kr, g_centered_text_y_kr[0], 0x80F0F0F0ULL, (char *)GetLocalizedString(TEXT_EXIT), -1);
    DoGifPaging();
    if (g_ui[0] != 0) {
        if (g_ui[0]->preview != 0) {
            char *owner;
            DrawMobysSetup();
            mem_fill_scratch_area();
            mem_save_scratch_area();
            owner = (char *)g_ui[0]->preview;
            hud_init_lighting_colors(owner);
            hud_reset_render_state(owner);
            menu_attach_slot_packets_kr(owner);
            gfx_draw_shadowed_sprite(owner, owner + 0xC00);
            mem_restore_scratch_area();
            tex_run_upload_and_setup();
            VU1_syncChain(CHAIN_MOBYS);
            PatchMobyGifs();
        }
    }
    return 0;
}
