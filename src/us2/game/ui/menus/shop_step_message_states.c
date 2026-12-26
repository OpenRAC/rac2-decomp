#include "common.h"
#include "structs/memcard.h"
#include "game/ui.h"
#include "game/text.h"
#include "structs/vendor.h"

/* shop_step_message_states_us2, the v2.00 boot copy of shop_step_message_states and the C of shop_l00_step_message_states_us2, where g_special_items_bought_flags
 * is prev_state plain extern read with lui/lw. */

extern VendorState g_vendor_menu_state;
extern int g_special_items_bought_flags;
extern void shop_mark_bought_special_items_owned(void);

/* shop_step_message_states_us2, the v2.00 copy of shop_step_message_states: the same state machine, where the
 * prompts are looked up in the text table. */
void shop_step_message_states_us2(void) {
    {
    switch (g_vendor_menu_state.special_step) {
    case 0:
    case 2:
        if (g_memcard_state.state < CARD_FORMAT && g_memcard_state.job < 0 && g_memcard_state.card[0].type == CARD_TYPE_PS2) {
            if (g_memcard_state.card[0].format != 0) {
                g_memcard_state.job = CARD_LOOK_FOR_RAC1;
                g_vendor_menu_state.special_step = 3;
                g_memcard_state.job_card = 0;
                return;
            }
        }
        if (g_vendor_menu_state.special_step != 0) {
            g_vendor_menu_state.special_step = 4;
        } else {
            g_vendor_menu_state.special_step = 6;
        }
        return;
    case 1:
    case 3:
        if (g_memcard_state.state < CARD_FORMAT && g_memcard_state.job < 0) {
            if (g_special_items_bought_flags & 0x80) {
                if (g_memcard_state.card[0].rac1_save == 1) {
                    shop_set_message_text((char *)GetLocalizedString(0x313A));
                } else if (g_memcard_state.card[0].rac1_save >= 3) {
                    shop_set_message_text((char *)GetLocalizedString(0x3138));
                } else {
                    shop_set_message_text((char *)GetLocalizedString(0x3139));
                }
            } else {
                shop_set_message_text((char *)GetLocalizedString(0x3137));
            }
            shop_mark_bought_special_items_owned();
            if (g_vendor_menu_state.special_step != 0) {
                g_vendor_menu_state.special_step = 4;
            } else {
                g_vendor_menu_state.special_step = 6;
            }
        }
        return;
    case 4:
        if (g_memcard_state.state < CARD_FORMAT && g_memcard_state.job < 0 && g_memcard_state.card[1].type == CARD_TYPE_PS2 && g_memcard_state.card[1].format != 0) {
            g_memcard_state.job = CARD_LOOK_FOR_RAC1;
            g_memcard_state.job_card = 1;
            g_vendor_menu_state.special_step = 5;
            return;
        }
        g_vendor_menu_state.special_step = 6;
        return;
    case 5:
        if (g_memcard_state.state < CARD_FORMAT && g_memcard_state.job < 0) {
            if (g_special_items_bought_flags & 0x80) {
                if (g_memcard_state.card[1].rac1_save == 1) {
                    shop_set_message_text((char *)GetLocalizedString(0x313A));
                } else if (g_memcard_state.card[1].rac1_save >= 3) {
                    shop_set_message_text((char *)GetLocalizedString(0x3138));
                } else {
                    shop_set_message_text((char *)GetLocalizedString(0x3139));
                }
            } else {
                shop_set_message_text((char *)GetLocalizedString(0x3137));
            }
            shop_mark_bought_special_items_owned();
            g_vendor_menu_state.special_step = 6;
        }
        return;
    case 6:
        if (g_memcard_state.state < CARD_FORMAT && g_memcard_state.job < 0) {
            if (g_memcard_state.card[0].rac1_save == 0) {
                int prev_state = g_memcard_state.card[0].type;
                if (prev_state == 2 && g_memcard_state.card[0].format != 0) {
                    g_vendor_menu_state.special_step = prev_state;
                    return;
                }
            }
            if (g_memcard_state.card[1].rac1_save == 0 && g_memcard_state.card[1].type == CARD_TYPE_PS2 && g_memcard_state.card[1].format != 0) {
                g_vendor_menu_state.special_step = 4;
            }
        }
        return;
    default:
        return;
    }
}
}
