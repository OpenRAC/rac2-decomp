#include "common.h"
#include "moby_classes.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/save.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/camera.h"
#include "structs/disc_table.h"
#include "structs/vendor.h"
#include "game/render.h"

/* UpdatePurchaseMenuAndPreview_pal, the PAL copy of UpdatePurchaseMenuAndPreview: the same C with two more calls, where the
   arguments 10 and 180 become 8 and 150 at 50 Hz. */

extern VendorState g_vendor_menu_state_l00;
extern float g_shop_sub_menu_flag_l00 __attribute__((sda));
extern int g_frame_counter_first, g_frame_counter_second, g_previous_pad_pressed;
extern DiscTable g_disc_table;
extern short g_load_entry_index NOT_SDA;
extern s16 snd_pump_music_and_disc_read_pal(int);
extern void SwitchCachedDiscAsset_pal(int);
extern void hero_update_frame_2_l00_pal(void);
extern voidUpdateLightingEnvironment (void); extern void game_update_idle_frame_counters_pal(void);
extern int hud_update_record_timers_pal(int);
extern float multiply_global_scale(float);
extern void menu_dispatch_by_mode_pal(void),shop_dispatch_purchase_confirm_pal(void);
extern void ui_set_fixed_weapon_l00(int),ui_show_ammo_l00(int,int);
extern s32 UpdateSoundVoices_pal(void);

/* Advances the purchase menu and its model previews, then runs the shared update. */
void UpdatePurchaseMenuAndPreview_pal(void)
{
    int i, item_id;
    Moby *m;
    float x, y;
    double stick_magnitude;
    float vec[4];

    ForceClaimNotice(6, 0, 1);
    switch (g_vendor_menu_state_l00.step) {
    case 0:
        snd_pump_music_and_disc_read_pal(1);
        g_shop_sub_menu_flag_l00 += 0.1f;
        ui_set_has_fixed_weapon_l00(1);
        if (g_shop_sub_menu_flag_l00 >= 1.0f) {
            g_vendor_menu_state_l00.step = 1;
            g_shop_sub_menu_flag_l00 = 1.0f;
            g_vendor_menu_state_l00.timer = 0;
        }
        break;
    case 2:
        g_shop_sub_menu_flag_l00 += 0.1f;
        ui_set_has_fixed_weapon_l00(0);
        if (g_shop_sub_menu_flag_l00 < 1.0f)
            break;
        g_shop_sub_menu_flag_l00 = 1.0f;
        if (g_vendor_menu_state_l00.draw_ready) {
            g_vendor_menu_state_l00.draw_ready = 0;
            if (g_vendor_menu_state_l00.old_held_item >= 0) {
                item_id = g_disc_table.held_items[g_vendor_menu_state_l00.old_held_item].oclass;
                snd_pump_music_and_disc_read_pal(1);
                LoadClassIntoFreeCacheSlot(item_id);
                snd_pump_music_and_disc_read_pal(1);
                SwitchCachedDiscAsset_pal(item_id);
            } else {
                g_load_entry_index = -1;
            }
        }
        g_vendor_menu_state_l00.timer = 0;
        if (!g_vendor_menu_state_l00.is_portable) {
            game_reset_frame_counters();
            moby_update_visible_objects();
            snd_run_callbacks();
            hero_update_frame_2_l00_pal();
            part_update_all();
        }
        game_mode_end(0, 0);
        hud_update_record_timers_pal(1);
        if (!g_vendor_menu_state_l00.is_portable) {
            cam_set_pose_position(g_vendor_menu_state_l00.camera_pos);
            cam_set_pose_rotation(g_vendor_menu_state_l00.camera_rot.i);
        }
        UpdateLightingEnvironment();
        game_update_idle_frame_counters_pal();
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
        if (g_vendor_menu_state_l00.change_step == 0) {
            g_vendor_menu_state_l00.model_alpha += 3;
            if (g_vendor_menu_state_l00.model_alpha >= 128) {
                g_vendor_menu_state_l00.model_alpha = 128;
                g_vendor_menu_state_l00.change_step = 2;
            }
        } else if (g_vendor_menu_state_l00.change_step == 1) {
            g_vendor_menu_state_l00.model_alpha -= 16;
            g_vendor_menu_state_l00.model_scale *= 0.9f;
            if (g_vendor_menu_state_l00.model_alpha <= 0) {
                g_vendor_menu_state_l00.model_alpha = 0;
                g_vendor_menu_state_l00.change_step = 3;
            }
        }
        if (g_vendor_menu_state_l00.models_ready) {
            for (i = 0; i < g_vendor_menu_state_l00.model_count; i++) {
                float stickScale = 0.0033333334f;
                m = (char *)g_vendor_menu_state_l00.models + i * 256;
                matrix_mul_vec3(m->position, g_vendor_menu_state_l00.model_pos, g_vendor_menu_state_l00.moby->rot_rows[0]);
                FastVecAdd(m->position, m->position, g_vendor_menu_state_l00.moby->position);
                m->scale = m->pclass->scale * g_vendor_menu_state_l00.model_scale;
                if (m->oclass == MOBY_CLASS_SPACESHIP_ATTACHMENT_15)
                    m->alpha = g_vendor_menu_state_l00.model_alpha / 2;
                else
                    m->alpha = g_vendor_menu_state_l00.model_alpha;
                if (g_vendor_menu_state_l00.mode != 2) {
                    m->rot[2] = FastAddRotations(m->rot[2], multiply_global_scale(0.01f));
                } else {
                    x = g_pad_state.analog_unmasked[0] * stickScale;
                    y = g_pad_state.analog_unmasked[1] * stickScale;
                    if (g_vendor_menu_state_l00.stick_turn_timer <= 0) {
                        g_vendor_menu_state_l00.model_turn_x = FastAddRotations(g_vendor_menu_state_l00.model_turn_x,
                            (g_vendor_menu_state_l00.ship_goal_turn[0] - g_vendor_menu_state_l00.model_turn_x) * 0.006666667f);
                        g_vendor_menu_state_l00.model_turn_y = FastAddRotations(g_vendor_menu_state_l00.model_turn_y,
                            (g_vendor_menu_state_l00.ship_goal_turn[1] - g_vendor_menu_state_l00.model_turn_y) * 0.006666667f);
                        g_vendor_menu_state_l00.model_turn_z = FastAddRotations(g_vendor_menu_state_l00.model_turn_z,
                            (g_vendor_menu_state_l00.ship_goal_turn[2] - g_vendor_menu_state_l00.model_turn_z) * 0.006666667f);
                    } else {
                        g_vendor_menu_state_l00.model_turn_z = FastAddRotations(g_vendor_menu_state_l00.model_turn_z, x);
                        g_vendor_menu_state_l00.model_turn_y = FastAddRotations(g_vendor_menu_state_l00.model_turn_y, y);
                    }
                    m->rot[0] = g_vendor_menu_state_l00.model_turn_x;
                    m->rot[1] = g_vendor_menu_state_l00.model_turn_y;
                    m->rot[2] = g_vendor_menu_state_l00.model_turn_z;
                    stick_magnitude = x;
                    if (stick_magnitude < 0.0)
                        stick_magnitude = 0.0 - stick_magnitude;
                    if (stick_magnitude > (double)0.0001f)
                        goto moved;
                    stick_magnitude = y;
                    if (stick_magnitude < 0.0)
                        stick_magnitude = 0.0 - stick_magnitude;
                    if (stick_magnitude > (double)0.0001f) {
                    moved:
                        g_vendor_menu_state_l00.stick_turn_timer = 180;
                    }
                }
                refresh_moby_spatial_bounds(m);
                if (g_vendor_menu_state_l00.mode != 2) {
                    FastVecScale(vec, m, 0.0009765625f);
                    m->position[0] += m->position[0] - vec[0];
                    m->position[1] += m->position[1] - vec[1];
                    refresh_moby_spatial_bounds(m);
                }
            }
            if (g_vendor_menu_state_l00.stick_turn_timer > 0)
                g_vendor_menu_state_l00.stick_turn_timer--;
        }
        if (g_vendor_menu_state_l00.file_wanted)
            BindVendorPreviewModel();
        else if (g_vendor_menu_state_l00.change_step == 3 && g_vendor_menu_state_l00.buy_step == 0 &&
                 g_vendor_menu_state_l00.row_scroll == 0)
            PrepareVendorSelectionPreview_pal();
        g_vendor_menu_state_l00.timer++;
        menu_dispatch_by_mode_pal();
        shop_dispatch_purchase_confirm_pal();
        g_previous_pad_pressed = g_pad_state.pressed_unmasked;
        if (g_vendor_menu_state_l00.mode == 0 &&
            ((VendorState *)&g_vendor_menu_state_l00)->rows.items[g_vendor_menu_state_l00.selected].is_ammo == 1) {
            ui_set_fixed_weapon_l00(((VendorState *)&g_vendor_menu_state_l00)->rows.items[g_vendor_menu_state_l00.selected].item);
            {
                int selected = ((VendorState *)&g_vendor_menu_state_l00)->rows.items[g_vendor_menu_state_l00.selected].item;
                unsigned int classIndex = g_item_slot_to_record[selected];
                ui_show_ammo_l00(g_weapon_table_l00[classIndex].icon, 8);
            }
        } else {
            ui_set_fixed_weapon_l00(0);
        }
        hud_update_record_timers_pal(1);
        if (g_vendor_menu_state_l00.mode != 2)
            hud_show_bolts_for_l00(150);
        level_run_callbacks();
        break;
    }
    UpdateSoundVoices_pal();
}
