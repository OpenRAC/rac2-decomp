#include "common.h"
#include "globals/request_queue.h"
#include "pvars/message_sequence.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"

extern u8 g_visited_endako __attribute__((sda));
extern u8 g_message_sequence_flags[];
extern RequestQueue g_request_queue_l02;

/* Steps the actor by its kind byte (+0x20). Kind 0 hands it to DeleteMoby when it holds no
   record at +0x68 and calls moby_set_state with 1 otherwise. Kind 1 waits for g_visited_endako and the
   byte g_message_sequence_flags[4] to be clear and IsPointInCuboid to accept the index at +0xC of the
   record, then queues the messages 0x2D, 3 and 0x2E on g_request_queue_l02, sets the byte and calls
   moby_set_state with 2. Kind 2 runs moby_mark_flag_and_append_to_list and snd_play_indexed with 3 and calls
   moby_set_state with 3, unless game_is_either_mode_two answers yes. */
void message_sequence_update_us2(Moby *moby) {
    MessageSequenceVars *state = moby->pvars;

    switch (moby->state) {
    case 0:
        if (state == 0)
            DeleteMoby(moby);
        else
            moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (g_visited_endako == 0 && g_message_sequence_flags[4] == 0 &&
            IsPointInCuboid(g_hero.motion.pos, state->cuboid_index) != 0 &&
            req_push_queue(&g_request_queue_l02, 0x2D) != 0) {
            req_push_queue(&g_request_queue_l02, 3);
            req_push_queue(&g_request_queue_l02, 0x2E);
            req_launch_queued(&g_request_queue_l02);
            g_message_sequence_flags[4] = 1;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (game_is_either_mode_two() == 0) {
            moby_mark_flag_and_append_to_list(3);
            snd_play_indexed(3);
            moby_set_state(moby, 3, -1);
        }
        break;
    }
}
