/* func_PAL_00348DF8, the PAL copy of func_00346C60: the same C, where the menu's text buffers
   and later fields move, its last two widgets sit at +0x268 and +0x2C0, and the text ids change. */
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/ui_pal.h"

/* A 4 x 6 item grid menu: the pad moves the cursor (sound 3, wrapping at the edges), the
   widgets are placed from the menu's origin, and an owned entry under the cursor gets its
   name and ammo text (current from D_00139688, maximum from its class record, as in
   00288308.c and 00287E98.c). Cross on an owned entry plays sound 4, records it in
   D_001F2880 and returns the cursor index; on any other entry it plays sound 5. Returns -1
   otherwise. */
typedef struct {
    char pad0[4];
    unsigned char owned;       /* +0x04: set, the entry counts as owned */
    char pad5;
    short material;             /* +0x06 */
    int name;                   /* +0x08: text id */
    char pad0C[0x7C];
    unsigned short uses_ammo;    /* +0x88 */
    char pad8A[4];
    unsigned short max_ammo;     /* +0x8E */
    char tail[0x50];
} ItemRecord;


extern int snd_play_from_global_bank(int, int, void *);
extern void *memset(void *, int, unsigned int);
extern int math_ping_pong_blend_values_pal(int, int, int, int, int);
extern int *widget_get_colors(void *);
extern void widget_set_position(void *, float, float, float, float);
extern char *GetLocalizedString(int);
extern int sprintf(char *, char *, ...);
extern char g_shop_cursor_pos[], g_shop_item_pos_a[], g_shop_item_pos_b[], g_shop_item_pos_c[];
extern char g_str_shop_label_format[], g_str_shop_ammo_format[], g_str_shop_ammo_split_format[], g_str_count_format[], g_str_shop_max_ammo_format[];
extern char g_str_shop_no_ammo_format[];
extern short g_menu_item_table_first[][5];
extern WeaponRow g_weapon_table[];
extern u8 g_item_slot_to_record[];
extern unsigned char g_item_owned_flags[] MACRO_ADDR;
extern unsigned char g_help_unlocked_flags[] MACRO_ADDR;
extern int g_item_ammo_counts[];
extern int g_selected_item_material __attribute__((sda));
extern int g_selection_grid_cursor[];

int weapon_screen_update_pal(UiWeaponScreen *menu, int buttons)
{
    float pos0[2] __attribute__((aligned(16)));
    float pos4C[2] __attribute__((aligned(16)));
    float pos130[2] __attribute__((aligned(16)));
    float pos98[2] __attribute__((aligned(16)));
    float cursor[2] __attribute__((aligned(16)));
    float pos17C[2] __attribute__((aligned(16)));
    float pos210[2] __attribute__((aligned(16)));
    float pos268[2] __attribute__((aligned(16)));
    float pos2C0[2] __attribute__((aligned(16)));
    int result = -1;
    int old_selection = menu->column + menu->row * 4;
    int selection, n;
    int *color;
    int entry, item, ammo, max_ammo;
    ItemRecord *record, *initial_record;
    char *text;

    if (buttons & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        n = menu->row - 1;
        menu->row = n < 0 ? 5 : n;
    } else if (buttons & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        n = menu->row + 1;
        menu->row = n <= 5 ? n : 0;
    } else if (buttons & 0x8000) {
        snd_play_from_global_bank(3, 0, 0);
        n = menu->column - 1;
        menu->column = n < 0 ? 3 : n;
    } else if (buttons & 0x2000) {
        snd_play_from_global_bank(3, 0, 0);
        n = menu->column + 1;
        menu->column = n <= 3 ? n : 0;
    }
    selection = menu->column + menu->row * 4;

    memset(pos0, 0, 8);
    memset(pos4C, 0, 8);
    memset(pos130, 0, 8);
    memset(pos98, 0, 8);
    __builtin_memcpy(cursor, g_shop_cursor_pos, 8);
    memset(pos17C, 0, 8);
    __builtin_memcpy(pos210, g_shop_item_pos_a, 8);
    __builtin_memcpy(pos268, g_shop_item_pos_b, 8);
    __builtin_memcpy(pos2C0, g_shop_item_pos_c, 8);
    if (old_selection != selection)
        math_ping_pong_blend_values_pal(0, 0, 1, 0, 1);
    color = widget_get_colors((char *)menu + 0xE4);
    *color = math_ping_pong_blend_values_pal(0x60442D00, 0x70FFFEED, 20, 0, 0);

    widget_set_position((char *)menu + 0x0, pos0[0] + ((float *)menu->position)[0], pos0[1] + ((float *)menu->position)[1], 0.0f, 0.0f);
    widget_set_position((char *)menu + 0x4C, pos4C[0] + ((float *)menu->position)[0], pos4C[1] + ((float *)menu->position)[1], 0.0f, 0.0f);
    widget_set_position((char *)menu + 0x130, pos130[0] + ((float *)menu->position)[0], pos130[1] + ((float *)menu->position)[1], 0.0f, 0.0f);
    widget_set_position((char *)menu + 0x98, pos98[0] + ((float *)menu->position)[0], pos98[1] + ((float *)menu->position)[1], 0.0f, 0.0f);
    widget_set_position((char *)menu + 0xE4,
                  cursor[0] + ((float *)menu->position)[0] + (float)menu->column * 53.5f,
                  cursor[1] + ((float *)menu->position)[1] + (float)menu->row * 47.0f, 0.0f, 0.0f);
    widget_set_position((char *)menu + 0x17C, pos17C[0] + ((float *)menu->position)[0], pos17C[1] + ((float *)menu->position)[1], 0.0f, 0.0f);
    widget_set_position((char *)menu + 0x210, pos210[0] + ((float *)menu->position)[0], pos210[1] + ((float *)menu->position)[1], 0.0f, 0.0f);

    g_selected_item_material = -1;
    if (selection >= 0) {
        entry = g_menu_item_table_first[selection][3];
        item = g_item_slot_to_record[entry];
        initial_record = (ItemRecord *)&g_weapon_table[item].is_weapon;
        if (initial_record->owned) {
            g_item_owned_flags[entry] = 1;
            g_help_unlocked_flags[entry] = 1;
        }
        if (g_item_owned_flags[entry]) {
            text = menu->ammo_text;
            g_selected_item_material = g_weapon_table[g_item_slot_to_record[entry]].unk_06;
            sprintf(((char *)&menu->name[0]), GetLocalizedString(g_weapon_table[g_item_slot_to_record[entry]].name_text));
            record = (ItemRecord *)&g_weapon_table[g_item_slot_to_record[entry]].is_weapon;
            ammo = g_item_ammo_counts[entry];
            max_ammo = record->max_ammo;
            if (record->uses_ammo) {
                text += sprintf(text, g_str_shop_label_format, GetLocalizedString(0xBDA));
                if (ammo < 1000)
                    text += sprintf(text, g_str_shop_ammo_format, ammo);
                else
                    text += sprintf(text, g_str_shop_ammo_split_format, ammo / 1000, ammo % 1000);
                if (max_ammo < 1000)
                    sprintf(text, g_str_count_format, max_ammo);
                else
                    sprintf(text, g_str_shop_max_ammo_format, max_ammo / 1000, max_ammo % 1000);
            } else {
                sprintf(text, g_str_shop_no_ammo_format, GetLocalizedString(0xBCA));
            }
            if (buttons & 0x40) {
                result = selection;
                snd_play_from_global_bank(4, 0, 0);
                g_selection_grid_cursor[0] = entry;
            }
        } else {
            menu->ammo_text[0] = 0;
            menu->name[0] = 0;
            if (buttons & 0x40)
                snd_play_from_global_bank(5, 0, 0);
        }
    }

    widget_set_position((char *)menu + 0x268, pos268[0] + ((float *)menu->position)[0], pos268[1] + ((float *)menu->position)[1], 0.0f, 0.0f);
    widget_set_position((char *)menu + 0x2C0, pos2C0[0] + ((float *)menu->position)[0], pos2C0[1] + ((float *)menu->position)[1], 0.0f, 0.0f);
    return result;
}
