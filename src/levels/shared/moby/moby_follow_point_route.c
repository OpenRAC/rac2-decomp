#include "common.h"
#include "structs/path.h"
#include "pvars/point_route.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
#include "structs/flight_motion.h"

extern void moby_init_effect_from_table(void *);
extern void moby_reset_counters_and_flag(void *);
extern void part_l05_spawn_tail_trail_marks(void *);
extern int g_route_l05_flag __attribute__((sda));
extern int g_gate_l05_path_index NOT_SDA;
extern LevelPath *g_paths_l05[];
extern Moby *g_moby_pool_start_l05 MACRO_ADDR;

/* Moves the object along a route of points each frame and restarts it from the route start
   when it is new. */
void moby_follow_point_route(Moby *actor)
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
        moby_init_effect_from_table(actor);
        if (state->is_active != 0)
            level_append_object((int)actor, (int)moby_reset_counters_and_flag, 0, 0);
        g_route_l05_flag = 0;
        return;
    }
    movement = moby_get_motion_data(actor);
    if (movement->is_active == 0)
        return;
    path = g_paths_l05[g_gate_l05_path_index];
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
        movement->state_timer = 2000000;
    } else if (follower_has_reached_target(actor) != 0) {
        int next = state->route_point;
        if (next >= path->count)
            g_route_l05_flag = one;
        else {
            state->route_point = next + 1;
            follower_set_push_vector(actor, &path->points[next]);
            movement->state_timer = 2000000;
        }
    }
    if (g_route_l05_flag == 0) {
        moby_update_movement_state(actor);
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
                        state->timer = FloatToInt(math_random_float_range(180.0f, 240.0f));
                    }
                } else if (alignment < -0.4f && fast_dec_word_timer(&state->timer) != 0) {
                    snd_play_from_class_bank(11, 0, actor, 0xFBF);
                    state->timer = FloatToInt(math_random_float_range(180.0f, 240.0f));
                }
            }
        }
        part_l05_spawn_tail_trail_marks(actor);
    }
    {
        VoicePoolRow *sound = VOICE_ROW(state->sound_1C0);
        if ((u8 *)sound->voice.moby != actor || sound->voice.state == VOICE_FREE)
            state->sound_1C0 = snd_play_from_class_bank(0, 6, actor, 0xF82);
    }
}
