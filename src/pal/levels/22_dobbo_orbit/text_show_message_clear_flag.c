#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"

extern void text_show_message_at_moby(s32, s32, s32);

/* Shows the message effect for this object and clears one of its flags. */
void text_show_message_clear_flag_pal(Moby *moby) {
    s32 vars_ptr = (u32)moby->pvars;

    text_show_message_at_moby(moby, vars_ptr, vars_ptr);
    moby->update_dist = 0xFF;
}
