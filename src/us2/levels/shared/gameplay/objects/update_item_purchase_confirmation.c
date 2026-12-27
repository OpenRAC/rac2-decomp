#include "enums/text_id_us2.h"
#include "names.h"
/* UpdateItemPurchaseConfirmation_us2, the USA v2.00 copy of UpdateItemPurchaseConfirmation: the same C, where rename PrepareVendorSelectionPreview becomes PrepareVendorSelectionPreview_us2. */
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/pad.h"
#include "game/save.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/ui.h"
#include "structs/vendor.h"
#include "game/math.h"
#include "game/gameplay.h"

/* Purchase confirmation states of the shop menu. Needs -G64 (gp-relative runtime menu parameters). */
extern VendorState g_vendor_menu_state_l00;
/* Retail rereads this byte between its bit test and update at 003742B0/003742C4. */
extern unsigned char g_weapon_mods_owned[] MACRO_ADDR;
/* Runtime menu parameters; the element count belongs to the selected menu. */
extern int g_spawn_second_mode_table[] SDATA(D_L00_001AD4F0);
extern void stub_nop_2_any(void);
extern void PrepareVendorSelectionPreview_us2(void);

void UpdateItemPurchaseConfirmation_us2(int *confirmed) {
    int cost = g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.selected].price;
    int state = g_vendor_menu_state_l00.buy_step;
    int bought_mod;
    int bought_item;
    int mod_available;
    if (state == 1) {
        if ((&g_vendor_menu_state_l00)->row_count != 0) {
            stub_nop_2_any();
            g_vendor_menu_state_l00.buy_step = 2;
        } else g_vendor_menu_state_l00.buy_step = 0;
    } else if (state == 2) {
        if (g_pad_state.pressed_unmasked & PAD_TRIANGLE) {
            *confirmed = 0;
            g_vendor_menu_state_l00.buy_step = 4;
        } else if (g_pad_state.pressed_unmasked & PAD_CROSS)
            g_vendor_menu_state_l00.buy_step = 3;
    } else if (state == 3) {
        *confirmed = 0;
        if (count_free_platinum_bolts() < cost) {
            PlayMobySound(2, 17, (&g_vendor_menu_state_l00)->moby);
            g_vendor_menu_state_l00.buy_step = 4;
        } else {
            int g = g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.selected].item;
            int mod_index = g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.selected].mod;
            if ((unsigned long)g_weapon_mods_owned[g] & ((1 << (mod_index * 2)) & 255UL)) *confirmed = 0;
            else *confirmed = 1;
            g_vendor_menu_state_l00.buy_step = 4;
        }
    } else if (state == 4) {
        if (*confirmed != 0) {
        if (count_free_platinum_bolts() >= cost) {
            shop_set_message_text((void *)GetLocalizedString(TEXT_THANK_YOU));
            PlayMobySound(7, 17, (&g_vendor_menu_state_l00)->moby);
            spend_platinum_bolts(cost);
            level_spawn_on_second_mode(g_spawn_second_mode_table[g_vendor_menu_state_l00.selected]);
            bought_mod = g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.selected].mod;
            bought_item = g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.selected].item;
            switch (bought_mod) {
            case 0: mod_available = (&g_weapon_table_l00[g_item_slot_to_record[bought_item]])->mod_prices[0]; break;
            case 1: mod_available = (&g_weapon_table_l00[g_item_slot_to_record[bought_item]])->mod_prices[1]; break;
            case 2: mod_available = (&g_weapon_table_l00[g_item_slot_to_record[bought_item]])->mod_prices[2]; break;
            default: mod_available = 0; break;
            }
            if (mod_available) { int new_flags = (1 << (bought_mod * 2)) | g_weapon_mods_owned[bought_item]; g_weapon_mods_owned[bought_item] = new_flags; }
            {
            int checked_mod = g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.selected].mod;
            int checked_item = g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.selected].item;
            int mod_available_again;
            switch (checked_mod) {
            case 0: mod_available_again = (&g_weapon_table_l00[g_item_slot_to_record[checked_item]])->mod_prices[0]; break;
            case 1: mod_available_again = (&g_weapon_table_l00[g_item_slot_to_record[checked_item]])->mod_prices[1]; break;
            case 2: mod_available_again = (&g_weapon_table_l00[g_item_slot_to_record[checked_item]])->mod_prices[2]; break;
            default: mod_available_again = 0; break;
            }
            if (mod_available_again) {
                unsigned long owned_mask = (1 << (checked_mod * 2)) & 255UL;
                if ((unsigned long)g_weapon_mods_owned[checked_item] & owned_mask) {
                    int new_flags = (1 << (checked_mod * 2 + 1)) | g_weapon_mods_owned[checked_item];
                    g_weapon_mods_owned[checked_item] = new_flags;
                }
            }
            }
            BuildShopChannelList();
        } else {
            shop_set_message_text((void *)GetLocalizedString(TEXT_YOU_CANT_AFFORD_THAT));
            PlayMobySound(0, 17, (&g_vendor_menu_state_l00)->moby);
        }
        } else PlayMobySound(0, 17, (&g_vendor_menu_state_l00)->moby);
        g_vendor_menu_state_l00.buy_step = 0;
        PrepareVendorSelectionPreview_us2();
    }
}
