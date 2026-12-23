#include "include_asm.h"
#include "names.h"

/* Looks up an entry by index and passes it on with one more value. */
void value_set_entry_by_index_us2(int string_id, int value)
{
    extern char *GetLocalizedString(int);
    extern void resident_msg_box_init_short_alt(int, int);
    resident_msg_box_init_short_alt(GetLocalizedString(string_id), value);
}

extern void resident_msg_box_init_localized(int, int, int);

/* Passes three values on to another routine. */
void value_forward_three_args_us2(int string_id, int value, int extra) {
    resident_msg_box_init_localized(string_id, value, extra);
}

