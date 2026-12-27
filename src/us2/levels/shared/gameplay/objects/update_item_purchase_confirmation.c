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

/* Purchase confirmation states of the shop menu. Needs -G64 (gp-relative runtime menu parameters). */
extern VendorState g_vendor_menu_state_l00;
/* Retail rereads this byte between its bit test and update at 003742B0/003742C4. */
extern unsigned char g_weapon_mods_owned[] MACRO_ADDR;
/* Runtime menu parameters; the element count belongs to the selected menu. */
extern int g_spawn_second_mode_table[] SDATA(D_L00_001AD4F0);
extern void ref_L00_00373F48_00(void);
extern int level_try_spend_counter(int);
extern void level_spawn_on_second_mode(int);
extern void BuildShopChannelList(void);
extern void PrepareVendorSelectionPreview_us2(void);

void UpdateItemPurchaseConfirmation_us2(int *answer) {
    int cost = g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.selected].price;
    int state = g_vendor_menu_state_l00.buy_step;
    int category;
    int group;
    int enabled;
    if (state == 1) {
        if (*(int *)((char *)&g_vendor_menu_state_l00 + 0x740) != 0) {
            ref_L00_00373F48_00();
            g_vendor_menu_state_l00.buy_step = 2;
        } else g_vendor_menu_state_l00.buy_step = 0;
    } else if (state == 2) {
        if (g_pad_state.pressed_unmasked & PAD_TRIANGLE) {
            *answer = 0;
            g_vendor_menu_state_l00.buy_step = 4;
        } else if (g_pad_state.pressed_unmasked & PAD_CROSS)
            g_vendor_menu_state_l00.buy_step = 3;
    } else if (state == 3) {
        *answer = 0;
        if (save_count_items_above_baseline() < cost) {
            PlayMobySound(2, 17, *(char **)((char *)&g_vendor_menu_state_l00 + 0x28));
            g_vendor_menu_state_l00.buy_step = 4;
        } else {
            int g = g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.selected].item;
            int c = g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.selected].mod;
            if ((unsigned long)g_weapon_mods_owned[g] & ((1 << (c * 2)) & 255UL)) *answer = 0;
            else *answer = 1;
            g_vendor_menu_state_l00.buy_step = 4;
        }
    } else if (state == 4) {
        if (*answer != 0) {
        if (save_count_items_above_baseline() >= cost) {
            shop_set_message_text((void *)GetLocalizedString(0x2c61));
            PlayMobySound(7, 17, *(char **)((char *)&g_vendor_menu_state_l00 + 0x28));
            level_try_spend_counter(cost);
            level_spawn_on_second_mode(g_spawn_second_mode_table[g_vendor_menu_state_l00.selected]);
            category = g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.selected].mod;
            group = g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.selected].item;
            switch (category) {
            case 0: enabled = (&g_weapon_table_l00[g_item_slot_to_record[group]])->mod_prices[0]; break;
            case 1: enabled = (&g_weapon_table_l00[g_item_slot_to_record[group]])->mod_prices[1]; break;
            case 2: enabled = (&g_weapon_table_l00[g_item_slot_to_record[group]])->mod_prices[2]; break;
            default: enabled = 0; break;
            }
            if (enabled) { int t = (1 << (category * 2)) | g_weapon_mods_owned[group]; g_weapon_mods_owned[group] = t; }
            {
            int category2 = g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.selected].mod;
            int group2 = g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.selected].item;
            int enabled2;
            switch (category2) {
            case 0: enabled2 = (&g_weapon_table_l00[g_item_slot_to_record[group2]])->mod_prices[0]; break;
            case 1: enabled2 = (&g_weapon_table_l00[g_item_slot_to_record[group2]])->mod_prices[1]; break;
            case 2: enabled2 = (&g_weapon_table_l00[g_item_slot_to_record[group2]])->mod_prices[2]; break;
            default: enabled2 = 0; break;
            }
            if (enabled2) {
                unsigned long m = (1 << (category2 * 2)) & 255UL;
                if ((unsigned long)g_weapon_mods_owned[group2] & m) {
                    int t = (1 << (category2 * 2 + 1)) | g_weapon_mods_owned[group2];
                    g_weapon_mods_owned[group2] = t;
                }
            }
            }
            BuildShopChannelList();
        } else {
            shop_set_message_text((void *)GetLocalizedString(0x2c62));
            PlayMobySound(0, 17, *(char **)((char *)&g_vendor_menu_state_l00 + 0x28));
        }
        } else PlayMobySound(0, 17, *(char **)((char *)&g_vendor_menu_state_l00 + 0x28));
        g_vendor_menu_state_l00.buy_step = 0;
        PrepareVendorSelectionPreview_us2();
    }
}
