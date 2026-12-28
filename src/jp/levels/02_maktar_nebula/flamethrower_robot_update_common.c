#include "common.h"
#include "kill_counts.h"
#include "missions.h"
#include "globals/scene_playback_state.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/impact.h"
#include "pvars/maktar_beam_emitter.h"
#include "pvars/message_sequence.h"
#include "pvars/spark_pod.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/blade_ball.h"
#include "pvars/flamethrower_robot.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/particles.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/camera.h"
#include "structs/checkpoint.h"
#include "structs/voice.h"

extern void snd_play_indexed_jp(int index);

/* sda in this -G0 unit gives retail's bare-symbol load (`lui $r` / `lbu $r,%lo($r)`, one register);
   a plain declaration splits it into two registers. */
extern u8 g_visited_endako __attribute__((sda));
extern u8 g_message_sequence_flags[];
extern RequestQueue g_request_queue_l02;

/* Waits for the player to reach a certain point, then plays a short series of messages once. */
void message_sequence_update_jp(Moby *moby) {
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
            level_set_visited(3);
            snd_play_indexed_jp(3);
            moby_set_state(moby, 3, -1);
        }
        break;
    }
}
