#include "common.h"
#include "structs/moby.h"


extern s32 g_trigger_event_list_head __attribute__((sda));
extern u8 g_unused_level_byte __attribute__((sda));
extern s32 g_trigger_event_flag __attribute__((sda));
extern s32 g_unused_l22_level_word __attribute__((sda));
extern s32 func_2F36F0(s32);
extern void text_show_message_with_sound(s32, s32, s32);

/* Shows the message effect with sound for this object and clears one of its flags. */
void text_show_message_sound_clear_flag_pal(Moby *moby) {
    s32 vars_ptr = (u32)moby->pvars;

    text_show_message_with_sound(moby, vars_ptr, vars_ptr);
    moby->update_dist = 0xFF;
}

