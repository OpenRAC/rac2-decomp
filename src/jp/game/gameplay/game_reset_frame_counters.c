#include "common.h"
#include "enums/level.h"
#include "globals/request_queue.h"
#include "structs/hero.h"
#include "structs/draw.h"
#include "enums/game_mode.h"
#include "structs/voice.h"
#include "structs/memcard.h"
#include "structs/weapon_row.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/save.h"
#include "game/ui.h"
#include "game/text.h"
#include "game/math.h"
#include "game/moby.h"
#include "globals/hero_moby_default.h"
#include "globals/view_params.h"
#include "globals/player_bolts.h"
#include "globals/shop_close_table.h"
#include "globals/shop_preview_data.h"
#include "structs/disc_table.h"
#include "structs/vendor.h"
#include "structs/camera.h"
#include "structs/vector.h"

/* Applies the current cutscene camera key and returns its flag byte. */
#include "game/movie.h"
#include "globals/scene_playback_state.h"
#include "structs/cutscene_camera.h"
extern void tex_load_level_pack_jp(void *level);

extern void resident_msg_box_init_short_alt_jp(void *first, int second);

extern CameraSystem g_camera;

#undef TOC_002F5D40

extern VendorState g_vendor_menu_state;

/* Its address is one `la` (assembler lui/addiu pair), not a split %hi/%lo: retail
   schedules the pair as one insn ahead of dst + 0x220. */
extern ShopPreviewData g_shop_preview_data MACRO_ADDR;
extern float g_shop_zoom_a __attribute__((sda));
extern float g_shop_zoom_b __attribute__((sda));
extern int g_shop_color_r, g_shop_color_g, g_shop_color_b, g_shop_alt_color_r, g_shop_alt_color_g, g_shop_alt_color_b;
extern int g_shop_sub_menu_flag __attribute__((sda));
extern int g_shop_bolts_level_override __attribute__((sda));
extern unsigned short g_shop_bolts_level_alt __attribute__((sda)), g_shop_saved_bolts_level __attribute__((sda));
extern PlayerBolts g_player_bolts MACRO_ADDR;
extern ShopCloseTable g_shop_close_table;
extern HeroMobyDefault g_hero_moby_default;
extern int g_ship_parts_shown;
extern unsigned short g_hero_texture_bits;

/* Closes the current shop screen: plays a sound, restores the saved camera and resets the preview
   for armor or equipment. */
void shop_close_sub_menu_jp(void)
{
    ShopCloseTable table;
    gfx_select_packet_buffer_setup();
    PlayMobySound(5, 17, g_vendor_menu_state.moby);
    if (g_vendor_menu_state.is_portable) {
        qcopy(g_camera.rot, &g_vendor_menu_state.camera_rot.q);
        { VecQuad *dst = g_camera.matrix[0];
          ShopPreviewData *src = &g_shop_preview_data;
          dst[0] = src->unk_000; dst[1] = src->unk_010; dst[2] = src->unk_020; }
    }
    ((Moby *)g_vendor_menu_state.moby)->flags |= MOBY_OWN_MATRIX;
    g_vendor_menu_state.step = 2;
    g_shop_zoom_a = 1.0f;
    g_shop_zoom_b = 1.1f;
    g_shop_sub_menu_flag = 0;
    g_shop_alt_color_r = 0; g_shop_alt_color_g = 0; g_shop_alt_color_b = 0;
    g_shop_color_r = 96;
    g_shop_color_g = 96;
    g_shop_color_b = 85;
    if (g_vendor_menu_state.mode == 3) {
        if (g_shop_bolts_level_override) g_player_bolts.armor = g_shop_bolts_level_alt; else g_player_bolts.armor = g_shop_saved_bolts_level;
        tex_load_level_pack_jp(g_player_bolts.armor);
        table = g_shop_close_table;
        if (g_shop_bolts_level_override) resident_msg_box_init_short_alt_jp(GetLocalizedString(table.texts[g_player_bolts.armor]), -1);
    }
    if (g_vendor_menu_state.mode == 2) {
        if (g_hero_moby_default.format != g_ship_parts_shown) {
            Moby *moby;
            load_disc_table_entry_for_draw(g_ship_parts_shown & 3);
            moby = g_hero_moby_default.object;
            if (moby && moby->collision) moby->collision = moby->pclass->collision;
        }
        if (g_hero_moby_default.audio != (g_hero_texture_bits & 31)) LoadDiscTableTexture(g_hero_texture_bits & 31);
        ship_spawn_parts(0);
    }
}
