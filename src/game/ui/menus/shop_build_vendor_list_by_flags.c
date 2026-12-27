#include "common.h"
#include "game/save.h"
#include "game/text.h"
#include "structs/vendor.h"

typedef struct { int value[36]; } Table36_7738;
typedef struct { int value[38]; } Table38_7738;
typedef struct { int value[13]; } Table13_7738;
extern Table36_7738 g_vendor_entry_text_ids, g_vendor_entry_ids;
extern Table36_7738 g_vendor_entry_flag_masks, g_vendor_entry_owned_values;
extern Table36_7738 g_vendor_entry_table_a, g_vendor_entry_table_b;
extern Table38_7738 g_vendor_entry_required_skill_points;
extern Table13_7738 g_vendor_entry_special;
extern VendorState g_shop_list_vendor_state;
extern unsigned int g_ship_parts_shown MACRO_ADDR;
/* The initial values of i, j and k are dead; they set gcse's hash table size, which
 * orders the spilled frame addresses in their retail stack slots. */
/* Builds the list of vendor entries to show for this menu mode: entries that are still available by the saved game flags and the player's progress. */
void shop_build_vendor_list_by_flags(void)
{
    Table36_7738 ids = g_vendor_entry_text_ids;
    Table36_7738 extra = g_vendor_entry_ids;
    Table36_7738 masks = g_vendor_entry_flag_masks;
    Table36_7738 expected = g_vendor_entry_owned_values;
    Table36_7738 a = g_vendor_entry_table_a;
    Table38_7738 limits = g_vendor_entry_required_skill_points;
    Table13_7738 special = g_vendor_entry_special;
    Table36_7738 b = g_vendor_entry_table_b;
    int selected[20];
    int count = 0, i = 0, k = 0;
    int progress = count_skill_points();
    if (((g_ship_parts_shown & masks.value[0]) >> 4) == 0) selected[count++] = 0;
    if (((g_ship_parts_shown & masks.value[2]) >> 6) == 0) selected[count++] = 2;
    switch ((g_ship_parts_shown & masks.value[3]) >> 7) {
    case 0: selected[count++] = 3; break;
    case 1: selected[count++] = 4; break;
    }
    if (((g_ship_parts_shown & masks.value[5]) >> 9) == 0) selected[count++] = 6;
    switch ((g_ship_parts_shown & masks.value[7]) >> 10) {
    case 0: selected[count++] = 7; break;
    case 1: selected[count++] = 8; break;
    }
    switch ((g_ship_parts_shown & masks.value[9]) >> 14) {
    case 0: selected[count++] = 9; break;
    case 1: selected[count++] = 10; break;
    }
    if (((g_ship_parts_shown & masks.value[11]) >> 12) == 0) selected[count++] = 11;
    if (((g_ship_parts_shown & masks.value[12]) >> 13) == 0) selected[count++] = 12;
    g_shop_list_vendor_state.row_count = 0;
    for (i = 0; i < count; i++) {
        k = selected[i];
        g_shop_list_vendor_state.rows.ship_parts[g_shop_list_vendor_state.row_count].price = b.value[k];
        g_shop_list_vendor_state.rows.ship_parts[g_shop_list_vendor_state.row_count].icon_frame = a.value[k];
        g_shop_list_vendor_state.rows.ship_parts[g_shop_list_vendor_state.row_count].name = GetLocalizedString(ids.value[k]);
        g_shop_list_vendor_state.rows.ship_parts[g_shop_list_vendor_state.row_count].text = extra.value[k];
        g_shop_list_vendor_state.rows.ship_parts[g_shop_list_vendor_state.row_count].mask = masks.value[k];
        g_shop_list_vendor_state.rows.ship_parts[g_shop_list_vendor_state.row_count].bits = expected.value[k];
        g_shop_list_vendor_state.rows.ship_parts[g_shop_list_vendor_state.row_count].part = special.value[k];
        g_shop_list_vendor_state.row_count++;
    }
    {
        int j = 0;
        for (j = 13; j < 36; j++) {
            if ((masks.value[j] & g_ship_parts_shown) != expected.value[j] && progress >= limits.value[j]) {
                g_shop_list_vendor_state.rows.ship_parts[g_shop_list_vendor_state.row_count].price = b.value[j];
                g_shop_list_vendor_state.rows.ship_parts[g_shop_list_vendor_state.row_count].icon_frame = a.value[j];
                g_shop_list_vendor_state.rows.ship_parts[g_shop_list_vendor_state.row_count].name = GetLocalizedString(ids.value[j]);
                g_shop_list_vendor_state.rows.ship_parts[g_shop_list_vendor_state.row_count].text = ids.value[j];
                g_shop_list_vendor_state.rows.ship_parts[g_shop_list_vendor_state.row_count].mask = masks.value[j];
                g_shop_list_vendor_state.rows.ship_parts[g_shop_list_vendor_state.row_count].bits = expected.value[j];
                g_shop_list_vendor_state.row_count++;
            }
        }
    }
}
