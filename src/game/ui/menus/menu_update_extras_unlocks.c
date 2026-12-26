#include "common.h"
#include "structs/ui.h"
#include "structs/weapon_row.h"

/* 0xE0-byte class records indexed through D_00139568. */
typedef struct {
    int active;
    char pad04[0x94];
    int requirement[3];
    char pad_a4[0x3C];
} ClassRecord;

typedef struct {
    int text_id;
    int unk04;
    void *data;
    int unk0C;
    int unk10;
} MenuEntry;

typedef struct {
    char header[0x40];
    MenuEntry entries[3];
} Menu;

extern UiState *g_ui;
extern int g_extras_unlock_flag_a __attribute__((sda));
extern int g_extras_unlock_flag_b __attribute__((sda));
extern int g_special_items_unlock_flag __attribute__((sda));
extern u8 g_item_slot_to_record[];
extern unsigned char g_extras_unlocked_flag;
extern unsigned char g_item_owned_flags[] __attribute__((sda));
extern unsigned char g_movie_seen_flags[] __attribute__((sda));
extern WeaponRow g_weapon_table[];
extern Menu g_special_rows;
extern char g_help_rows[], g_options_rows[];
extern char g_page_short_cuts[], g_page_random_stuff[], g_page_first_person[];
extern void tab_screen_set_tables(char *, char *, char *, char *);
extern void tab_screen_switch_tab(char *, int);

/* Works out which Extras sections are unlocked from game progress and fills in the three-entry Extras menu. */
int special_page_enter(void)
{
    int i, j;

    if (g_ui) {
        g_extras_unlock_flag_a = 1;
        g_extras_unlock_flag_b = 1;
        g_special_items_unlock_flag = 1;
        for (i = 0; i < 56; i++) {
            if (g_weapon_table[g_item_slot_to_record[i]].is_weapon && i != 9 && i != 10) {
                if (!g_item_owned_flags[i]) {
                    g_extras_unlock_flag_a = 0;
                    g_extras_unlock_flag_b = 0;
                    g_special_items_unlock_flag = 0;
                } else {
                    for (j = 0; j < 3; j++) {
                        int value;
                        ClassRecord *record;
                        switch (j) {
                        case 0:
                            record = (ClassRecord *)&g_weapon_table[g_item_slot_to_record[i]].is_weapon;
                            value = record->requirement[0];
                            break;
                        case 1:
                            record = (ClassRecord *)&g_weapon_table[g_item_slot_to_record[i]].is_weapon;
                            value = record->requirement[1];
                            break;
                        case 2:
                            record = (ClassRecord *)&g_weapon_table[g_item_slot_to_record[i]].is_weapon;
                            value = record->requirement[2];
                            break;
                        default:
                            value = 0;
                            break;
                        }
                        if (value && !((unsigned long)g_movie_seen_flags[i] & ((1U << (j * 2)) & 255UL))) {
                            g_extras_unlock_flag_b = 0;
                            g_special_items_unlock_flag = 0;
                        }
                    }
                }
            }
        }
        if (!g_extras_unlocked_flag) {
            Menu *menu = &g_special_rows;
            menu->entries[0].text_id = 0x2DC0;
            menu->entries[0].data = 0;
            menu->entries[1].text_id = 0x2DC0;
            menu->entries[1].data = 0;
            menu->entries[2].text_id = 0x2DC0;
            menu->entries[2].data = 0;
        } else {
            Menu *menu = &g_special_rows;
            menu->entries[0].text_id = 0x3202;
            menu->entries[0].data = g_page_short_cuts;
            menu->entries[1].text_id = 0x320C;
            menu->entries[1].data = g_page_random_stuff;
            menu->entries[2].text_id = 0x323F;
            menu->entries[2].data = g_page_first_person;
        }
        tab_screen_set_tables(&g_ui->tab_screen, g_help_rows, g_options_rows, (char *)&g_special_rows);
        tab_screen_switch_tab(&g_ui->tab_screen, 2);
    }
    return 0;
}
