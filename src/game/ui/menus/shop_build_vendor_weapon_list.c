#include "common.h"
#include "enums/item_id.h"
#include "structs/weapon_row.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "structs/vendor.h"
#include "game/text.h"

extern VendorState g_vendor_menu_state;
/* Through a pointer, so the slot index is evaluated before the table's address. */
extern unsigned char g_vendor_item_list[] MACRO_ADDR;
extern unsigned char g_item_owned_flags[] MACRO_ADDR;
extern int g_vendor_price_table[][5];

/* Returns 1 for item ids 12, 14, 17, 18 and 53, which qualify for the vendor's upgrade test with
   a single step left, otherwise 0. */
static __inline__ int menu6608Special(int id)
{
    int special = 0;
    switch (id) {
    case 12: case 14: case 17: case 18: case 53:
        special = 1;
    }
    return special;
}
#define MENU6608_TYPE_OK(type, id) ((type) >= 2 || ((type) == 1 && menu6608Special(id)))
/* Tells whether the item has at least two entries after the head of its chain (one is enough for
   the special items); the chain is probably its upgrade levels. */
static __inline__ int menu6608TypeOk(int id)
{
    int chain_length = weapon_count_levels(id);
    if (MENU6608_TYPE_OK(chain_length, id)) return 1;
    return 0;
}
/* Tells whether the vendor may offer an upgrade for the item: its weapon record is active, its
   chain is long enough and it is not item 16. */
static __inline__ int menu6608CanUpgrade(int id)
{
    int eligible = 0;
    int result;
    if ((&g_weapon_table[g_item_slot_to_record[id]])->is_weapon) {
        result = menu6608TypeOk(id);
    } else {
        result = 0;
    }
    if (result) eligible = id != 16;
    return eligible;
}
/* Tells whether the item's weapon record is active and its level byte has reached 2 (1 for the
   special items), in which case no upgrade is listed; the byte is probably the upgrade level. */
static __inline__ int menu6608HasType(int id)
{
    WeaponRow *item = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[id]];
    if (item->is_weapon && MENU6608_TYPE_OK(item->level, id)) return 1;
    return 0;
}

/* Builds the vendor's weapon and upgrade list: which weapons can be bought, upgraded or refilled with ammo. Removes duplicate entries at the end. */
void shop_build_vendor_weapon_list(int hideUnowned)
{
    int list_len, id;

    if (is_challenge_mode()) {
        int i;
        for (i = 0; i < 56; i++) {
            if (i != ITEM_WRENCH && (&g_weapon_table[g_item_slot_to_record[i]])->is_weapon)
                vendor_list_add_item(i);
        }
    }
    for (list_len = 0; list_len < 32; list_len++) {
        if (g_vendor_item_list[list_len] == 255) break;
    }
    g_vendor_menu_state.row_count = 0;
    if (!g_vendor_menu_state.is_gadgetron) {
        int i;
        for (i = 0; i < list_len; i++) {
            if (g_vendor_item_list[i] == 255) continue;
            id = g_vendor_item_list[i] & 63;
            if (g_item_owned_flags[id] && menu6608CanUpgrade(id) && !menu6608HasType(id) && (&g_weapon_table[g_item_slot_to_record[id]])->xp_next <= 0 && is_challenge_mode()) {
                int classId = (&g_weapon_table[g_item_slot_to_record[id]])->moby_class[0];
                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].item = id;
                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].is_ammo = 0;
                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].is_free = 0;
                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].unk_0C = 0xCDB;
                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].oclass = classId;
                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].is_upgrade = 1;
                g_vendor_menu_state.row_count++;
            }
            if (g_vendor_item_list[i] & 64) {
                if ((&g_weapon_table[g_item_slot_to_record[id]])->round_price) {
                    int classId;
                    g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].item = id;
                    classId = (&g_weapon_table[g_item_slot_to_record[id]])->moby_class[0];
                    g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].is_ammo = 1;
                    g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].unk_0C = 0xCDB;
                    g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].is_free = 0;
                    g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].oclass = classId;
                    g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].is_upgrade = 0;
                    g_vendor_menu_state.row_count++;
                }
            } else if (!hideUnowned && !g_item_owned_flags[id]) {
                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].item = id;
                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].is_ammo = 0;
                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].is_free = 0;
                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].unk_0C = 0xCDB;
                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].oclass = (id == ITEM_CLANK_ZAPPER || id == 73) ? 601 : (&g_weapon_table[g_item_slot_to_record[id]])->moby_class[0];
                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].is_upgrade = 0;
                g_vendor_menu_state.row_count++;
            }
        }
        {
            int id;
            for (id = 0; id < 56; id++) {
                int eligible;
                if (!(&g_weapon_table[g_item_slot_to_record[id]])->is_weapon || !g_item_owned_flags[id]) continue;
                eligible = 0;
                if (menu6608TypeOk(id)) eligible = id != ITEM_SHEEPINATOR;
                if (eligible) {
                    if (!menu6608HasType(id)) {
                        if ((&g_weapon_table[g_item_slot_to_record[id]])->xp_next <= 0 && is_challenge_mode()) {
                            int j;
                            for (j = 0; j < g_vendor_menu_state.row_count; j++)
                                if (g_vendor_menu_state.rows.items[j].item == id) break;
                            if (j < g_vendor_menu_state.row_count && g_vendor_menu_state.rows.items[j].is_upgrade) continue;
                            {
                                int classId = (&g_weapon_table[g_item_slot_to_record[id]])->moby_class[0];
                                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].item = id;
                                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].is_ammo = 0;
                                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].is_free = 0;
                                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].unk_0C = 0xCDB;
                                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].oclass = classId;
                                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].is_upgrade = 1;
                                g_vendor_menu_state.row_count++;
                            }
                        }
                    }
                }
                if (g_item_owned_flags[id] && (&g_weapon_table[g_item_slot_to_record[id]])->round_price) {
                    int j;
                    for (j = 0; j < g_vendor_menu_state.row_count; j++)
                        if (g_vendor_menu_state.rows.items[j].item == id) break;
                    if (j < g_vendor_menu_state.row_count && !g_vendor_menu_state.rows.items[j].is_upgrade) continue;
                    {
                        int price = g_vendor_price_table[id][0];
                        int classId = (&g_weapon_table[g_item_slot_to_record[id]])->moby_class[0];
                        g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].item = id;
                        g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].is_ammo = 1;
                        g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].is_free = 0;
                        g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].unk_0C = price;
                        g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].oclass = classId;
                        g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].is_upgrade = 0;
                        g_vendor_menu_state.row_count++;
                    }
                }
            }
        }
    } else {
        int id;
        for (id = 0; id < 56; id++) {
            if (id != ITEM_BOMB_GLOVE && id != ITEM_TESLA_CLAW && id != ITEM_VISIBOMB && id != ITEM_DECOY_GLOVE && id != ITEM_WALLOPER && id != ITEM_RYNO_II) continue;
            {
                int owned = g_item_owned_flags[id];
                int price, classId;
                if (owned && !(&g_weapon_table[g_item_slot_to_record[id]])->round_price) continue;
                price = g_vendor_price_table[id][0];
                classId = (&g_weapon_table[g_item_slot_to_record[id]])->moby_class[0];
                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].item = id;
                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].is_free = 0;
                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].unk_0C = price;
                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].oclass = classId;
                g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].is_upgrade = 0;
                if (!owned) g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].is_ammo = 0;
                else g_vendor_menu_state.rows.items[g_vendor_menu_state.row_count].is_ammo = 1;
                g_vendor_menu_state.row_count++;
            }
        }
        shop_mark_bought_special_items_owned();
    }
    {
        int i, j, k, changed;
        int id0, kind0, upgrade0;
        do {
            changed = 0;
            for (i = 0; i < g_vendor_menu_state.row_count - 1; i++) {
                id0 = g_vendor_menu_state.rows.items[i].item;
                kind0 = g_vendor_menu_state.rows.items[i].is_ammo;
                upgrade0 = g_vendor_menu_state.rows.items[i].is_upgrade;
                for (j = i + 1; j < g_vendor_menu_state.row_count; j++) {
                    if (g_vendor_menu_state.rows.items[j].item == id0 && g_vendor_menu_state.rows.items[j].is_ammo == kind0 && g_vendor_menu_state.rows.items[j].is_upgrade == upgrade0) {
                        changed = 1;
                        for (k = j; k < g_vendor_menu_state.row_count - 1; k++) {
                            g_vendor_menu_state.rows.items[k].item = g_vendor_menu_state.rows.items[k + 1].item;
                            g_vendor_menu_state.rows.items[k].is_ammo = g_vendor_menu_state.rows.items[k + 1].is_ammo;
                            g_vendor_menu_state.rows.items[k].is_free = g_vendor_menu_state.rows.items[k + 1].is_free;
                            g_vendor_menu_state.rows.items[k].unk_0C = g_vendor_menu_state.rows.items[k + 1].unk_0C;
                            g_vendor_menu_state.rows.items[k].oclass = g_vendor_menu_state.rows.items[k + 1].oclass;
                            g_vendor_menu_state.rows.items[k].is_upgrade = g_vendor_menu_state.rows.items[k + 1].is_upgrade;
                        }
                    }
                    if (changed) {
                        i = g_vendor_menu_state.row_count;
                        j = i;
                        g_vendor_menu_state.row_count--;
                    }
                }
            }
        } while (changed);
    }
}
