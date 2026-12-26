#include "common.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/moby.h"
#include "game/render.h"

#include "structs/weapon_row.h"
#include "structs/pad.h"
typedef struct { int item, kind, c, d, e, special; } PurchaseRow;
typedef struct {
    char pad0[0x28]; void *moby;
    char pad2C[0x3C]; int last;
    char pad6C[0xC]; int handle, unused, index, state;
    char pad88[0xB8]; PurchaseRow rows[64]; int count;
} PurchaseState;
extern PurchaseState g_vendor_menu_state;
extern int g_item_ammo_counts[];
extern int g_player_bolts __attribute__((sda));
extern int g_shop_max_purchase_count __attribute__((sda));
extern int g_shop_left_hold_timer __attribute__((sda));
extern int g_shop_right_hold_timer __attribute__((sda));
extern int g_shop_prev_buttons __attribute__((sda));
extern volatile PadState g_pad_state;
extern void shop_build_vendor_weapon_list(int);
extern int help_start_entry(int);
extern void script_queue_hint_for_event(int);
extern void level_forward_pair(int, int);
extern void PrepareVendorSelectionPreview_us2(void);
#define ROW (g_vendor_menu_state.rows[g_vendor_menu_state.index])
#define BUTTONS (g_pad_state.buttons)
