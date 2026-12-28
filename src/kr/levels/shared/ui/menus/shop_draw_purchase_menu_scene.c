#include "common.h"
#include "structs/ui.h"
#include "structs/draw.h"
#include "structs/gs_packet.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/ui.h"
#include "game/text.h"
#include "game/moby.h"
#include "structs/vendor.h"

extern void RenderFrame_kr(void);
extern void PrepareVendorSelectionPreview_kr(void);
extern void resident_menus_draw_kr(void);
extern void DrawVendorPurchasePrompt_kr(void);
extern void shop_draw_purchase_action_prompts_kr(void);
extern void shop_draw_vendor_purchase_panel_kr(void);
extern void shop_draw_vendor_item_select_list_l00_kr(void);
extern void text_draw_scrolling_help_kr(void);
extern void shop_draw_price_and_description_kr(void);
extern void shop_draw_item_purchase_button_labels_kr(void);
extern void shop_draw_purchase_affordability_prompt_kr(void);
extern void shop_draw_selected_item_purchase_panel_kr(void);
extern void shop_draw_item_limit_text_box_kr(void);
extern void shop_draw_selected_item_info_panel_kr(void);
extern void shop_draw_upgrade_price_lines_kr(void);
extern void shop_draw_buy_back_labels_kr(void);
extern void shop_draw_selected_item_limit_status_kr(void);

/* Partial layouts measured from this renderer and its neighboring menu functions. */
extern VendorState g_vendor_menu_state_l00;

extern CameraSystem g_camera_l00;
extern char g_shop_saved_state_l00[];
/* The incomplete array preserves the retail absolute address macro. */
extern VecQuad g_shop_preview_data_l00[] __attribute__((sda));
extern char g_sway_vector_l00[], g_camera_reset_word_l00[];
typedef struct {
    int words[2];
} ShopPurchaseMenuPair;
extern ShopPurchaseMenuPair g_shop_pair_table[];
extern int g_screen_width[] __attribute__((sda));
extern int g_screen_height[] __attribute__((sda));
extern int g_vram_display_address[] __attribute__((sda));
extern int g_shop_color_r_l00[] __attribute__((sda));
extern int g_shop_color_g_l00[] __attribute__((sda));
extern int g_shop_color_b_l00[] __attribute__((sda));
extern int g_shop_alt_color_r_l00[] __attribute__((sda));
extern int g_shop_alt_color_g_l00[] __attribute__((sda));
extern int g_shop_alt_color_b_l00[] __attribute__((sda));
extern UiState *g_ui_l00 MACRO_ADDR;
extern float g_fov_tangent_l00[];
extern float g_shop_sub_menu_flag_l00 __attribute__((sda));
extern float g_shop_zoom_a_l00 __attribute__((sda));
extern float g_shop_zoom_b_l00 __attribute__((sda));
extern float g_pal_aspect_scale_l00 __attribute__((sda));
extern int g_draw_enable_mask_l00 MACRO_ADDR;
extern int g_play_frame_count_l00 MACRO_ADDR;
extern int g_packet_buffer_size_l00 __attribute__((sda));
extern int sceGsSyncV(int);
extern void cutscene_put_moby_on_head();
extern void SetupGifPaging();
extern void gfx_draw_item_with_pass();
extern void stub_nop_3_any();
/* Initialize the selected menu view, draw its layered background, then render its models. */
void shop_draw_purchase_menu_scene_kr(void)
{
    int ids[4];
    ShopPurchaseMenuPair pair;
    unsigned char matrices[128] __attribute__((aligned(16)));
    int red, green, blue, color;
    float scale;
    int handle;
    clear_large_picture(0);
    g_fov_tangent_l00[0] = 0.62f;
    UpdateViewContext();

    switch (g_vendor_menu_state_l00.draw_ready) {
    case 0:
        if (g_vendor_menu_state_l00.draw_wanted)
            ((Moby *)g_vendor_menu_state_l00.moby)->flags |= MOBY_HIDDEN;
        g_draw_enable_mask_l00 = 0x100ff;
        if (g_vendor_menu_state_l00.draw_wanted)
            g_draw_enable_mask_l00 = 127;
        RenderFrame_kr();
        ((Moby *)g_vendor_menu_state_l00.moby)->flags &= ~MOBY_HIDDEN;
        if (!g_vendor_menu_state_l00.draw_wanted)
            break;
        {
            g_vendor_menu_state_l00.draw_ready = 1;
            g_vendor_menu_state_l00.draw_wanted = 0;
            VU1_syncChain(CHAIN_END);
            sceGsSyncV(0);
            g_play_frame_count_l00 = g_play_frame_count_l00 + 1;
            VU1_sendChain();
            VU1_swapChain();
            g_packet_buffer_size_l00 = 0x60000;
            gfx_draw_item_with_pass(g_vendor_menu_state_l00.screen_copy);
            if (g_vendor_menu_state_l00.is_portable) {
                qcopy((VecQuad *)&g_vendor_menu_state_l00.camera_rot, g_shop_saved_state_l00);
                /* Save the three camera basis vectors before resetting the view. */
                {
                    VecQuad * src = (VecQuad *)(g_shop_saved_state_l00 + 0x220);
                    VecQuad * dst = g_shop_preview_data_l00;
                    dst[0] = src[0];
                    dst[1] = src[1];
                    dst[2] = src[2];
                }
                qzero(g_shop_saved_state_l00 + 0x220);
                qzero(g_sway_vector_l00);
                qzero(g_camera_reset_word_l00);
                g_camera_l00.matrix[0][0] = 1;
                g_camera_l00.matrix[1][1] = 1;
                g_camera_l00.matrix[2][2] = 1;
                g_camera_l00.matrix[2][3] = 1;
                update_camera_view_matrices();
            }
            {
                char * base = (char *)g_vendor_menu_state_l00.memory;
                g_vendor_menu_state_l00.anim_buffers[1] = (int)(base + 0x800);
                g_vendor_menu_state_l00.anim_buffers[0] = (int)base;
                g_vendor_menu_state_l00.models = (Moby *)(base + 0x1000);
                g_vendor_menu_state_l00.text = base + 0x2400;
                FastMemZero16(base + 0x2400, 0x400);
            }
            g_vendor_menu_state_l00.model_alpha = 0;
            g_vendor_menu_state_l00.change_step = 0;
            g_vendor_menu_state_l00.unk_018 = (int)(g_vendor_menu_state_l00.text + 0x400);
            PrepareVendorSelectionPreview_kr();
        }
        /* Initialization falls through into the first rendered frame. */
    case 1:
        gfx_upload_image_to_gs_packets(g_vendor_menu_state_l00.screen_copy, g_vram_display_address[0], g_screen_height[0] << 11);
        SetupGifPaging(0);
        update_camera_view_matrices();
        ResetGsRegisters();
        if (g_shop_sub_menu_flag_l00 >= 1.0f && g_vendor_menu_state_l00.models_ready) {
            DrawMobysSetup();
            mem_fill_scratch_area();
            mem_save_scratch_area();
        }
        VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(128));
        {
            float dr = (float)(g_shop_alt_color_r_l00[0] - g_shop_color_r_l00[0]);
            float dg = (float)(g_shop_alt_color_g_l00[0] - g_shop_color_g_l00[0]);
            float db = (float)(g_shop_alt_color_b_l00[0] - g_shop_color_b_l00[0]);
            float fr = (float)g_shop_color_r_l00[0] + dr * g_shop_sub_menu_flag_l00;
            float fb = (float)g_shop_color_b_l00[0] + db * g_shop_sub_menu_flag_l00;
            float fg = (float)g_shop_color_g_l00[0] + dg * g_shop_sub_menu_flag_l00;
            red = fr;
            green = fg;
            blue = fb;
        }
        scale = g_shop_zoom_a_l00 + (g_shop_zoom_b_l00 - g_shop_zoom_a_l00) * g_shop_sub_menu_flag_l00;
        if (g_vendor_menu_state_l00.mode == 0) {
            ids[0] = 0x67;
            ids[1] = 0x68;
            ids[2] = 0x69;
            ids[3] = 0x6a;
        } else if (g_vendor_menu_state_l00.mode == 3) {
            ids[0] = 0x75;
            ids[1] = 0x76;
            ids[2] = 0x77;
            ids[3] = 0x78;
        } else if (g_vendor_menu_state_l00.mode == 2) {
            ids[0] = 0x7c;
            ids[1] = 0x7d;
            ids[2] = 0x7e;
            ids[3] = 0x7f;
        } else if (g_vendor_menu_state_l00.mode == 1) {
            ids[0] = 0x79;
            ids[1] = 0x7a;
            ids[2] = 0x7b;
        }
        handle = image_table_find((char *)g_ui_l00->images, ids[0]);
        gfx_draw_scaled_object_two_axes(handle, (red << 24) | 0x442d00, (float)(g_screen_width[0] >> 1), (float)(g_screen_height[0] >> 1), scale, scale, 0.0f);
        handle = image_table_find((char *)g_ui_l00->images, ids[1]);
        gfx_draw_scaled_object_two_axes(handle, (green << 24) | 0x241700, (float)(g_screen_width[0] >> 1), (float)(g_screen_height[0] >> 1), scale, scale, 0.0f);
        handle = image_table_find((char *)g_ui_l00->images, ids[2]);
        color = (blue << 24) | 0xf0c070;
        gfx_draw_scaled_object_two_axes(handle, color, (float)(g_screen_width[0] >> 1), (float)(g_screen_height[0] >> 1), scale, scale, 0.0f);
        if (g_vendor_menu_state_l00.mode != 1) {
            handle = image_table_find((char *)g_ui_l00->images, ids[3]);
            gfx_draw_scaled_object_two_axes(handle, color, (float)(g_screen_width[0] >> 1), (float)(g_screen_height[0] >> 1), scale, scale, 0.0f);
        }
        hud_update_record_handlers();
        resident_menus_draw_kr();
        if (g_shop_sub_menu_flag_l00 >= 1.0f) {
            stub_nop_3_any();
            if (g_vendor_menu_state_l00.mode == 0) {
                DrawVendorPurchasePrompt_kr();
                shop_draw_purchase_action_prompts_kr();
                shop_draw_vendor_purchase_panel_kr();
                shop_draw_vendor_item_select_list_l00_kr();
                text_draw_scrolling_help_kr();
                if (g_vendor_menu_state_l00.is_gadgetron)
                    shop_step_message_states();
                if (g_vendor_menu_state_l00.models_ready) {
                    VU1_setScissor(158, 360, 115, 206);
                    tex_upload_object_textures(g_vendor_menu_state_l00.models, 1);
                    mem_restore_scratch_area();
                    tex_run_upload_and_setup();
                }
            } else if (g_vendor_menu_state_l00.mode == 3) {
                shop_draw_price_and_description_kr();
                shop_draw_item_purchase_button_labels_kr();
                shop_draw_purchase_affordability_prompt_kr();
                shop_draw_item_icon_strip();
                text_draw_scrolling_help_kr();
                if (g_vendor_menu_state_l00.models_ready) {
                    VU1_setScissor(0, g_screen_width[0] - 1, 0, g_screen_height[0] - 1);
                    cutscene_put_moby_on_head(g_vendor_menu_state_l00.models, ((char *)g_vendor_menu_state_l00.models) + 0x100);
                    pair = g_shop_pair_table[0];
                    mat_transform_array(g_vendor_menu_state_l00.models, 2, &pair, matrices);
                    {
                        char * models = ((char *)g_vendor_menu_state_l00.models);
                        qcopy(models + 0x210, matrices + 0x30);
                        qcopy(models + 0x310, matrices + 0x70);
                        refresh_moby_spatial_bounds(models + 0x200);
                    }
                    copy_matrix3x4(((char *)g_vendor_menu_state_l00.models) + 0x2c0, matrices);
                    copy_matrix3x4(((char *)g_vendor_menu_state_l00.models) + 0x3c0, matrices + 0x40);
                    refresh_moby_spatial_bounds_from_basis(((char *)g_vendor_menu_state_l00.models) + 0x200);
                    refresh_moby_spatial_bounds_from_basis(((char *)g_vendor_menu_state_l00.models) + 0x300);
                    tex_upload_object_textures(g_vendor_menu_state_l00.models, g_vendor_menu_state_l00.model_count + 2);
                    mem_restore_scratch_area();
                    tex_run_upload_and_setup();
                }
            } else if (g_vendor_menu_state_l00.mode == 2) {
                shop_draw_selected_item_purchase_panel_kr();
                shop_draw_item_limit_text_box_kr();
                shop_draw_vendor_item_list();
                text_draw_scrolling_help_kr();
                if (g_vendor_menu_state_l00.models_ready) {
                    VU1_setScissor(32, 386, (int)(g_pal_aspect_scale_l00 * 64.0f + 0.5f), (int)(g_pal_aspect_scale_l00 * 229.0f + 0.5f));
                    handle = color_ping_pong(0xffffff, 0x606060, 30, 1, 0);
                    if (g_vendor_menu_state_l00.chosen_models[0] != -1)
                        gfx_pack_render_command_fields(((char *)g_vendor_menu_state_l00.models) + (g_vendor_menu_state_l00.chosen_models[0] << 8), handle, 14, 14, 0);
                    if (g_vendor_menu_state_l00.chosen_models[1] != -1)
                        gfx_pack_render_command_fields(((char *)g_vendor_menu_state_l00.models) + (g_vendor_menu_state_l00.chosen_models[1] << 8), handle, 14, 14, 0);
                    tex_upload_object_textures(g_vendor_menu_state_l00.models, g_vendor_menu_state_l00.model_count);
                    mem_restore_scratch_area();
                    tex_run_upload_and_setup();
                    VU1_setScissor(0, g_screen_width[0] - 1, 0, g_screen_height[0] - 1);
                    shop_draw_selected_item_info_panel_kr();
                }
            } else if (g_vendor_menu_state_l00.mode == 1) {
                shop_draw_upgrade_price_lines_kr();
                shop_draw_buy_back_labels_kr();
                shop_draw_selected_item_limit_status_kr();
                DrawAmmoSelectList();
                text_draw_scrolling_help_kr();
                if (g_vendor_menu_state_l00.models_ready) {
                    VU1_setScissor(158, 360, 115, 206);
                    tex_upload_object_textures(g_vendor_menu_state_l00.models, 1);
                    mem_restore_scratch_area();
                    tex_run_upload_and_setup();
                }
            }
            VU1_setScissor(0, g_screen_width[0] - 1, 0, g_screen_height[0] - 1);
        }
        DoGifPaging();
        VU1_syncChain(CHAIN_MOBYS);
        PatchMobyGifs();
        break;
    }
}
