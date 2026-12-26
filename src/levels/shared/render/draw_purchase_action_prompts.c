#include "common.h"
#include "game/text.h"
#include "game/gameplay.h"
#include "structs/weapon_row.h"
#include "structs/vendor.h"

/* Purchase action prompts, selected by item kind, upgrade cap and price. */
typedef struct { int id, kind; int rest[4]; } ActionItem;
extern VendorState g_level_vendor_state;
#define MODEL ((u8 *)&D_L00_0022F7C0)
extern u8 g_item_slot_to_record[];
extern int g_item_ammo_counts[];
extern WeaponRow g_weapon_l00_table[];
extern int g_player_bolts;
extern int g_is_pal_video;
extern float g_menu_slide_scale;

#define SELECTED (MODEL + D_L00_0022F7C0.selected * 24)
#define KIND (*(int *)(SELECTED+0x144))
#define ENTRY (&g_weapon_l00_table[g_item_slot_to_record[*(int *)(SELECTED+0x140)]])
#define CAPPED (g_item_ammo_counts[*(int *)(SELECTED+0x140)] >= ENTRY->max_ammo)
#define AFFORDABLE (g_player_bolts >= ENTRY->round_price)
#define DRAW(X, ID) { \
    int baseRow = (int)(g_menu_slide_scale * 164.0f + 0.5f); \
    int row = baseRow - 1; \
    if (!g_is_pal_video) row = baseRow; \
    text_draw_centered_medium((X), row, 0x80f0f0f0UL, (u8 *)GetLocalizedString((ID)), -1); \
}

/* Draws the buy and back prompts, showing buy only when the player can afford it and is not at the cap. */
void DrawPurchaseActionPrompts(void)
{
    if (g_level_vendor_state.buy_step) {
        if (KIND == 1 && CAPPED) {
            DRAW(420, 0x1124);
        } else if (KIND == 1) {
            if (AFFORDABLE) {
                DRAW(80, 0x1125);
            } else {
                DRAW(420, 0x1124);
            }
        } else if (g_player_bolts >= GetSelectedShopItemPrice()) {
            DRAW(80, 0x113b);
        } else {
            DRAW(420, 0x1124);
        }
        if (KIND == 1 && CAPPED)
            return;
        if (KIND == 1) {
            if (!AFFORDABLE)
                return;
            DRAW(420, 0x1124);
        } else {
            if (g_player_bolts < GetSelectedShopItemPrice())
                return;
            DRAW(420, 0x1138);
        }
    } else {
        int stride = 24;
        u8 *kindBase = MODEL + 0x144;
        if ((*(int *)(kindBase + g_level_vendor_state.selected * stride) == 0 && g_player_bolts >= GetSelectedShopItemPrice()) ||
            (*(int *)(kindBase + g_level_vendor_state.selected * stride) == 1 && !CAPPED && AFFORDABLE)) {
            DRAW(80, 0x1125);
        }
        DRAW(420, 0x2d4f);
    }
}

#undef DRAW
#undef AFFORDABLE
#undef CAPPED
#undef ENTRY
#undef KIND
#undef SELECTED
#undef MODEL
