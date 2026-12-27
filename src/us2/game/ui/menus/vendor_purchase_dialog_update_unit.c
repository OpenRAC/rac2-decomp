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
extern VendorState g_vendor_menu_state;
extern volatile PadState g_pad_state;
#define ROW (g_vendor_menu_state.rows[g_vendor_menu_state.index])
#define BUTTONS (g_pad_state.buttons)
