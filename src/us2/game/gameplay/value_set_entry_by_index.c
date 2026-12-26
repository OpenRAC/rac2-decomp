#include "common.h"
#include "game/ui.h"
#include "game/text.h"

/* Looks up an entry by index and passes it on with one more value. */
void value_set_entry_by_index_us2(int string_id, int value)
{
    resident_msg_box_init_short_alt(GetLocalizedString(string_id), value);
}


/* Passes three values on to another routine. */
void value_forward_three_args_us2(int string_id, int value, int extra) {
    resident_msg_box_init_localized(string_id, value, extra);
}
