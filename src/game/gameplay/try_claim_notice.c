#include "common.h"
#include "game/text.h"

/* The single on-screen notice slot: g_notice_owner is its owner (0 = free), g_notice_text_id the text id.
 * A global that is both read and written here is reached under two names (the `_1` alias for the
 * write), as retail keeps a separate absolute address for each access. g_hero_style_state is stored both
 * $gp-relative and absolutely, so its `_1` name is the $gp view. */
extern int g_notice_owner MACRO_ADDR;
extern int g_notice_owner_store MACRO_ADDR;
extern int g_hero_style_state MACRO_ADDR;
extern int g_hero_style_state_gp __attribute__((sda));
extern int g_notice_text_id MACRO_ADDR;
extern int g_notice_text_id_store MACRO_ADDR;
extern void resident_msg_box_init_long(int, int);

/* Tries to take the notice slot for an owner and show a text. */
int TryClaimNotice(int owner, int text_id, int style)
{
    int current = g_notice_owner;

    if (current == owner) {
        if (text_id != 0)
            resident_msg_box_init_long(GetLocalizedString(text_id), style);
        g_notice_text_id = text_id;
        g_hero_style_state_gp = 2;
        return 2;
    }
    if (current == 0) {
        if (text_id != 0)
            resident_msg_box_init_long(GetLocalizedString(text_id), style);
        g_notice_owner_store = owner;
        g_hero_style_state = 2;
        g_notice_text_id_store = text_id;
        return 1;
    }
    return 0;
}

/* Like TryClaimNotice but takes over the slot when it is already used. */
int ForceClaimNotice(int owner, int text_id, int style)
{
    int result = TryClaimNotice(owner, text_id, style);

    if (result == 0) {
        if (text_id != 0) {
            resident_msg_box_init_long(GetLocalizedString(text_id), style);
            g_hero_style_state = style;
            result = 3;
        } else {
            g_hero_style_state_gp = style;
            result = 3;
        }
        g_notice_owner_store = owner;
        g_notice_text_id_store = text_id;
    }
    return result;
}
