#include "common.h"
#include "structs/path.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
/* feltzin_route_follower_update_l10_pal, the PAL copy of moby_follow_point_route in levels 10 and 15: the same C as
   feltzin_route_follower_update_l05_pal, where the move time 2000000 becomes 1666667 and both random 180..240
   delays are scaled by 5/6 for 50 Hz. */
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/flight_motion.h"
#include "pvars/point_route.h"

/* The private data of the object, as far as this file uses it. */

extern void moby_init_effect_from_table_pal(void *);
extern void follower_update_l05_pal(void *);
extern void moby_spawn_tail_marks_pal(void *);
extern int g_route_flag_l05 __attribute__((sda));
extern int g_gate_path_index_l05 NOT_SDA;
extern LevelPath *g_paths_l05[];
extern Moby *g_moby_pool_start_l05 MACRO_ADDR;

/* Updates the Feltzin gate follower: waits for its start, walks the gate path to the end, then reacts to nearby targets with sounds (PAL: 50 Hz timings). */
void feltzin_route_follower_update_l10_pal(Moby *actor)
{
    Vec4 direction, facing;
    PointRouteVars *state = actor->pvars;
    FlightMotion *movement;
    LevelPath *path;
    int one, mode;
    if (actor->state == 0) {
        actor->update_dist = 0xFF;
        if (state_get_stored_pointer_value() == 0)
            return;
        moby_init_effect_from_table_pal(actor);
        if (state->is_active != 0)
            space_add_enemy_kind(actor, (int)moby_reset_counters_and_flag, 0, 0);
        g_route_flag_l05 = 0;
        return;
    }
    movement = moby_get_flight_motion(actor);
    if (movement->is_active == 0)
        return;
    path = g_paths_l05[g_gate_path_index_l05];
    one = 1;
    follower_set_state(actor, 11);
    if (state->has_arrived == 0) {
        state->has_arrived = one;
        state->route_point = one;
        qcopy(actor->position, path->points);
        state->route_point = 2;
        follower_set_push_vector(actor, &path->points[1]);
        FastVecSub(movement->velocity, movement->goal, actor->position);
        vec_scale_to_length(movement->velocity, movement->velocity, 1.0f);
        movement->state_timer = 1666667;
    } else if (follower_has_reached_target(actor) != 0) {
        int next = state->route_point;
        if (next >= path->count)
            g_route_flag_l05 = one;
        else {
            state->route_point = next + 1;
            follower_set_push_vector(actor, &path->points[next]);
            movement->state_timer = 1666667;
        }
    }
    if (g_route_flag_l05 == 0) {
        follower_update_l05_pal(actor);
        moby_check_player_in_view_and_range(actor, 1, 32.0f);
    }
    mode = movement->is_active;
    if (mode == 1) {
        if (state->target_index != -1) {
            Moby *other;
            movement->wants_side_offset = mode;
            other = &g_moby_pool_start_l05[state->target_index];
            *(u8 **)(&movement->target) = other;
            if (fast_vec_dist(other->position, actor->position) < 15.0f) {
                float alignment;
                FastVecSub(&direction, actor->position, *(u8 **)(&movement->target) + 0x10);
                vec_scale_to_length(&direction, &direction, 1.0f);
                vec_scale_to_length(&facing, *(u8 **)(&movement->target) + 0xC0, 1.0f);
                alignment = FastVecDot(&facing, &direction);
                if (alignment > 0.4f) {
                    if (fast_dec_word_timer(&state->timer) != 0) {
                        state->sound_1C4 = snd_play_from_class_bank(14, 0, actor, 0xFBF);
                        state->timer = PAL_FRAMES(FloatToInt(math_random_float_range(180.0f, 240.0f)));
                    }
                } else if (alignment < -0.4f && fast_dec_word_timer(&state->timer) != 0) {
                    snd_play_from_class_bank(11, 0, actor, 0xFBF);
                    state->timer = PAL_FRAMES(FloatToInt(math_random_float_range(180.0f, 240.0f)));
                }
            }
        }
        moby_spawn_tail_marks_pal(actor);
    }
    {
        VoicePoolRow *sound = VOICE_ROW(state->sound_1C0);
        if ((u8 *)sound->voice.moby != actor || sound->voice.state == VOICE_FREE)
            state->sound_1C0 = snd_play_from_class_bank(0, 6, actor, 0xF82);
    }
}
