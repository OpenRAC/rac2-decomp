#include "names.h"
/* Set the initial state, then trigger the event when no active class 0xD3D remains. */
#include "common.h"
#include "structs/moby.h"

extern s32 g_trigger_event_list_head __attribute__((sda));

extern u8 g_trigger_event_flags __attribute__((nosda));

extern s32 g_trigger_event_flag __attribute__((sda));

extern void moby_set_state(u8 *, s32, s32);

extern s32 snd_play_from_global_bank(s32, s32, void *);

extern void value_set_entry_by_index(s32, s32);

/* Starts in the idle state, then waits until no other object of class 3389 is still active before it fires the one-time event. */
void moby_wait_no_active_trigger_event(Moby *moby)
{
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        moby_set_state((u8 *)moby, 1, -1);
        break;
    case 1: {
        s32 active_found = 0;
        s32 other = g_trigger_event_list_head;

        while (other != 0) {
            if (*(s16 *)(other + 0xAA) == 0xD3D /* moby class 3389 */) {
                if (*(u8 *)(other + 0x20) != 3)
                    active_found = 1;
            }
            other = *(s32 *)(other + 0x28);
        }
        if (active_found != 0)
            break;
        if (g_trigger_event_flags == 0) {
            g_trigger_event_flags = 1;
            snd_play_from_global_bank(1, 0, 0);
            value_set_entry_by_index(0x1233, -1);
            g_trigger_event_flag = 1;
        }
        break;
    }
    }
}
