#include "common.h"
#include "structs/menu.h"
#include "structs/ui_us2.h"
#include "structs/weapon_row.h"
#include "structs/pad.h"

typedef struct { char reserved[0x1C4]; int flags; } CallbackMenuState;
extern UiState *g_ui;
extern int snd_play_from_global_bank(int, unsigned int, void *);
extern PadState g_pad_state;
extern int resident_tab_screen_update_alt(int);
extern char *tab_screen_get_selected_entry(void *);
extern void menu_start_action(int);

/* Menu input handler: on confirm, sends the selected entry as a menu action, with the refuse sound when it has no value. */
int special_page_update_us2(void)
{
    struct { short reserved; unsigned short key; int value; } message;
    CallbackMenuState *state = (CallbackMenuState *)&g_pad_state;
    int flags = state->flags;
    int result = 0;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else {
        resident_tab_screen_update_alt(flags);
        if ((state->flags & 0x40) && g_ui != 0) {
            char *data = tab_screen_get_selected_entry(&g_ui->tab_screen);
            message.key = *(unsigned short *)(data + 8);
            message.value = *(int *)(data + 0xC);
            if (message.value == 0)
                snd_play_from_global_bank(5, 0, 0);
            menu_start_action((int)&message);
        }
    }
    return result;
}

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
extern void tab_screen_set_tables_us2(char *, char *, char *, char *);
extern void tab_screen_switch_tab_us2(char *, int);

/* Works out which extras are unlocked (all items owned, all movies seen), fills the third tab table to match and shows its tab. */
int special_page_enter_us2(void)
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
            menu->entries[0].text_id = 0x2C56;
            menu->entries[0].data = 0;
            menu->entries[1].text_id = 0x2C56;
            menu->entries[1].data = 0;
            menu->entries[2].text_id = 0x2C56;
            menu->entries[2].data = 0;
        } else {
            Menu *menu = &g_special_rows;
            menu->entries[0].text_id = 0x3098;
            menu->entries[0].data = g_page_short_cuts;
            menu->entries[1].text_id = 0x30A2;
            menu->entries[1].data = g_page_random_stuff;
            menu->entries[2].text_id = 0x30D5;
            menu->entries[2].data = g_page_first_person;
        }
        tab_screen_set_tables_us2(&g_ui->tab_screen, g_help_rows, g_options_rows, (char *)&g_special_rows);
        tab_screen_switch_tab_us2(&g_ui->tab_screen, 2);
    }
    return 0;
}
