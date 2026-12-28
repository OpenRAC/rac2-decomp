#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/draw.h"
#include "structs/ui_pal.h"
#include "game/text.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern void SetupGifPaging(int);
extern void ui_draw_weapon_screen_jp(void);
extern UiState *g_ui[] __attribute__((sda));
extern int ref_JP_002D18E8_00 __attribute__((sda));
extern int ref_JP_002D18E8_01[] __attribute__((sda));

extern void ref_JP_002D18E8_02(char *);

/* weapons_page_draw_jp, the Japanese copy of weapons_page_draw: the same C, where the text
 * position comes from two PAL words (469, 359) in place of 0x1B5 and the scaled
 * 367, the string id becomes 0xB60 and the owner field moves to +0x3FA9C. Retail
 * reads the first word through $gp and the second through lui, as it does the
 * next pair at 0x1ABA48 in the draw function of the help page, hence the two declaration forms. */
int weapons_page_draw_jp(void)
{
    SetupGifPaging(0);
    ui_draw_weapon_screen_jp();
    text_draw_right_aligned_small(ref_JP_002D18E8_00, ref_JP_002D18E8_01[0], 0x80F0F0F0ULL, (char *)GetLocalizedString(TEXT_EXIT), -1);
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
            ref_JP_002D18E8_02(owner);
            gfx_draw_shadowed_sprite(owner, owner + 0xC00);
            mem_restore_scratch_area();
            tex_run_upload_and_setup();
            VU1_syncChain(CHAIN_MOBYS);
            PatchMobyGifs();
        }
    }
    return 0;
}
