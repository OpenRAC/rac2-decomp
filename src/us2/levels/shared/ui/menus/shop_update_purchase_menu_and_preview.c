#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/save.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/particles.h"
#include "game/ui.h"
#include "structs/disc_table.h"
#include "structs/vendor.h"

/* shop_update_purchase_menu_and_preview_us2, the USA v2.00 copy of UpdatePurchaseMenuAndPreview: the same C with two more calls. */

extern VendorState g_level_vendor_state[];
extern float g_shop_blend_factor __attribute__((sda));
extern int g_frame_counter_first, g_frame_counter_second, g_previous_pad_pressed;
extern DiscTable g_disc_table;
extern short g_load_entry_index NOT_SDA;
extern void module_l00_call_handler_with_arg_2(int);
extern void moby_update_visible_objects(void);
extern void hero_l00_update_frame_2_us2(void);
extern void cam_set_state_rotation(void *);
extern float multiply_global_scale(float);
extern void BindVendorPreviewModel(void),PrepareVendorSelectionPreview_us2(void);
extern void menu_dispatch_by_mode_us2(void),shop_dispatch_purchase_confirm_us2(void);
extern void module_l00_call_handler_with_arg_3(int),module_l00_call_handler_with_arg(int,int);
extern void resident_menus_update_us2(void);
/* Advances the purchase menu and its model previews, then runs the shared update. */
void shop_update_purchase_menu_and_preview_us2(void)
{
    int i, v;
    Moby *m;
    float x, y;
    double d;
    float vec[4];

    ForceClaimNotice(6, 0, 1);
    switch (g_level_vendor_state[0].step) {
    case 0:
        snd_pump_music_and_disc_read(1);
        g_shop_blend_factor += 0.1f;
        module_l00_call_handler_with_arg_2(1);
        if (g_shop_blend_factor >= 1.0f) {
            g_level_vendor_state[0].step = 1;
            g_shop_blend_factor = 1.0f;
            g_level_vendor_state[0].timer = 0;
        }
        break;
    case 2:
        g_shop_blend_factor += 0.1f;
        module_l00_call_handler_with_arg_2(0);
        if (g_shop_blend_factor < 1.0f)
            break;
        g_shop_blend_factor = 1.0f;
        if (g_level_vendor_state[0].draw_ready) {
            g_level_vendor_state[0].draw_ready = 0;
            if (g_level_vendor_state[0].old_held_item >= 0) {
                v = g_disc_table.held_items[g_level_vendor_state[0].old_held_item].oclass;
                snd_pump_music_and_disc_read(1);
                LoadClassIntoFreeCacheSlot(v);
                snd_pump_music_and_disc_read(1);
                SwitchCachedDiscAsset(v);
            } else {
                g_load_entry_index = -1;
            }
        }
        g_level_vendor_state[0].timer = 0;
        if (!g_level_vendor_state[0].is_portable) {
            game_reset_frame_counters();
            moby_update_visible_objects();
            snd_run_callbacks();
            hero_l00_update_frame_2_us2();
            part_update_all();
        }
        request_end_slot(0, 0);
        hud_update_record_timers(1);
        if (!g_level_vendor_state[0].is_portable) {
            object_copy_vector_to_selected(g_level_vendor_state[0].camera_pos);
            cam_set_state_rotation(&g_level_vendor_state[0].camera_rot);
        }
        UpdateLightingEnvironment();
        game_update_idle_frame_counters();
        break;
    case 1:
        if (g_pad_state.held_unmasked & PAD_LEFT)
            g_frame_counter_first++;
        else
            g_frame_counter_first = 0;
        if (g_pad_state.held_unmasked & PAD_RIGHT)
            g_frame_counter_second++;
        else
            g_frame_counter_second = 0;
        if (g_level_vendor_state[0].change_step == 0) {
            g_level_vendor_state[0].unk_094 += 3;
            if (g_level_vendor_state[0].unk_094 >= 128) {
                g_level_vendor_state[0].unk_094 = 128;
                g_level_vendor_state[0].change_step = 2;
            }
        } else if (g_level_vendor_state[0].change_step == 1) {
            g_level_vendor_state[0].unk_094 -= 16;
            g_level_vendor_state[0].model_scale *= 0.9f;
            if (g_level_vendor_state[0].unk_094 <= 0) {
                g_level_vendor_state[0].unk_094 = 0;
                g_level_vendor_state[0].change_step = 3;
            }
        }
        if (g_level_vendor_state[0].models_ready) {
            for (i = 0; i < g_level_vendor_state[0].model_count; i++) {
                float stick_scale = 0.0033333334f;
                m = (char *)g_level_vendor_state[0].models + i * 256;
                matrix_mul_vec3(m->position, ((char *)g_level_vendor_state) + 0xC0, (char *)g_level_vendor_state[0].moby + 0xC0);
                FastVecAdd(m->position, m->position, (char *)g_level_vendor_state[0].moby + 16);
                m->scale = m->pclass->scale * g_level_vendor_state[0].model_scale;
                if (m->oclass == 0x10E3)
                    m->alpha = g_level_vendor_state[0].unk_094 / 2;
                else
                    m->alpha = g_level_vendor_state[0].unk_094;
                if (g_level_vendor_state[0].mode != 2) {
                    m->rot[2] = FastAddRotations(m->rot[2], multiply_global_scale(0.01f));
                } else {
                    x = g_pad_state.analog_unmasked[0] * stick_scale;
                    y = g_pad_state.analog_unmasked[1] * stick_scale;
                    if (g_level_vendor_state[0].unk_0A4 <= 0) {
                        g_level_vendor_state[0].unk_0B4 = FastAddRotations(g_level_vendor_state[0].unk_0B4,
                            (g_level_vendor_state[0].ship_goal_turn[0] - g_level_vendor_state[0].unk_0B4) * 0.006666667f);
                        g_level_vendor_state[0].unk_0B8 = FastAddRotations(g_level_vendor_state[0].unk_0B8,
                            (g_level_vendor_state[0].ship_goal_turn[1] - g_level_vendor_state[0].unk_0B8) * 0.006666667f);
                        g_level_vendor_state[0].unk_0BC = FastAddRotations(g_level_vendor_state[0].unk_0BC,
                            (g_level_vendor_state[0].ship_goal_turn[2] - g_level_vendor_state[0].unk_0BC) * 0.006666667f);
                    } else {
                        g_level_vendor_state[0].unk_0BC = FastAddRotations(g_level_vendor_state[0].unk_0BC, x);
                        g_level_vendor_state[0].unk_0B8 = FastAddRotations(g_level_vendor_state[0].unk_0B8, y);
                    }
                    m->rot[0] = g_level_vendor_state[0].unk_0B4;
                    m->rot[1] = g_level_vendor_state[0].unk_0B8;
                    m->rot[2] = g_level_vendor_state[0].unk_0BC;
                    d = x;
                    if (d < 0.0)
                        d = 0.0 - d;
                    if (d > (double)0.0001f)
                        goto moved;
                    d = y;
                    if (d < 0.0)
                        d = 0.0 - d;
                    if (d > (double)0.0001f) {
                    moved:
                        g_level_vendor_state[0].unk_0A4 = 180;
                    }
                }
                refresh_moby_spatial_bounds(m);
                if (g_level_vendor_state[0].mode != 2) {
                    FastVecScale(vec, m, 0.0009765625f);
                    m->position[0] += m->position[0] - vec[0];
                    m->position[1] += m->position[1] - vec[1];
                    refresh_moby_spatial_bounds(m);
                }
            }
            if (g_level_vendor_state[0].unk_0A4 > 0)
                g_level_vendor_state[0].unk_0A4--;
        }
        if (g_level_vendor_state[0].file_wanted)
            BindVendorPreviewModel();
        else if (g_level_vendor_state[0].change_step == 3 && g_level_vendor_state[0].buy_step == 0 &&
                 g_level_vendor_state[0].row_scroll == 0)
            PrepareVendorSelectionPreview_us2();
        g_level_vendor_state[0].timer++;
        menu_dispatch_by_mode_us2();
        shop_dispatch_purchase_confirm_us2();
        g_previous_pad_pressed = (int)g_pad_state.pressed_unmasked;
        if (g_level_vendor_state[0].mode == 0 &&
            *(int *)(((char *)g_level_vendor_state) + 0x144 + g_level_vendor_state[0].selected * 24) == 1) {
            module_l00_call_handler_with_arg_3(*(int *)(((char *)g_level_vendor_state) + 0x140 + g_level_vendor_state[0].selected * 24));
            {
                int selected = *(int *)(((char *)g_level_vendor_state) + 0x140 + g_level_vendor_state[0].selected * 24);
                unsigned int class_index = g_item_slot_to_record[selected];
                module_l00_call_handler_with_arg(g_weapon_l00_table[class_index].icon, 10);
            }
        } else {
            module_l00_call_handler_with_arg_3(0);
        }
        hud_update_record_timers(1);
        if (g_level_vendor_state[0].mode != 2)
            module_call_table_handler(180);
        resident_menus_update_us2();
        break;
    }
    UpdateSoundVoices();
}
