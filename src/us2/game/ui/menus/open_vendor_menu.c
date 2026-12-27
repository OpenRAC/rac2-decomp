#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/save.h"
#include "game/text.h"
#include "game/render.h"
#include "game/animation.h"
#include "game/moby.h"
#include "game/camera.h"
#include "structs/level_memory.h"
#include "globals/player_bolts.h"
#include "structs/vendor.h"

/* OpenVendorMenu_us2, the USA v2.00 copy of OpenVendorMenu: the same C with its callees renamed.
   stub_empty_3's slot moved: it is 0x0026F728 in the boot, but in a level stub_empty_4 is the
   next function and stub_empty_3 is this one, so neither name holds in every program and the
   call takes a ref_ name. */

/* Opens the vendor menu (RAC1 open_vendor_menu). It calls the boot-only
   func_US2_002FA608, so it has a unit of its own and the call stays extern. */

extern VendorState g_vendor_menu_state;
extern LevelMemory g_level_memory;
extern PlayerBolts g_player_bolts MACRO_ADDR;
extern CameraSystem g_camera;
extern unsigned char g_language[] __attribute__((sda));
extern unsigned char g_display_mode_flag;
extern int g_is_pal_video;
extern int g_equipment_bits MACRO_ADDR;
extern int g_shop_saved_bolts_level;
extern int g_shop_saved_menu_mode __attribute__((sda)), g_shop_sub_menu_flag __attribute__((sda));
extern char g_shop_moby_offset_a[] SDATA(D_001AD1E0), g_shop_moby_offset_b[] SDATA(D_001AD1F0);
extern char g_shop_moby_offset_c[] SDATA(D_001AD210), g_shop_camera_matrix_vec[] SDATA(D_001AD220);
extern float g_shop_zoom_a SDATA(D_001AD234), g_shop_zoom_b SDATA(D_001AD238);
extern float g_pal_aspect_scale, g_black_fade;
extern int g_white_fade;
extern int g_shop_state_word, g_shop_prev_buttons, g_shop_max_purchase_count;
extern int g_shop_color_r, g_shop_color_g, g_shop_color_b, g_shop_alt_color_r, g_shop_alt_color_g, g_shop_alt_color_b;
extern int g_current_game_mode;
extern struct { int w, h; } g_screen_width;
extern char g_load_entry_index[], g_preview_camera_matrix[];
extern void shop_run_menu_input_us2(void);
extern void shop_build_vendor_weapon_list(int);
extern void shop_rebuild_unlocked_slot_list(void);
extern void BuildShopChannelList(void);
extern void shop_build_vendor_list_by_flags(void);
extern void weapon_menu_reset(void);
extern void level_forward_pair(int, int);
extern void ref_US2_002F8FF8_00(void);
extern void cam_update_state_us2(void);

/* Opens the vendor screen: clears its state, builds the item list and moves the camera to the vendor (USA v2.00). */
void OpenVendorMenu_us2(Moby *moby)
{
    Moby *mode;
    int v, visible, count;
    float vec[4];

    FastMemSet(&g_vendor_menu_state, 0, 0x760);
    if (g_is_pal_video) g_pal_aspect_scale = 1.076923f;
    else g_pal_aspect_scale = 1.0f;
    g_vendor_menu_state.is_portable = 0;
    g_shop_saved_bolts_level = g_player_bolts.level;
    mode = moby;
    if ((unsigned)moby < 4) {
        g_vendor_menu_state.is_portable = 1;
        moby = CreateMoby(MOBY_CLASS_MEGACORP_VENDOR);
        moby->draw_dist = 64;
        if (g_display_mode_flag) qcopy(vec, g_shop_moby_offset_b);
        else qcopy(vec, g_shop_moby_offset_a);
        vec[2] = -vec[2];
        FastVecAdd(moby->position, g_camera.pos, vec);
        vec_clear_128(moby->rot);
        moby->rot[2] = PI;
        refresh_moby_spatial_bounds(moby);
        g_vendor_menu_state.is_portable = 1;
        g_vendor_menu_state.is_gadgetron = 0;
        moby->state = 3;
        if (mode == 0) {
            g_vendor_menu_state.is_gadgetron = 0;
            g_vendor_menu_state.mode = 0;
        } else if ((int)mode == 1) {
            g_vendor_menu_state.mode = 1;
        } else if ((int)mode == 2) {
            g_vendor_menu_state.mode = 2;
            g_vendor_menu_state.unk_0BC = -(PI / 2);
            g_vendor_menu_state.unk_0B4 = 0;
            g_vendor_menu_state.unk_0B8 = 0;
            g_vendor_menu_state.unk_0A4 = 0;
        } else {
            g_vendor_menu_state.mode = 3;
        }
    } else if (moby->oclass == MOBY_CLASS_MEGACORP_VENDOR) {
        g_vendor_menu_state.is_gadgetron = 0;
        v = *(int *)(moby->pvars + 0x94);
        if (v == 0) {
            g_vendor_menu_state.mode = 0;
        } else if (v == 1) {
            g_vendor_menu_state.mode = 1;
            shop_run_menu_input_us2();
        } else if (v == 4) {
            g_vendor_menu_state.mode = 2;
        } else if (v == 2) {
            g_vendor_menu_state.mode = 3;
        } else if (v == 3) {
            g_vendor_menu_state.is_gadgetron = 1;
            g_vendor_menu_state.mode = 0;
        }
    } else if (moby->oclass == MOBY_CLASS_INTERACT_PROMPT) {
        g_vendor_menu_state.moby = moby;
        g_vendor_menu_state.mode = 2;
    } else if (moby->oclass == MOBY_CLASS_SLIM_COGNITO_BUTTON) {
        g_vendor_menu_state.moby = moby;
        g_vendor_menu_state.mode = 1;
        shop_run_menu_input_us2();
    }
    if (g_shop_saved_menu_mode != -1) g_vendor_menu_state.mode = g_shop_saved_menu_mode;
    g_vendor_menu_state.models_ready = 0;
    g_vendor_menu_state.file_wanted = 0;
    g_vendor_menu_state.special_step = 0;
    g_vendor_menu_state.voice_language = g_language[0] - 1;
    if (g_vendor_menu_state.voice_language < 0) g_vendor_menu_state.voice_language = 0;
    g_vendor_menu_state.ammo_hud = -1;
    g_vendor_menu_state.bolts_hud = -1;
    g_vendor_menu_state.unk_064 = 0;
    g_vendor_menu_state.selected = 0;
    g_shop_prev_buttons = 0;
    g_vendor_menu_state.buy_step = 0;
    g_vendor_menu_state.bought_item = -1;
    g_shop_zoom_a = 0.8f;
    g_shop_zoom_b = 1.0f;
    g_shop_alt_color_r = 96;
    g_shop_max_purchase_count = 0;
    g_shop_state_word = 0;
    g_shop_alt_color_g = 96;
    g_shop_sub_menu_flag = 0;
    g_shop_color_r = 0;
    g_shop_color_g = 0;
    g_shop_alt_color_b = 85;
    g_shop_color_b = 0;
    snd_PauseAllSoundsInGroup(93);
    music_Pause(0);
    snd_Pump();
    if (g_vendor_menu_state.mode == 0) shop_build_vendor_weapon_list(0);
    else if (g_vendor_menu_state.mode == 3) shop_rebuild_unlocked_slot_list();
    else if (g_vendor_menu_state.mode == 1) BuildShopChannelList();
    else if (g_vendor_menu_state.mode == 2) shop_build_vendor_list_by_flags();
    count = g_vendor_menu_state.row_count;
    visible = count / 2;
    if (count < 3) visible = 1;
    g_vendor_menu_state.selected = count / 2;
    g_vendor_menu_state.row_scroll = (visible - count / 2) * 40;
    weapon_menu_reset();
    if (g_vendor_menu_state.mode != 2) level_forward_value(0x112A880);
    if (g_vendor_menu_state.mode == 0 && g_vendor_menu_state.rows.items[g_vendor_menu_state.selected].is_ammo == 1 && g_hero.items[0].item_id != ITEM_WRENCH)
        level_forward_pair(g_vendor_menu_state.rows.items[g_vendor_menu_state.selected].item, 0x112A880);
    g_vendor_menu_state.step = 0;
    g_vendor_menu_state.screen_copy = g_level_memory.draw_lists[1] + 0x60000;
    g_vendor_menu_state.file = g_vendor_menu_state.screen_copy + g_screen_width.w * g_screen_width.h * 4;
    g_vendor_menu_state.draw_ready = 0;
    g_vendor_menu_state.draw_wanted = 1;
    g_vendor_menu_state.moby = moby;
    g_vendor_menu_state.memory = g_level_memory.draw_lists[0] + 0x60000;
    PlayMobySound(3, 17, moby);
    g_vendor_menu_state.ship_look = g_equipment_bits;
    g_vendor_menu_state.old_held_item = *(short *)g_load_entry_index;
    subtitle_clear_state();
    g_current_game_mode = GAME_MODE_VENDOR;
    g_black_fade = 0.0f;
    g_white_fade = 0;
    stub_empty_8(97, 1);
    g_hero.item_use_locked = 1;
    g_hero.hide_hero = 1;
    ref_US2_002F8FF8_00();
    if (!g_vendor_menu_state.is_portable) {
        if (g_display_mode_flag) matrix_mul_vec3(g_vendor_menu_state.camera_pos, g_shop_moby_offset_b, g_vendor_menu_state.moby + 0xC0);
        else matrix_mul_vec3(g_vendor_menu_state.camera_pos, g_shop_moby_offset_a, g_vendor_menu_state.moby + 0xC0);
        FastVecAdd(g_vendor_menu_state.camera_pos, g_vendor_menu_state.camera_pos, g_vendor_menu_state.moby + 0x10);
        g_vendor_menu_state.camera_rot.f[2] = FastAddRotations(*(float *)(g_vendor_menu_state.moby + 0xF8), PI);
        SetCamera5Pose(g_vendor_menu_state.camera_pos, g_vendor_menu_state.camera_rot.f, 1, 0, 0);
        qcopy(vec, g_vendor_menu_state.camera_pos);
        if (g_vendor_menu_state.mode == 2) vec[1] += 5.0f;
        object_copy_vector_to_selected(vec);
        cam_set_state_rotation(g_vendor_menu_state.camera_rot.f);
        cam_update_state_us2();
    }
    matrix_mul_vec3(g_preview_camera_matrix + 0x10, g_shop_moby_offset_c, g_vendor_menu_state.moby + 0xC0);
    qcopy(g_preview_camera_matrix, g_shop_camera_matrix_vec);
    qzero_nc(g_preview_camera_matrix + 0x30);
    qzero_nc(g_preview_camera_matrix + 0x20);
}
