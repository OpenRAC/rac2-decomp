#include "common.h"
#include "game/moby.h"
#include "game/audio.h"

#include "structs/moby.h"

extern s32 g_trigger_event_list_head __attribute__((sda));
extern u8 g_skill_points_from_24 __attribute__((nosda));
extern s32 g_trigger_event_flag __attribute__((sda));
extern void value_set_entry_by_index_us2(s32, s32);

/* Starts in the idle state, then waits until no other object of class 3389 is still active before it fires the one-time event (USA v2.00). */
void moby_wait_no_active_trigger_event_us2(Moby *moby)
{
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        moby_set_state(moby, 1, -1);
        break;
    case 1: {
        s32 active_found = 0;
        s32 other = g_trigger_event_list_head;

        while (other != 0) {
            if (((Moby *)other)->oclass == MOBY_CLASS_BARRIER_PIECES) {
                if (((Moby *)other)->state != 3)
                    active_found = 1;
            }
            other = (s32)((Moby *)other)->next;
        }
        if (active_found != 0)
            break;
        if (g_skill_points_from_24 == 0) {
            g_skill_points_from_24 = 1;
            snd_play_from_global_bank(1, 0, 0);
            value_set_entry_by_index_us2(0x1233, -1);
            g_trigger_event_flag = 1;
        }
        break;
    }
    }
}
