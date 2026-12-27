#include "common.h"
#include "enums/text_id.h"
#include "structs/draw.h"
#include "structs/ui.h"
#include "game/text.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern void SetupGifPaging(int);
extern float g_hud_scale[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));

/* Draws a line of menu text near the bottom of the screen, then updates and draws the menu's attached panel if there is one. */
int weapons_page_draw(void)
{
    int y;
    float position;

    SetupGifPaging(0);
    ui_draw_weapon_screen();
    position = 367.0f;
    y = (int)(g_hud_scale[0] * position + 0.5f);
    do {
        text_draw_centered_small(0x1B5, y, 0x80F0F0F0ULL, (char *)GetLocalizedString(TEXT_EXIT), -1);
    } while (0);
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
            menu_attach_slot_packets(owner);
            gfx_draw_shadowed_sprite(owner, owner + 0xC00);
            mem_restore_scratch_area();
            tex_run_upload_and_setup();
            VU1_syncChain(CHAIN_MOBYS);
            PatchMobyGifs();
        }
    }
    return 0;
}
