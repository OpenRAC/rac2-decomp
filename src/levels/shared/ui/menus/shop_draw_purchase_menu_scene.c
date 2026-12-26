#include "common.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/ui.h"
#include "game/text.h"
#include "game/moby.h"
#include "structs/vendor.h"

/* Partial layouts measured from this renderer and its neighboring menu functions. */
extern VendorState g_level_vendor_state;

extern CameraSystem g_camera_l00_state;
extern char g_hero_saved_vector[];
/* The incomplete array preserves the retail absolute address macro. */
extern VecQuad g_shop_quad_buffer[] __attribute__((sda));
extern char g_scratch_vec_pair[], g_scratch_vec_secondary[];
typedef struct {
    int words[2];
} Pair;
extern Pair g_shop_pair_table[];
extern int g_screen_width[] __attribute__((sda));
extern int g_screen_height[] __attribute__((sda));
extern int g_vram_display_address[] __attribute__((sda));
extern int g_shop_color_start_r[] __attribute__((sda));
extern int g_shop_color_start_g[] __attribute__((sda));
extern int g_shop_color_start_b[] __attribute__((sda));
extern int g_shop_color_end_r[] __attribute__((sda));
extern int g_shop_color_end_g[] __attribute__((sda));
extern int g_shop_color_end_b[] __attribute__((sda));
extern char * g_bolt_counter_base MACRO_ADDR;
extern float g_fast_math_ratio[];
extern float g_shop_blend_factor __attribute__((sda));
extern float g_shop_scale_start __attribute__((sda));
extern float g_shop_scale_end __attribute__((sda));
extern float g_menu_slide_scale __attribute__((sda));
extern int g_screen_overlay_color MACRO_ADDR;
extern int g_ring_animation_counter MACRO_ADDR;
extern int g_shop_scene_param __attribute__((sda));
extern int sceGsSyncV(int);
extern void cutscene_put_moby_on_head();
extern void SetupGifPaging();
extern void gfx_draw_item_with_pass();
extern void mat_transform_array();
extern void text_draw_scrolling_help();
extern void DrawVendorItemSelectList();
extern void DrawAmmoSelectList();
extern void shop_draw_item_icon_strip();
extern void shop_draw_vendor_item_list();
extern void DrawVendorPurchasePrompt();
extern void shop_draw_price_and_description();
extern void shop_draw_upgrade_price_lines();
extern void DrawSelectedItemInfoPanel();
extern void DrawPurchaseActionPrompts();
extern void DrawItemPurchaseButtonLabels();
extern void shop_draw_buy_back_labels();
extern void DrawSelectedItemPurchasePanel();
extern void DrawVendorPurchasePanel();
extern void DrawPurchaseAffordabilityPrompt();
extern void DrawSelectedItemLimitStatus();
extern void shop_draw_item_limit_text_box();
extern void shop_step_message_states();
extern void ref_L00_0037A610_00();
extern void gfx_upload_image_to_gs_packets();
/* Initialize the selected menu view, draw its layered background, then render its models. */
void shop_draw_purchase_menu_scene(void)
{
    int ids[4];
    Pair pair;
    unsigned char matrices[128] __attribute__((aligned(16)));
    int red, green, blue, color;
    float scale;
    int handle;
    gfx_append_draw_list_buffer_tag(0);
    g_fast_math_ratio[0] = 0.62f;
    UpdateViewContext();

    switch (g_level_vendor_state.draw_ready) {
    case 0:
        if (g_level_vendor_state.draw_wanted)
            *(unsigned short *)(g_level_vendor_state.moby + 0x34) |= 1;
        g_screen_overlay_color = 0x100ff;
        if (g_level_vendor_state.draw_wanted)
            g_screen_overlay_color = 127;
        RenderFrame();
        *(unsigned short *)(g_level_vendor_state.moby + 0x34) &= 0xfffe;
        if (!g_level_vendor_state.draw_wanted)
            break;
        {
            g_level_vendor_state.draw_ready = 1;
            g_level_vendor_state.draw_wanted = 0;
            gfx_wait_for_dma_status_bits(1);
            sceGsSyncV(0);
            g_ring_animation_counter = g_ring_animation_counter + 1;
            SubmitBufferedDmaChain();
            gfx_swap_packet_buffer();
            g_shop_scene_param = 0x60000;
            gfx_draw_item_with_pass(g_level_vendor_state.screen_copy);
            if (g_level_vendor_state.is_portable) {
                qcopy((VecQuad *)&g_level_vendor_state.camera_rot, g_hero_saved_vector);
                /* Save the three camera basis vectors before resetting the view. */
                {
                    VecQuad * src = (VecQuad *)(g_hero_saved_vector + 0x220);
                    VecQuad * dst = (VecQuad *)g_shop_quad_buffer;
                    dst[0] = src[0];
                    dst[1] = src[1];
                    dst[2] = src[2];
                }
                qzero(g_hero_saved_vector + 0x220);
                qzero(g_scratch_vec_pair);
                qzero(g_scratch_vec_secondary);
                g_camera_l00_state.matrix[0][0] = 1;
                g_camera_l00_state.matrix[1][1] = 1;
                g_camera_l00_state.matrix[2][2] = 1;
                g_camera_l00_state.matrix[2][3] = 1;
                gfx_build_view_matrices();
            }
            {
                char * base = (char *)g_level_vendor_state.memory;
                g_level_vendor_state.anim_buffers[1] = (int)(base + 0x800);
                g_level_vendor_state.anim_buffers[0] = (int)base;
                g_level_vendor_state.models = (Moby *)(base + 0x1000);
                g_level_vendor_state.text = base + 0x2400;
                FastMemZero16(base + 0x2400, 0x400);
            }
            g_level_vendor_state.unk_094 = 0;
            g_level_vendor_state.change_step = 0;
            g_level_vendor_state.unk_018 = (int)(g_level_vendor_state.text + 0x400);
            PrepareVendorSelectionPreview();
        }
        /* Initialization falls through into the first rendered frame. */
    case 1:
        gfx_upload_image_to_gs_packets(g_level_vendor_state.screen_copy, g_vram_display_address[0], g_screen_height[0] << 11);
        SetupGifPaging(0);
        gfx_build_view_matrices();
        gfx_write_clear_color_packets();
        if (g_shop_blend_factor >= 1.0f && g_level_vendor_state.models_ready) {
            DrawMobysSetup();
            mem_fill_scratch_area();
            mem_save_scratch_area();
        }
        VU1_addGSregister(0x42, 0x8000000044ULL);
        {
            float dr = (float)(g_shop_color_end_r[0] - g_shop_color_start_r[0]);
            float dg = (float)(g_shop_color_end_g[0] - g_shop_color_start_g[0]);
            float db = (float)(g_shop_color_end_b[0] - g_shop_color_start_b[0]);
            float fr = (float)g_shop_color_start_r[0] + dr * g_shop_blend_factor;
            float fb = (float)g_shop_color_start_b[0] + db * g_shop_blend_factor;
            float fg = (float)g_shop_color_start_g[0] + dg * g_shop_blend_factor;
            red = (int)fr;
            green = (int)fg;
            blue = (int)fb;
        }
        scale = g_shop_scale_start + (g_shop_scale_end - g_shop_scale_start) * g_shop_blend_factor;
        if (g_level_vendor_state.mode == 0) {
            ids[0] = 0x67;
            ids[1] = 0x68;
            ids[2] = 0x69;
            ids[3] = 0x6a;
        } else if (g_level_vendor_state.mode == 3) {
            ids[0] = 0x75;
            ids[1] = 0x76;
            ids[2] = 0x77;
            ids[3] = 0x78;
        } else if (g_level_vendor_state.mode == 2) {
            ids[0] = 0x7c;
            ids[1] = 0x7d;
            ids[2] = 0x7e;
            ids[3] = 0x7f;
        } else if (g_level_vendor_state.mode == 1) {
            ids[0] = 0x79;
            ids[1] = 0x7a;
            ids[2] = 0x7b;
        }
        handle = image_table_find(g_bolt_counter_base + 0x8710, ids[0]);
        gfx_draw_scaled_object_two_axes(handle, (red << 24) | 0x442d00, (float)(g_screen_width[0] >> 1), (float)(g_screen_height[0] >> 1), scale, scale, 0.0f);
        handle = image_table_find(g_bolt_counter_base + 0x8710, ids[1]);
        gfx_draw_scaled_object_two_axes(handle, (green << 24) | 0x241700, (float)(g_screen_width[0] >> 1), (float)(g_screen_height[0] >> 1), scale, scale, 0.0f);
        handle = image_table_find(g_bolt_counter_base + 0x8710, ids[2]);
        color = (blue << 24) | 0xf0c070;
        gfx_draw_scaled_object_two_axes(handle, color, (float)(g_screen_width[0] >> 1), (float)(g_screen_height[0] >> 1), scale, scale, 0.0f);
        if (g_level_vendor_state.mode != 1) {
            handle = image_table_find(g_bolt_counter_base + 0x8710, ids[3]);
            gfx_draw_scaled_object_two_axes(handle, color, (float)(g_screen_width[0] >> 1), (float)(g_screen_height[0] >> 1), scale, scale, 0.0f);
        }
        hud_update_record_handlers();
        level_run_callbacks_and_draw();
        if (g_shop_blend_factor >= 1.0f) {
            ref_L00_0037A610_00();
            if (g_level_vendor_state.mode == 0) {
                DrawVendorPurchasePrompt();
                DrawPurchaseActionPrompts();
                DrawVendorPurchasePanel();
                DrawVendorItemSelectList();
                text_draw_scrolling_help();
                if (g_level_vendor_state.is_gadgetron)
                    shop_step_message_states();
                if (g_level_vendor_state.models_ready) {
                    gfx_set_scissor_clamped(158, 360, 115, 206);
                    tex_upload_object_textures((char *)g_level_vendor_state.models, 1);
                    mem_restore_scratch_area();
                    tex_run_upload_and_setup();
                }
            } else if (g_level_vendor_state.mode == 3) {
                shop_draw_price_and_description();
                DrawItemPurchaseButtonLabels();
                DrawPurchaseAffordabilityPrompt();
                shop_draw_item_icon_strip();
                text_draw_scrolling_help();
                if (g_level_vendor_state.models_ready) {
                    gfx_set_scissor_clamped(0, g_screen_width[0] - 1, 0, g_screen_height[0] - 1);
                    cutscene_put_moby_on_head((char *)g_level_vendor_state.models, ((char *)g_level_vendor_state.models) + 0x100);
                    pair = g_shop_pair_table[0];
                    mat_transform_array((char *)g_level_vendor_state.models, 2, &pair, matrices);
                    {
                        char * models = ((char *)g_level_vendor_state.models);
                        qcopy(models + 0x210, matrices + 0x30);
                        qcopy(models + 0x310, matrices + 0x70);
                        refresh_moby_spatial_bounds(models + 0x200);
                    }
                    copy_matrix3x4(((char *)g_level_vendor_state.models) + 0x2c0, matrices);
                    copy_matrix3x4(((char *)g_level_vendor_state.models) + 0x3c0, matrices + 0x40);
                    refresh_moby_spatial_bounds_from_basis(((char *)g_level_vendor_state.models) + 0x200);
                    refresh_moby_spatial_bounds_from_basis(((char *)g_level_vendor_state.models) + 0x300);
                    tex_upload_object_textures((char *)g_level_vendor_state.models, g_level_vendor_state.model_count + 2);
                    mem_restore_scratch_area();
                    tex_run_upload_and_setup();
                }
            } else if (g_level_vendor_state.mode == 2) {
                DrawSelectedItemPurchasePanel();
                shop_draw_item_limit_text_box();
                shop_draw_vendor_item_list();
                text_draw_scrolling_help();
                if (g_level_vendor_state.models_ready) {
                    gfx_set_scissor_clamped(32, 386, (int)(g_menu_slide_scale * 64.0f + 0.5f), (int)(g_menu_slide_scale * 229.0f + 0.5f));
                    handle = math_ping_pong_blend_values(0xffffff, 0x606060, 30, 1, 0);
                    if (g_level_vendor_state.chosen_models[0] != -1)
                        gfx_pack_render_command_fields(((char *)g_level_vendor_state.models) + (g_level_vendor_state.chosen_models[0] << 8), handle, 14, 14, 0);
                    if (g_level_vendor_state.chosen_models[1] != -1)
                        gfx_pack_render_command_fields(((char *)g_level_vendor_state.models) + (g_level_vendor_state.chosen_models[1] << 8), handle, 14, 14, 0);
                    tex_upload_object_textures((char *)g_level_vendor_state.models, g_level_vendor_state.model_count);
                    mem_restore_scratch_area();
                    tex_run_upload_and_setup();
                    gfx_set_scissor_clamped(0, g_screen_width[0] - 1, 0, g_screen_height[0] - 1);
                    DrawSelectedItemInfoPanel();
                }
            } else if (g_level_vendor_state.mode == 1) {
                shop_draw_upgrade_price_lines();
                shop_draw_buy_back_labels();
                DrawSelectedItemLimitStatus();
                DrawAmmoSelectList();
                text_draw_scrolling_help();
                if (g_level_vendor_state.models_ready) {
                    gfx_set_scissor_clamped(158, 360, 115, 206);
                    tex_upload_object_textures((char *)g_level_vendor_state.models, 1);
                    mem_restore_scratch_area();
                    tex_run_upload_and_setup();
                }
            }
            gfx_set_scissor_clamped(0, g_screen_width[0] - 1, 0, g_screen_height[0] - 1);
        }
        DoGifPaging();
        gfx_wait_for_dma_status_bits(16);
        PatchMobyGifs();
        break;
    }
}
