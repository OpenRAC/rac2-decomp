#include "common.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/moby.h"
#include "game/render.h"
#include "structs/vendor.h"

#include "structs/weapon_row.h"
#include "structs/pad.h"
extern VendorState g_vendor_menu_state;
extern int g_item_ammo_counts[];
extern int g_player_bolts __attribute__((sda));
extern int g_shop_max_purchase_count __attribute__((sda));
extern int g_shop_left_hold_timer __attribute__((sda));
extern int g_shop_right_hold_timer __attribute__((sda));
extern int g_shop_prev_buttons __attribute__((sda));
extern volatile PadState g_pad_state;
extern void shop_build_vendor_weapon_list(int);
extern int help_start_entry(int);
extern void script_queue_hint_for_event(int);
extern void level_forward_pair(int, int);
extern void PrepareVendorSelectionPreview_pal(void);
#define ROW (g_vendor_menu_state.rows.items[g_vendor_menu_state.selected])
#define BUTTONS (g_pad_state.buttons)
extern int ref_PAL_002F9898_00(int, int);

/* Runs the buy dialog in the vendor screen: works out how many the player can afford, reads the buttons, and completes or cancels the purchase. */
void VendorPurchaseDialogUpdate_pal(int *cancel, int *confirm)
{
    WeaponRow help_record;
    int item, special, used;
    if (g_vendor_menu_state.buy_step == 1) {
        {
            WeaponRow *record = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows.items[g_vendor_menu_state.selected].item]];
            if (record->round_price) g_shop_max_purchase_count = g_player_bolts / record->round_price;
            else g_shop_max_purchase_count = 0;
        }
        {
            int *ammo = &g_item_ammo_counts[ROW.item];
            WeaponRow *record = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows.items[g_vendor_menu_state.selected].item]];
            int room = record->max_ammo - *ammo;
            if (g_shop_max_purchase_count > room) g_shop_max_purchase_count = room;
        }
        *cancel = 0;
        *confirm = 0;
        if (ROW.is_ammo == 1 && g_item_ammo_counts[ROW.item] >= g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows.items[g_vendor_menu_state.selected].item]].max_ammo) {
            PlayMobySound(2, 17, g_vendor_menu_state.moby);
        } else if (ROW.is_ammo == 1) {
            WeaponRow *record = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows.items[g_vendor_menu_state.selected].item]];
            if (g_player_bolts < record->round_price) PlayMobySound(2, 17, g_vendor_menu_state.moby);
            else *confirm = 1;
        } else if (g_player_bolts < GetSelectedShopItemPrice()) {
            PlayMobySound(2, 0, g_vendor_menu_state.moby);
        }
        g_vendor_menu_state.buy_step = 2;
    } else if (g_vendor_menu_state.buy_step == 2) {
        if (*confirm == 1) {
            if (((volatile int)g_pad_state.pressed_unmasked & PAD_LEFT) || (g_shop_left_hold_timer >= 16 && !(g_shop_left_hold_timer & 7)) || g_shop_left_hold_timer >= 48) {
                if (g_shop_max_purchase_count >= 2) {
                    --g_shop_max_purchase_count;
                    if (!(g_shop_left_hold_timer & 3) || g_shop_left_hold_timer < 16)
                        PlayMobySound(1, 17, g_vendor_menu_state.moby);
                }
            }
            if (((volatile int)g_pad_state.pressed_unmasked & PAD_RIGHT) || (g_shop_right_hold_timer >= 16 && !(g_shop_right_hold_timer & 7)) || g_shop_right_hold_timer >= 48) {
                WeaponRow *record = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows.items[g_vendor_menu_state.selected].item]];
                if (record->round_price) {
                    int max = g_player_bolts / record->round_price;
                    int left = record->max_ammo - g_item_ammo_counts[ROW.item];
                    if (left < max) max = left;
                    if (g_shop_max_purchase_count < max) {
                        ++g_shop_max_purchase_count;
                        if (!(g_shop_right_hold_timer & 3) || g_shop_right_hold_timer < 16)
                            PlayMobySound(1, 17, g_vendor_menu_state.moby);
                    }
                }
            }
        }
        if (((volatile int)g_pad_state.pressed_unmasked & PAD_TRIANGLE) && !(g_shop_prev_buttons & 16)) {
            *cancel = 0;
            g_vendor_menu_state.buy_step = 4;
        } else if (((volatile int)g_pad_state.pressed_unmasked & PAD_CROSS) && !(g_shop_prev_buttons & 64)) {
            *cancel = 1;
            g_vendor_menu_state.buy_step = 4;
        }
    } else if (g_vendor_menu_state.buy_step == 4) {
        if (*cancel == 1) {
            int cost;
            WeaponRow *gate;
            if (ROW.is_ammo == 1) {
                WeaponRow *record = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows.items[g_vendor_menu_state.selected].item]];
                cost = record->round_price * g_shop_max_purchase_count;
            } else cost = GetSelectedShopItemPrice();
            if (g_player_bolts < cost && g_item_ammo_counts[ROW.item] >= (gate = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows.items[g_vendor_menu_state.selected].item]])->max_ammo) {
                PlayMobySound(0, 17, g_vendor_menu_state.moby);
            } else if (ROW.is_ammo == 1) {
                int *ammo = &g_item_ammo_counts[ROW.item];
                WeaponRow *record = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows.items[g_vendor_menu_state.selected].item]];
                int total;
                if (*ammo < record->max_ammo) {
                    total = record->round_price * g_shop_max_purchase_count;
                    if (g_player_bolts >= total) {
                        if (*ammo > record->max_ammo) *ammo = record->max_ammo;
                        used = g_shop_max_purchase_count;
                        used -= ref_PAL_002F9898_00(ROW.item, used);
                        {
                            WeaponRow *record = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows.items[g_vendor_menu_state.selected].item]];
                            total = record->round_price * used;
                            g_player_bolts -= total;
                        }
                        shop_build_vendor_weapon_list(0);
                        shop_set_message_text(GetLocalizedString(0xBDC));
                        PlayMobySound(7, 17, g_vendor_menu_state.moby);
                    } else {
                        shop_set_message_text(GetLocalizedString(0xBDD));
                        PlayMobySound(0, 17, g_vendor_menu_state.moby);
                    }
                } else PlayMobySound(0, 17, g_vendor_menu_state.moby);
            } else {
                int price = GetSelectedShopItemPrice();
                if (g_player_bolts >= price) {
                    item = ROW.item;
                    help_unlock_entry(item);
                    if (ROW.is_upgrade) {
                        special = 0;
                        switch (ROW.item) {
                        case 12: case 14: case 17: case 18: case 53: special = 1; break;
                        }
                        if (special) {
                            VendorState *shop = &g_vendor_menu_state;
                            VendorItemRow *rows = shop->rows.items;
                            if (help_copy_record_at_depth(&help_record, rows[shop->selected].item, 1) && help_record.round_price)
                                g_item_ammo_counts[rows[shop->selected].item] = help_record.max_ammo;
                        } else {
                            VendorState *shop = &g_vendor_menu_state;
                            VendorItemRow *rows = shop->rows.items;
                            if (help_copy_record_at_depth(&help_record, rows[shop->selected].item, 2) && help_record.round_price)
                                g_item_ammo_counts[rows[shop->selected].item] = help_record.max_ammo;
                        }
                    }
                    if (item != 31 && item != 61) moby_handle_request_slot_state(item);
                    g_vendor_menu_state.bought_item = item;
                    if (ROW.is_upgrade) help_start_entry(ROW.item);
                    script_queue_hint_for_event(g_vendor_menu_state.bought_item);
                    g_player_bolts -= price;
                    shop_build_vendor_weapon_list(0);
                    if (g_vendor_menu_state.ammo_hud != -1) set_animation_parameter(g_vendor_menu_state.ammo_hud, 0);
                    g_vendor_menu_state.ammo_hud = -1;
                    if (ROW.is_ammo == 1) level_forward_pair(ROW.item, 0xE4E1C0);
                    else if (g_vendor_menu_state.selected > g_vendor_menu_state.row_count - 1) g_vendor_menu_state.selected = g_vendor_menu_state.row_count - 1;
                    shop_set_message_text(GetLocalizedString(0xBDC));
                    PlayMobySound(7, 17, g_vendor_menu_state.moby);
                } else {
                    shop_set_message_text(GetLocalizedString(0xBDD));
                    PlayMobySound(0, 17, g_vendor_menu_state.moby);
                }
            }
        } else PlayMobySound(0, 17, g_vendor_menu_state.moby);
        g_vendor_menu_state.buy_step = 0;
        PrepareVendorSelectionPreview_pal();
    }
}
