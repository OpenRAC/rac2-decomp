#include "common.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/moby.h"
#include "game/render.h"
#include "structs/vendor.h"

#include "structs/weapon_row.h"
#include "structs/pad.h"
typedef struct { int item, kind, c, d, e, special; } PurchaseRow;
extern VendorState g_vendor_menu_state;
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
