#include "include_asm.h"

#include "common.h"
#include "structs/weapon_row.h"
#include "structs/pad.h"
typedef struct { int item, kind, c, d, e, special; } PurchaseRow;
typedef struct {
    char pad0[0x28]; void *moby;
    char pad2C[0x3C]; int last;
    char pad6C[0xC]; int handle, unused, index, state;
    char pad88[0xB8]; PurchaseRow rows[64]; int count;
} PurchaseState;
typedef struct { char pad0[0x88]; unsigned short price; char pad8A[4]; unsigned short capacity; char pad90[0x50]; } PurchaseItem;
extern PurchaseState g_vendor_menu_state;
extern WeaponRow g_weapon_table[];
extern u8 g_item_slot_to_record[];
extern int g_item_ammo_counts[];
extern int g_player_bolts __attribute__((sda));
extern int g_shop_max_purchase_count __attribute__((sda));
extern int g_shop_left_hold_timer __attribute__((sda));
extern int g_shop_right_hold_timer __attribute__((sda));
extern int g_shop_prev_buttons __attribute__((sda));
extern volatile PadState g_pad_state;
extern int GetSelectedShopItemPrice(void);
extern void shop_build_vendor_weapon_list(int);
extern int PlayMobySound(int, int, void *);
extern int stub_empty_7(int, int);
extern char *GetLocalizedString(int);
extern void shop_set_message_text(int);
extern void help_unlock_entry(int);
extern int help_copy_record_at_depth(void *, int, int);
extern int moby_handle_request_slot_state(int);
extern int help_start_entry(int);
extern void script_queue_hint_for_event(int);
extern void set_animation_parameter(int, int);
extern void level_forward_pair(int, int);
extern void PrepareVendorSelectionPreview_pal(void);
#define ROW (D_0021F240.rows[D_0021F240.index])
#define BUTTONS (D_00138180.buttons)
extern int ref_PAL_002F9898_00(int, int);

/* Runs the buy dialog in the vendor screen: works out how many the player can afford, reads the buttons, and completes or cancels the purchase. */
void VendorPurchaseDialogUpdate_pal(int *cancel, int *confirm)
{
    PurchaseItem help_record;
    int item, special, used;
    if (g_vendor_menu_state.state == 1) {
        {
            PurchaseItem *record = (PurchaseItem *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows[g_vendor_menu_state.index].item]];
            if (record->price) g_shop_max_purchase_count = g_player_bolts / record->price;
            else g_shop_max_purchase_count = 0;
        }
        {
            int *ammo = &g_item_ammo_counts[ROW.item];
            PurchaseItem *record = (PurchaseItem *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows[g_vendor_menu_state.index].item]];
            int room = record->capacity - *ammo;
            if (g_shop_max_purchase_count > room) g_shop_max_purchase_count = room;
        }
        *cancel = 0;
        *confirm = 0;
        if (ROW.kind == 1 && g_item_ammo_counts[ROW.item] >= g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows[g_vendor_menu_state.index].item]].max_ammo) {
            PlayMobySound(2, 17, g_vendor_menu_state.moby);
        } else if (ROW.kind == 1) {
            PurchaseItem *record = (PurchaseItem *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows[g_vendor_menu_state.index].item]];
            if (g_player_bolts < record->price) PlayMobySound(2, 17, g_vendor_menu_state.moby);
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
                PurchaseItem *record = (PurchaseItem *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows[g_vendor_menu_state.index].item]];
                if (record->price) {
                    int max = g_player_bolts / record->price;
                    int left = record->capacity - g_item_ammo_counts[ROW.item];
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
            PurchaseItem *gate;
            if (ROW.kind == 1) {
                PurchaseItem *record = (PurchaseItem *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows[g_vendor_menu_state.index].item]];
                cost = record->price * g_shop_max_purchase_count;
            } else cost = GetSelectedShopItemPrice();
            if (g_player_bolts < cost && g_item_ammo_counts[ROW.item] >= (gate = (PurchaseItem *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows[g_vendor_menu_state.index].item]])->capacity) {
                PlayMobySound(0, 17, g_vendor_menu_state.moby);
            } else if (ROW.kind == 1) {
                int *ammo = &g_item_ammo_counts[ROW.item];
                PurchaseItem *record = (PurchaseItem *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows[g_vendor_menu_state.index].item]];
                int total;
                if (*ammo < record->capacity) {
                    total = record->price * g_shop_max_purchase_count;
                    if (g_player_bolts >= total) {
                        if (*ammo > record->capacity) *ammo = record->capacity;
                        used = g_shop_max_purchase_count;
                        used -= ref_PAL_002F9898_00(ROW.item, used);
                        {
                            PurchaseItem *record = (PurchaseItem *)&g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows[g_vendor_menu_state.index].item]];
                            total = record->price * used;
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
                    if (ROW.special) {
                        special = 0;
                        switch (ROW.item) {
                        case 12: case 14: case 17: case 18: case 53: special = 1; break;
                        }
                        if (special) {
                            PurchaseState *shop = &g_vendor_menu_state;
                            PurchaseRow *rows = shop->rows;
                            if (help_copy_record_at_depth(&help_record, rows[shop->index].item, 1) && help_record.price)
                                g_item_ammo_counts[rows[shop->index].item] = help_record.capacity;
                        } else {
                            PurchaseState *shop = &g_vendor_menu_state;
                            PurchaseRow *rows = shop->rows;
                            if (help_copy_record_at_depth(&help_record, rows[shop->index].item, 2) && help_record.price)
                                g_item_ammo_counts[rows[shop->index].item] = help_record.capacity;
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
                    if (ROW.kind == 1) level_forward_pair(ROW.item, 0xE4E1C0);
                    else if (g_vendor_menu_state.index > g_vendor_menu_state.count - 1) g_vendor_menu_state.index = g_vendor_menu_state.count - 1;
                    shop_set_message_text(GetLocalizedString(0xBDC));
                    PlayMobySound(7, 17, g_vendor_menu_state.moby);
                } else {
                    shop_set_message_text(GetLocalizedString(0xBDD));
                    PlayMobySound(0, 17, g_vendor_menu_state.moby);
                }
            }
        } else PlayMobySound(0, 17, g_vendor_menu_state.moby);
        g_vendor_menu_state.state = 0;
        PrepareVendorSelectionPreview_pal();
    }
}
