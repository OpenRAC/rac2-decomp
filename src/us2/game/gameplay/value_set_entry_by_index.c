#include "common.h"
#include "game/ui.h"
#include "game/text.h"

/* Looks up an entry by index and passes it on with one more value. */
void msg_box_show_short_text_id_us2(int first, int second)
{
    resident_msg_box_init_short_alt(GetLocalizedString(first), second);
}

/* Passes three values on to another routine. */
void value_forward_three_args_us2(int string_id, int value, int extra) {
    msg_box_show_text_id(string_id, value, extra);
}
