#include "names.h"
/* func_PAL_002D0500, the PAL copy of func_002CF5B0: the same C, where rename func_002923C0 becomes func_PAL_00292CD0. */
/* func_PAL_002D0500 in its own unit: retail reaches D_001AB9EC through $gp, so the file is compiled
   at -G32 (config/cflags.txt), like 002D01D0-g32.c. Menu input handler over the 12-entry table
   D_001ABCD0 (entries with cost 100 are skipped). One pointer variable holds the table base for the
   cost test and later the D_001A7A40 slot; that reuse makes the base live in two blocks, so global
   allocation puts it in $a0 as retail does. */
#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "enums/item_id.h"

typedef struct { unsigned char f0; unsigned char f1; unsigned char item; unsigned char cost; } ShopEntry;

extern MenuSystem g_menu_system;
extern PadState g_pad_state;
extern int g_unlockable_options_cursor __attribute__((sda));
extern ShopEntry g_unlockable_shop_table[] MACRO_ADDR;
extern unsigned char g_item_enabled_flags[] MACRO_ADDR;
extern unsigned char g_unlocked_item_flags[] MACRO_ADDR;
typedef struct { char pad0[0x20]; short level; char pad22[0x1E]; } Settings;
extern Settings g_player_bolts MACRO_ADDR;
extern int save_count_nonzero_flags(void);
extern int snd_play_from_global_bank(int, unsigned int, void *);
extern void tex_load_level_pack_pal(void *);

static __inline__ ShopEntry *shop_entry(int index)
{
    return &g_unlockable_shop_table[index];
}

static __inline__ int shop_cost(int index)
{
    return shop_entry(index)->cost;
}

static __inline__ int shop_item(int index)
{
    return shop_entry(index)->item;
}

int cheats_page_update_pal(void)
{
    int result = 0;
    int status;
    unsigned char *slot;
    int limit = save_count_nonzero_flags();
    int flags = (int)g_pad_state.pressed_unmasked;

    if (flags & PAD_TRIANGLE) {
        g_unlockable_options_cursor = 0;
        return menu_go_back();
    }
    if (flags & 0x900) {
        g_unlockable_options_cursor = 0;
        result = 1;
    } else {
        if (flags & 0x1000) {
            snd_play_from_global_bank(3, 0, 0);
            do {
                ShopEntry *table;
                if (--g_unlockable_options_cursor < 0)
                    g_unlockable_options_cursor = 11;
                table = g_unlockable_shop_table;
                if (table[g_unlockable_options_cursor].cost != 100)
                    break;
            } while (1);
        } else if (flags & 0x4000) {
            int cur;
            ShopEntry *table;
            snd_play_from_global_bank(3, 0, 0);
            cur = g_unlockable_options_cursor;
            table = g_unlockable_shop_table;
            do {
                if (++cur >= 12)
                    cur = 0;
            } while (table[cur].cost == 100);
            g_unlockable_options_cursor = cur;
        }
        if (g_pad_state.pressed_unmasked & PAD_CROSS) {
            slot = (unsigned char *)g_unlockable_shop_table;
            status = ((ShopEntry *)slot)[g_unlockable_options_cursor].cost;
            if ((status != 0x5A && status <= limit)
                || (shop_cost(g_unlockable_options_cursor) == 0x5A && g_item_enabled_flags[ITEM_NONE] != 0)) {
                snd_play_from_global_bank(4, 0, 0);
                slot = &g_unlocked_item_flags[shop_entry(g_unlockable_options_cursor)->item];
                if (*slot)
                    *slot = 0;
                else
                    *slot = 1;
                {
                    flags = shop_item(g_unlockable_options_cursor);
                    if (flags == 9 || flags == 10 || (unsigned char)flags == 2 || (unsigned char)flags == 11)
                        tex_load_level_pack_pal((void *)(s32)g_player_bolts.level);
                }
            } else
                snd_play_from_global_bank(5, 0, 0);
        }
    }
    return result;
}
