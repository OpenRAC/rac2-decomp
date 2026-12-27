#include "common.h"
#include "globals/page_preview.h"

extern int menu_update_entry_states(int *);
extern int menu_list_active_entries(unsigned int, unsigned int, unsigned int, int);
extern int g_selected_map_index;
extern PagePreview g_page_preview;
extern int g_level_page_entry_value[];

/* Sets up a preview of the selected entry by loading its two data words from the tables. */
int mission_list_enter_us2(int *object)
{
    menu_update_entry_states(object);
    *(int *)((char *)object + 0xA0) = menu_list_active_entries(0x70000000, 0, 0x70000100, 1);
    {
        char *base = (char *)object + 0x30;
        int index = g_selected_map_index;

        if (*(int *)(base + (index << 2)) != -1) {
            g_page_preview.timer = -0x240;
            g_page_preview.item = *(int *)(0x70000000 + 4 * *(int *)(base + (index << 2)));
            *(int *)g_level_page_entry_value = *(int *)(0x70000100 + 4 * *(int *)(base + (index << 2)));
        }
    }
    *(int *)((char *)object + 0xA4) = 0;
    return 0;
}
