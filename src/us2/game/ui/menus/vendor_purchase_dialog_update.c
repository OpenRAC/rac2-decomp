#include "common.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/moby.h"
#include "game/render.h"

#include "structs/weapon_row.h"
#include "structs/pad.h"
typedef struct { int item, kind, c, d, e, special; } PurchaseRow;
typedef struct {
    char pad0[0x28]; void *moby;
    char pad2C[0x3C]; int last;
    char pad6C[0xC]; int handle, unused, index, state;
    char pad88[0xB8]; PurchaseRow rows[64]; int count;
} PurchaseState;
extern PurchaseState g_vendor_menu_state;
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
extern void PrepareVendorSelectionPreview_us2(void);
#define ROW (g_vendor_menu_state.rows[g_vendor_menu_state.index])
#define BUTTONS (g_pad_state.buttons)
extern int ref_US2_002F97A8_00(int, int);

/* Runs the buy dialog in the vendor screen: works out how many the player can afford, reads the buttons, and completes or cancels the purchase (USA v2.00). */
void VendorPurchaseDialogUpdate_us2(int *cancel, int *confirm)
{
    WeaponRow result;
    int item, special, used;
    if (g_vendor_menu_state.state == 1) {
        {
            WeaponRow *record = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows[g_vendor_menu_state.index].item]];
            if (record->round_price) g_shop_max_purchase_count = g_player_bolts / record->round_price;
            else g_shop_max_purchase_count = 0;
        }
        {
            int *ammo = &g_item_ammo_counts[ROW.item];
            WeaponRow *record = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows[g_vendor_menu_state.index].item]];
            int room = record->max_ammo - *ammo;
            if (g_shop_max_purchase_count > room) g_shop_max_purchase_count = room;
        }
        *cancel = 0;
        *confirm = 0;
        if (ROW.kind == 1 && g_item_ammo_counts[ROW.item] >= g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows[g_vendor_menu_state.index].item]].max_ammo) {
            PlayMobySound(2, 17, g_vendor_menu_state.moby);
        } else if (ROW.kind == 1) {
            WeaponRow *record = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows[g_vendor_menu_state.index].item]];
            if (g_player_bolts < record->round_price) PlayMobySound(2, 17, g_vendor_menu_state.moby);
            else *confirm = 1;
        } else if (g_player_bolts < GetSelectedShopItemPrice()) {
            PlayMobySound(2, 0, g_vendor_menu_state.moby);
        }
        g_vendor_menu_state.state = 2;
    } else if (g_vendor_menu_state.state == 2) {
        if (*confirm == 1) {
            if (((volatile int)g_pad_state.pressed_unmasked & PAD_LEFT) || (g_shop_left_hold_timer >= 16 && !(g_shop_left_hold_timer & 7)) || g_shop_left_hold_timer >= 48) {
                if (g_shop_max_purchase_count >= 2) {
                    --g_shop_max_purchase_count;
                    if (!(g_shop_left_hold_timer & 3) || g_shop_left_hold_timer < 16)
                        PlayMobySound(1, 17, g_vendor_menu_state.moby);
                }
            }
            if (((volatile int)g_pad_state.pressed_unmasked & PAD_RIGHT) || (g_shop_right_hold_timer >= 16 && !(g_shop_right_hold_timer & 7)) || g_shop_right_hold_timer >= 48) {
                WeaponRow *record = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows[g_vendor_menu_state.index].item]];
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
            g_vendor_menu_state.state = 4;
        } else if (((volatile int)g_pad_state.pressed_unmasked & PAD_CROSS) && !(g_shop_prev_buttons & 64)) {
            *cancel = 1;
            g_vendor_menu_state.state = 4;
        }
    } else if (g_vendor_menu_state.state == 4) {
        if (*cancel == 1) {
            int cost;
            WeaponRow *gate;
            if (ROW.kind == 1) {
                WeaponRow *record = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows[g_vendor_menu_state.index].item]];
                cost = record->round_price * g_shop_max_purchase_count;
            } else cost = GetSelectedShopItemPrice();
            if (g_player_bolts < cost && g_item_ammo_counts[ROW.item] >= (gate = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows[g_vendor_menu_state.index].item]])->max_ammo) {
                PlayMobySound(0, 17, g_vendor_menu_state.moby);
            } else if (ROW.kind == 1) {
                int *ammo = &g_item_ammo_counts[ROW.item];
                WeaponRow *record = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows[g_vendor_menu_state.index].item]];
                int total;
                if (*ammo < record->max_ammo) {
                    total = record->round_price * g_shop_max_purchase_count;
                    if (g_player_bolts >= total) {
                        if (*ammo > record->max_ammo) *ammo = record->max_ammo;
                        used = g_shop_max_purchase_count;
                        used -= ref_US2_002F97A8_00(ROW.item, used);
                        {
                            WeaponRow *record = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows[g_vendor_menu_state.index].item]];
                            total = record->round_price * used;
                            g_player_bolts -= total;
                        }
                        shop_build_vendor_weapon_list(0);
                        shop_set_message_text(GetLocalizedString(0x2C61));
                        PlayMobySound(7, 17, g_vendor_menu_state.moby);
                    } else {
                        shop_set_message_text(GetLocalizedString(0x2C62));
                        PlayMobySound(0, 17, g_vendor_menu_state.moby);
                    }
                } else PlayMobySound(0, 17, g_vendor_menu_state.moby);
            } else {
                int price = GetSelectedShopItemPrice();
                if (g_player_bolts >= price) {
                    item = ROW.item;
                    help_unlock_entry(item);
                    if (ROW.special) {
                        special = 0;
                        switch (ROW.item) {
                        case 12: case 14: case 17: case 18: case 53: special = 1; break;
                        }
                        if (special) {
                            PurchaseState *shop = &g_vendor_menu_state;
                            PurchaseRow *rows = shop->rows;
                            if (help_copy_record_at_depth(&result, rows[shop->index].item, 1) && result.round_price)
                                g_item_ammo_counts[rows[shop->index].item] = result.max_ammo;
                        } else {
                            PurchaseState *shop = &g_vendor_menu_state;
                            PurchaseRow *rows = shop->rows;
                            if (help_copy_record_at_depth(&result, rows[shop->index].item, 2) && result.round_price)
                                g_item_ammo_counts[rows[shop->index].item] = result.max_ammo;
                        }
                    }
                    if (item != 31 && item != 61) moby_handle_request_slot_state(item);
                    g_vendor_menu_state.last = item;
                    if (ROW.special) help_start_entry(ROW.item);
                    script_queue_hint_for_event(g_vendor_menu_state.last);
                    g_player_bolts -= price;
                    shop_build_vendor_weapon_list(0);
                    if (g_vendor_menu_state.handle != -1) set_animation_parameter(g_vendor_menu_state.handle, 0);
                    g_vendor_menu_state.handle = -1;
                    if (ROW.kind == 1) level_forward_pair(ROW.item, 0x112A880);
                    else if (g_vendor_menu_state.index > g_vendor_menu_state.count - 1) g_vendor_menu_state.index = g_vendor_menu_state.count - 1;
                    shop_set_message_text(GetLocalizedString(0x2C61));
                    PlayMobySound(7, 17, g_vendor_menu_state.moby);
                } else {
                    shop_set_message_text(GetLocalizedString(0x2C62));
                    PlayMobySound(0, 17, g_vendor_menu_state.moby);
                }
            }
        } else PlayMobySound(0, 17, g_vendor_menu_state.moby);
        g_vendor_menu_state.state = 0;
        PrepareVendorSelectionPreview_us2();
    }
}
