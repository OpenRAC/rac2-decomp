#include "common.h"

/* Purchase confirmation states of the shop menu. Needs -G64 (gp-relative runtime menu parameters). */
typedef struct { int value; int pad[3]; } PurchaseRow;
typedef union {
    struct { char pad[0x80]; int index, state; } head;
    struct { char prefix[0x140]; PurchaseRow rows[0]; } category;
    struct { char prefix[0x144]; PurchaseRow rows[0]; } group;
    struct { char prefix[0x148]; PurchaseRow rows[0]; } cost;
} PurchaseModel;
extern PurchaseModel g_purchase_menu_model;
extern char g_pad_state[];
/* Retail rereads this byte between its bit test and update at 003742B0/003742C4. */
extern unsigned char g_movie_seen_flags[] MACRO_ADDR;
extern unsigned char g_item_slot_to_record[];
typedef struct { char pad[0x98]; int flag[3]; char tail[0x3C]; } Metadata;
extern char g_weapon_l00_table[];
/* Runtime menu parameters; the element count belongs to the selected menu. */
extern int g_spawn_second_mode_table[] SDATA(D_L00_001AD4F0);
extern void ref_L00_00373F48_00(void);
extern int save_count_items_above_baseline(void);
extern int PlayMobySound(int, int, char *);
extern char *GetLocalizedString(int);
extern void shop_set_message_text(void *);
extern int level_try_spend_counter(int);
extern void level_spawn_on_second_mode(int);
extern void BuildShopChannelList(void);
extern void PrepareVendorSelectionPreview(void);

/* Handles buying an upgrade in the shop: waits for the player to confirm, charges the bolts and marks the upgrade as owned. */
void UpdateItemPurchaseConfirmation(int *confirmed) {
    PurchaseModel *model = &g_purchase_menu_model;
    int cost = model->cost.rows[model->head.index].value;
    int state = model->head.state;
    int bought_mod;
    int bought_item;
    int mod_available;
    /* States: 1 opens the prompt, 2 waits for a button, 3 checks the price and ownership, 4
       completes the purchase. */
    if (state == 1) {
        if (*(int *)((char *)model + 0x740) != 0) {
            ref_L00_00373F48_00();
            g_purchase_menu_model.head.state = 2;
        } else g_purchase_menu_model.head.state = 0;
    } else if (state == 2) {
        if (*(unsigned int *)(g_pad_state + 0x1C4) & 0x10) {
            *confirmed = 0;
            g_purchase_menu_model.head.state = 4;
        } else if (*(unsigned int *)(g_pad_state + 0x1C4) & 0x40)
            g_purchase_menu_model.head.state = 3;
    } else if (state == 3) {
        *confirmed = 0;
        if (save_count_items_above_baseline() < cost) {
            PlayMobySound(2, 17, *(char **)((char *)model + 0x28));
            g_purchase_menu_model.head.state = 4;
        } else {
            int item = g_purchase_menu_model.group.rows[model->head.index].value;
            int mod_index = g_purchase_menu_model.category.rows[model->head.index].value;
            if ((unsigned long)g_movie_seen_flags[item] & ((1U << (mod_index * 2)) & 255UL)) *confirmed = 0;
            else *confirmed = 1;
            g_purchase_menu_model.head.state = 4;
        }
    } else if (state == 4) {
        if (*confirmed != 0) {
        if (save_count_items_above_baseline() >= cost) {
            shop_set_message_text((void *)GetLocalizedString(0x2DCB));
            PlayMobySound(7, 17, *(char **)((char *)model + 0x28));
            level_try_spend_counter(cost);
            level_spawn_on_second_mode(g_spawn_second_mode_table[model->head.index]);
            bought_mod = g_purchase_menu_model.category.rows[g_purchase_menu_model.head.index].value;
            bought_item = g_purchase_menu_model.group.rows[g_purchase_menu_model.head.index].value;
            switch (bought_mod) {
            case 0: mod_available = ((Metadata *)(g_weapon_l00_table + g_item_slot_to_record[bought_item] * 0xE0))->flag[0]; break;
            case 1: mod_available = ((Metadata *)(g_weapon_l00_table + g_item_slot_to_record[bought_item] * 0xE0))->flag[1]; break;
            case 2: mod_available = ((Metadata *)(g_weapon_l00_table + g_item_slot_to_record[bought_item] * 0xE0))->flag[2]; break;
            default: mod_available = 0; break;
            }
            if (mod_available) { int new_flags = (1 << (bought_mod * 2)) | g_movie_seen_flags[bought_item]; g_movie_seen_flags[bought_item] = new_flags; }
            {
            int checked_mod = g_purchase_menu_model.category.rows[g_purchase_menu_model.head.index].value;
            int checked_item = g_purchase_menu_model.group.rows[g_purchase_menu_model.head.index].value;
            int mod_available_again;
            switch (checked_mod) {
            case 0: mod_available_again = ((Metadata *)(g_weapon_l00_table + g_item_slot_to_record[checked_item] * 0xE0))->flag[0]; break;
            case 1: mod_available_again = ((Metadata *)(g_weapon_l00_table + g_item_slot_to_record[checked_item] * 0xE0))->flag[1]; break;
            case 2: mod_available_again = ((Metadata *)(g_weapon_l00_table + g_item_slot_to_record[checked_item] * 0xE0))->flag[2]; break;
            default: mod_available_again = 0; break;
            }
            if (mod_available_again) {
                unsigned long owned_mask = (1U << (checked_mod * 2)) & 255UL;
                if ((unsigned long)g_movie_seen_flags[checked_item] & owned_mask) {
                    int new_flags = (1 << (checked_mod * 2 + 1)) | g_movie_seen_flags[checked_item];
                    g_movie_seen_flags[checked_item] = new_flags;
                }
            }
            }
            BuildShopChannelList();
        } else {
            shop_set_message_text((void *)GetLocalizedString(0x2DCC));
            PlayMobySound(0, 17, *(char **)((char *)model + 0x28));
        }
        } else PlayMobySound(0, 17, *(char **)((char *)model + 0x28));
        g_purchase_menu_model.head.state = 0;
        PrepareVendorSelectionPreview();
    }
}
