#include "common.h"
#include "enums/text_id_us2.h"
#include "structs/menu.h"
#include "structs/weapon_row.h"
#include "structs/ui_us2.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/text.h"

/* weapon_screen_update_us2, the USA v2.00 copy of weapon_screen_update: the same C, where the menu fields
   move (origin to +0x438, detail to +0x440, name, column and row down 0x38), the last two
   widgets sit at +0x268 and +0x2C0, and the ammo labels are text ids 0x2C5F and 0x2C4F. */


extern int sprintf(char *, char *, ...);
extern char g_shop_cursor_pos[], g_shop_item_pos_a[], g_shop_item_pos_b[], g_shop_item_pos_c[];
extern char g_str_shop_label_format[], g_str_shop_ammo_format[], g_str_shop_ammo_split_format[], g_str_count_format[], g_str_shop_max_ammo_format[];
extern char g_str_shop_no_ammo_format[];
extern short g_weapons_page_items[][5];
extern unsigned char g_item_owned_flags[] MACRO_ADDR;
extern unsigned char g_item_unlocked_flags[] MACRO_ADDR;
extern int g_item_ammo_counts[];
extern int g_selected_item_material __attribute__((sda));

int weapon_screen_update_us2(UiWeaponScreen *menu, int buttons)
{
    float pos0[2] __attribute__((aligned(16)));
    float pos4C[2] __attribute__((aligned(16)));
    float pos130[2] __attribute__((aligned(16)));
    float pos98[2] __attribute__((aligned(16)));
    float cursor[2] __attribute__((aligned(16)));
    float pos17C[2] __attribute__((aligned(16)));
    float pos210[2] __attribute__((aligned(16)));
    float pos258[2] __attribute__((aligned(16)));
    float pos2A0[2] __attribute__((aligned(16)));
    int result = -1;
    int old_selection = menu->column + menu->row * 4;
    int selection, next_value;
    int *color;
    int entry, item, ammo, maxAmmo;
    WeaponRow *record, *initialRecord;
    char *text;

    if (buttons & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        next_value = menu->row - 1;
        menu->row = next_value < 0 ? 5 : next_value;
    } else if (buttons & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        next_value = menu->row + 1;
        menu->row = next_value <= 5 ? next_value : 0;
    } else if (buttons & 0x8000) {
        snd_play_from_global_bank(3, 0, 0);
        next_value = menu->column - 1;
        menu->column = next_value < 0 ? 3 : next_value;
    } else if (buttons & 0x2000) {
        snd_play_from_global_bank(3, 0, 0);
        next_value = menu->column + 1;
        menu->column = next_value <= 3 ? next_value : 0;
    }
    selection = menu->column + menu->row * 4;

    memset(pos0, 0, 8);
    memset(pos4C, 0, 8);
    memset(pos130, 0, 8);
    memset(pos98, 0, 8);
    __builtin_memcpy(cursor, g_shop_cursor_pos, 8);
    memset(pos17C, 0, 8);
    __builtin_memcpy(pos210, g_shop_item_pos_a, 8);
    __builtin_memcpy(pos258, g_shop_item_pos_b, 8);
    __builtin_memcpy(pos2A0, g_shop_item_pos_c, 8);
    if (old_selection != selection)
        color_ping_pong(0, 0, 1, 0, 1);
    color = widget_get_colors(&menu->cursor);
    *color = color_ping_pong(0x60442D00, 0x70FFFEED, 20, 0, 0);

    widget_set_position(&menu->back, pos0[0] + ((float *)menu->position)[0], pos0[1] + ((float *)menu->position)[1], 0.0f, 0.0f);
    widget_set_position(&menu->inner, pos4C[0] + ((float *)menu->position)[0], pos4C[1] + ((float *)menu->position)[1], 0.0f, 0.0f);
    widget_set_position(&menu->border, pos130[0] + ((float *)menu->position)[0], pos130[1] + ((float *)menu->position)[1], 0.0f, 0.0f);
    widget_set_position(&menu->frame, pos98[0] + ((float *)menu->position)[0], pos98[1] + ((float *)menu->position)[1], 0.0f, 0.0f);
    widget_set_position(&menu->cursor,
                  cursor[0] + ((float *)menu->position)[0] + (float)menu->column * 53.5f,
                  cursor[1] + ((float *)menu->position)[1] + (float)menu->row * 47.0f, 0.0f, 0.0f);
    widget_set_position(&menu->panel, pos17C[0] + ((float *)menu->position)[0], pos17C[1] + ((float *)menu->position)[1], 0.0f, 0.0f);
    widget_set_position(&menu->name_label, pos210[0] + ((float *)menu->position)[0], pos210[1] + ((float *)menu->position)[1], 0.0f, 0.0f);

    g_selected_item_material = -1;
    if (selection >= 0) {
        entry = g_weapons_page_items[selection][3];
        item = g_item_slot_to_record[entry];
        initialRecord = (WeaponRow *)&g_weapon_table[item].is_weapon;
        if (initialRecord->level) {
            g_item_owned_flags[entry] = 1;
            g_item_unlocked_flags[entry] = 1;
        }
        if (g_item_owned_flags[entry]) {
            text = menu->ammo_text;
            g_selected_item_material = g_weapon_table[g_item_slot_to_record[entry]].unk_06;
            sprintf(menu->description, GetLocalizedString(g_weapon_table[g_item_slot_to_record[entry]].name_text));
            record = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[entry]].is_weapon;
            ammo = g_item_ammo_counts[entry];
            maxAmmo = record->max_ammo;
            if (record->round_price) {
                text += sprintf(text, g_str_shop_label_format, GetLocalizedString(TEXT_AMMO));
                if (ammo < 1000)
                    text += sprintf(text, g_str_shop_ammo_format, ammo);
                else
                    text += sprintf(text, g_str_shop_ammo_split_format, ammo / 1000, ammo % 1000);
                if (maxAmmo < 1000)
                    sprintf(text, g_str_count_format, maxAmmo);
                else
                    sprintf(text, g_str_shop_max_ammo_format, maxAmmo / 1000, maxAmmo % 1000);
            } else {
                sprintf(text, g_str_shop_no_ammo_format, GetLocalizedString(TEXT_USES_NO_AMMO));
            }
            if (buttons & 0x40) {
                result = selection;
                snd_play_from_global_bank(4, 0, 0);
                g_menu_system.equipped[0] = entry;
            }
        } else {
            menu->ammo_text[0] = 0;
            menu->description[0] = 0;
            if (buttons & 0x40)
                snd_play_from_global_bank(5, 0, 0);
        }
    }

    widget_set_position(&menu->ammo_label, pos258[0] + ((float *)menu->position)[0], pos258[1] + ((float *)menu->position)[1], 0.0f, 0.0f);
    widget_set_position(&menu->description_label, pos2A0[0] + ((float *)menu->position)[0], pos2A0[1] + ((float *)menu->position)[1], 0.0f, 0.0f);
    return result;
}
