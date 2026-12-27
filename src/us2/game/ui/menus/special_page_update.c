#include "common.h"
#include "enums/item_id.h"
#include "enums/text_id_us2.h"
#include "structs/menu.h"
#include "structs/ui_us2.h"
#include "structs/weapon_row.h"
#include "structs/pad.h"
#include "game/audio.h"
#include "game/ui.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 pad_0A[0x2];
    /* 0x0C */ s32 unk_0C;
} SpecialPageUpdateData;

extern UiState *g_ui;

/* Menu input handler: on confirm, sends the selected entry as a menu action, with the refuse sound when it has no value. */
int special_page_update_us2(void)
{
    struct { short reserved; unsigned short key; int value; } message;
    PadState *state = &g_pad_state;
    int flags = state->pressed_unmasked;
    int result = 0;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else {
        ui_update_tab_screen_2(flags);
        if (((int)state->pressed_unmasked & 0x40) && g_ui != 0) {
            SpecialPageUpdateData *data = tab_screen_get_selected_entry(&g_ui->tab_screen);
            message.key = data->unk_08;
            message.value = data->unk_0C;
            if (message.value == 0)
                snd_play_from_global_bank(5, 0, 0);
            menu_start_action(&message);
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
extern unsigned char g_challenge_mode_count;
extern unsigned char g_item_owned_flags[] __attribute__((sda));
extern unsigned char g_weapon_mods_owned[] __attribute__((sda));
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
            if (g_weapon_table[g_item_slot_to_record[i]].is_weapon && i != ITEM_CLANK_ZAPPER && i != ITEM_WRENCH) {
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
                        if (value && !((unsigned long)g_weapon_mods_owned[i] & ((1 << (j * 2)) & 255UL))) {
                            g_extras_unlock_flag_b = 0;
                            g_special_items_unlock_flag = 0;
                        }
                    }
                }
            }
        }
        if (!g_challenge_mode_count) {
            g_special_rows.entries[0].text_id = TEXT_QUESTION_MARKS;
            g_special_rows.entries[0].data = 0;
            g_special_rows.entries[1].text_id = TEXT_QUESTION_MARKS;
            g_special_rows.entries[1].data = 0;
            g_special_rows.entries[2].text_id = TEXT_QUESTION_MARKS;
            g_special_rows.entries[2].data = 0;
        } else {
            g_special_rows.entries[0].text_id = TEXT_SHORT_CUTS;
            g_special_rows.entries[0].data = g_page_short_cuts;
            g_special_rows.entries[1].text_id = TEXT_RANDOM_STUFF;
            g_special_rows.entries[1].data = g_page_random_stuff;
            g_special_rows.entries[2].text_id = TEXT_FIRST_PERSON_MODE;
            g_special_rows.entries[2].data = g_page_first_person;
        }
        tab_screen_set_tables_us2(&g_ui->tab_screen, g_help_rows, g_options_rows, (char *)&g_special_rows);
        tab_screen_switch_tab_us2(&g_ui->tab_screen, 2);
    }
    return 0;
}
