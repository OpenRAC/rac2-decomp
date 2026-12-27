#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/moby.h"
#include "globals/hero_moby_default.h"
#include "globals/player_bolts.h"
#include "globals/shop_close_table.h"
#include "globals/shop_preview_data.h"
#include "structs/vendor.h"
extern void UpdateShopMenuInput(void);

/* Runs one frame of the shop menu input. */
void shop_run_menu_input_pal(void)
{
    UpdateShopMenuInput();
}

#include "structs/vector.h"
extern VendorState g_vendor_menu_state;
extern CameraSystem g_camera;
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
extern int g_equipment_bits;
extern unsigned short g_hero_texture_bits;
extern void tex_load_level_pack_pal(int);
extern void resident_msg_box_init_short(int, int);
extern void load_disc_table_entry_for_draw_pal(int);
extern void LoadDiscTableTexture_pal(int);

/* Leaves the shop sub menu: restores the saved camera, zoom and colours, and puts back the equipment or
   armor that was being previewed. */
void shop_close_sub_menu_pal(void)
{
    ShopCloseTable table;
    gfx_select_packet_buffer_setup();
    PlayMobySound(5, 17, g_vendor_menu_state.moby);
    if (g_vendor_menu_state.is_portable) {
        qcopy((char *)g_camera.rot, &g_vendor_menu_state.camera_rot.q);
        { VecQuad *dst = (VecQuad *)g_camera.matrix[0];
          ShopPreviewData *src = &g_shop_preview_data;
          dst[0] = src->unk_000; dst[1] = src->unk_010; dst[2] = src->unk_020; }
    }
    *(unsigned short *)(g_vendor_menu_state.moby + 0x34) |= 0x100;
    g_vendor_menu_state.step = 2;
    g_shop_zoom_a = 1.0f;
    g_shop_zoom_b = 1.1f;
    g_shop_sub_menu_flag = 0;
    g_shop_alt_color_r = 0; g_shop_alt_color_g = 0; g_shop_alt_color_b = 0;
    g_shop_color_r = 96;
    g_shop_color_g = 96;
    g_shop_color_b = 85;
    if (g_vendor_menu_state.mode == 3) {
        if (g_shop_bolts_level_override) g_player_bolts.level = g_shop_bolts_level_alt; else g_player_bolts.level = g_shop_saved_bolts_level;
        tex_load_level_pack_pal(g_player_bolts.level);
        table = g_shop_close_table;
        if (g_shop_bolts_level_override) resident_msg_box_init_short(GetLocalizedString(table.texts[g_player_bolts.level]), -1);
    }
    if (g_vendor_menu_state.mode == 2) {
        if (g_hero_moby_default.format != g_equipment_bits) {
            Moby *m;
            load_disc_table_entry_for_draw_pal(g_equipment_bits & 3);
            m = g_hero_moby_default.object;
            if (m && m->collision) m->collision = *(int *)(*(char **)((char *)m + 0x24) + 0x10);
        }
        if (g_hero_moby_default.audio != (g_hero_texture_bits & 31)) LoadDiscTableTexture_pal(g_hero_texture_bits & 31);
        SpawnEquipmentPieces(0);
    }
}
