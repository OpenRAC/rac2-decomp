#include "common.h"
#include "game/text.h"
#include "game/gameplay.h"

/* Purchase action prompts, selected by item kind, upgrade cap and price. */
typedef struct { int id, kind; int rest[4]; } ActionItem;
typedef struct { u8 pad[0x80]; int index, active; u8 gap[0xb8]; ActionItem items[0]; } ActionModel;
extern ActionModel g_purchase_menu_model;
#define MODEL ((u8 *)&g_purchase_menu_model)
extern u8 g_item_slot_to_record[];
extern int g_item_ammo_counts[];
typedef struct {u8 pad[0x88]; unsigned short price; u8 pad2[4]; unsigned short limit; u8 rest[80];} ActionClass;
extern ActionClass g_weapon_l00_table[];
extern int g_player_bolts;
extern int g_is_pal_video;
extern float g_menu_slide_scale;

#define SELECTED (MODEL + g_purchase_menu_model.index * 24)
#define KIND (*(int *)(SELECTED+0x144))
#define ENTRY (&g_weapon_l00_table[g_item_slot_to_record[*(int *)(SELECTED+0x140)]])
#define CAPPED (g_item_ammo_counts[*(int *)(SELECTED+0x140)] >= ENTRY->limit)
#define AFFORDABLE (g_player_bolts >= ENTRY->price)
#define DRAW(X, ID) { \
    int baseRow = (int)(g_menu_slide_scale * 164.0f + 0.5f); \
    int row = baseRow - 1; \
    if (!g_is_pal_video) row = baseRow; \
    text_draw_centered_medium((X), row, 0x80f0f0f0UL, (u8 *)GetLocalizedString((ID)), -1); \
}

/* Draws the buy and back prompts, showing buy only when the player can afford it and is not at the cap. */
void DrawPurchaseActionPrompts(void)
{
    if (g_purchase_menu_model.active) {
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
        if ((*(int *)(kindBase + g_purchase_menu_model.index * stride) == 0 && g_player_bolts >= GetSelectedShopItemPrice()) ||
            (*(int *)(kindBase + g_purchase_menu_model.index * stride) == 1 && !CAPPED && AFFORDABLE)) {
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
