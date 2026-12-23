#include "common.h"

typedef struct { int value[36]; } Table36_7738;
typedef struct { int value[38]; } Table38_7738;
typedef struct { int value[13]; } Table13_7738;
extern Table36_7738 g_vendor_entry_text_ids, g_vendor_entry_ids;
extern Table36_7738 g_vendor_entry_flag_masks, g_vendor_entry_owned_values;
extern Table36_7738 ref_L00_002F7738_04, ref_L00_002F7738_07;
extern Table38_7738 g_vendor_entry_required_skill_points;
extern Table13_7738 ref_L00_002F7738_06;
typedef struct { int a, b, mask, expected, extra; char *text; int id; } Entry_7738;
typedef struct { char pad[0x140]; Entry_7738 entries[54]; char tail[24]; int count; } State_7738;
extern State_7738 g_localized_entry_list;
extern unsigned int g_equipment_bits MACRO_ADDR;
extern int save_count_nonzero_flags(void);
extern char *GetLocalizedString(int);
/* The initial values of i, j and k are dead; they set gcse's hash table size, which
 * orders the spilled frame addresses in their retail stack slots. */
/* Builds the list of vendor entries to show for this menu mode: entries that are still available by the saved game flags and the player's progress. */
void shop_build_vendor_list_by_flags(void)
{
    Table36_7738 ids = g_vendor_entry_text_ids;
    Table36_7738 extra = g_vendor_entry_ids;
    Table36_7738 masks = g_vendor_entry_flag_masks;
    Table36_7738 expected = g_vendor_entry_owned_values;
    Table36_7738 a = ref_L00_002F7738_04;
    Table38_7738 limits = g_vendor_entry_required_skill_points;
    Table13_7738 special = ref_L00_002F7738_06;
    Table36_7738 b = ref_L00_002F7738_07;
    int selected[20];
    int count = 0, i = 0, k = 0;
    int progress = save_count_nonzero_flags();
    if (((g_equipment_bits & masks.value[0]) >> 4) == 0) selected[count++] = 0;
    if (((g_equipment_bits & masks.value[2]) >> 6) == 0) selected[count++] = 2;
    switch ((g_equipment_bits & masks.value[3]) >> 7) {
    case 0: selected[count++] = 3; break;
    case 1: selected[count++] = 4; break;
    }
    if (((g_equipment_bits & masks.value[5]) >> 9) == 0) selected[count++] = 6;
    switch ((g_equipment_bits & masks.value[7]) >> 10) {
    case 0: selected[count++] = 7; break;
    case 1: selected[count++] = 8; break;
    }
    switch ((g_equipment_bits & masks.value[9]) >> 14) {
    case 0: selected[count++] = 9; break;
    case 1: selected[count++] = 10; break;
    }
    if (((g_equipment_bits & masks.value[11]) >> 12) == 0) selected[count++] = 11;
    if (((g_equipment_bits & masks.value[12]) >> 13) == 0) selected[count++] = 12;
    g_localized_entry_list.count = 0;
    for (i = 0; i < count; i++) {
        k = selected[i];
        g_localized_entry_list.entries[g_localized_entry_list.count].b = b.value[k];
        g_localized_entry_list.entries[g_localized_entry_list.count].a = a.value[k];
        g_localized_entry_list.entries[g_localized_entry_list.count].text = GetLocalizedString(ids.value[k]);
        g_localized_entry_list.entries[g_localized_entry_list.count].id = extra.value[k];
        g_localized_entry_list.entries[g_localized_entry_list.count].mask = masks.value[k];
        g_localized_entry_list.entries[g_localized_entry_list.count].expected = expected.value[k];
        g_localized_entry_list.entries[g_localized_entry_list.count].extra = special.value[k];
        g_localized_entry_list.count++;
    }
    {
        int j = 0;
        for (j = 13; j < 36; j++) {
            if ((masks.value[j] & g_equipment_bits) != expected.value[j] && progress >= limits.value[j]) {
                g_localized_entry_list.entries[g_localized_entry_list.count].b = b.value[j];
                g_localized_entry_list.entries[g_localized_entry_list.count].a = a.value[j];
                g_localized_entry_list.entries[g_localized_entry_list.count].text = GetLocalizedString(ids.value[j]);
                g_localized_entry_list.entries[g_localized_entry_list.count].id = ids.value[j];
                g_localized_entry_list.entries[g_localized_entry_list.count].mask = masks.value[j];
                g_localized_entry_list.entries[g_localized_entry_list.count].expected = expected.value[j];
                g_localized_entry_list.count++;
            }
        }
    }
}
