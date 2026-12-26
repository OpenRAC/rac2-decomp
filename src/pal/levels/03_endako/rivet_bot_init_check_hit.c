#include "common.h"
#include "game/moby.h"
#include "vector_math.h"
/* rivet_bot_init_check_hit_pal, the PAL copy of rivet_bot_init_check_hit: the same C, where rename anim_start_blended becomes anim_start_blended_pal; rename moby_apply_damage_to_object becomes moby_apply_damage_to_object_pal; rename rivet_bot_mark_stream becomes rivet_bot_mark_stream_pal. */
#include "pvars/endako_path_actor.h"
#include "structs/moby.h"

extern float g_rivet_bot_rate_c __attribute__((sda));
extern float g_rivet_bot_rate_a __attribute__((sda));
extern float g_rivet_bot_rate_b __attribute__((sda));
extern u8 g_camera_pose_buffer[];
extern void anim_start_blended_pal(void *, int, int, int);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern int weapon_select_aim_target(void *, int, int, int, float, float);
extern void rivet_bot_mark_stream_pal(u8 *);

/* Rivet bot init and hit check: sets it up on its first frame, then marks the stream when it is hit (PAL). */
void rivet_bot_init_check_hit_pal(Moby *moby) {
    EndakoPathActorVars *state = moby->pvars;

    if (moby->state == 0) {
        state->info.look_range = FloatToInt(20.0f);
        state->info.look_height = FloatToInt(14.399999618530273f);
        state->reaction.state = 7;
        state->reaction.bounce = 0.4000000059604645f;
        state->reaction.behavior = 3;
        state->reaction.radius = 0.5f;
        state->reaction.height = 0.5f;
        state->reaction.min_height = moby->position[2] - 2.0f;
        state->move.flags |= 0x15;
        state->move.arrive_distance = 0.05000000074505806f;
        state->move.clearance = 0.25f;
        state->move.radius = 0.5f;
        state->move.max_step_up = 0.75f;
        state->move.max_step_down = 0.75f;
        state->move.max_slope = 0.7853982448577881f;
        state->move.walk_angle = 0.523598849773407f;
        state->info.weight = 3;
        state->move.ground_material = -1;
        state->slot = -1;
        if (state->path == -1) {
            DeleteMoby(moby);
            return;
        }
        moby_set_state(moby, 1, 0);
        if (moby->next_seq != 0)
            anim_start_blended_pal(moby, 0, 0, 0);
    }
    if (moby->in_view != 0) {
        if (fast_vec_dist(moby->position, g_camera_pose_buffer) < 48.0f) {
            moby_update_ground_check(moby);
            moby->shadow_range = 0x2D;
        }
    }
    state->move.max_speed = g_rivet_bot_rate_c * 0.020000001f;
    state->move.accel = g_rivet_bot_rate_a * 0.00040000002f;
    state->move.braking = g_rivet_bot_rate_b * 0.00040000002f;
    if (moby_apply_damage_to_object_pal(moby, &state->reaction.fade.timer, 0))
        rivet_bot_mark_stream_pal(moby);
    weapon_select_aim_target(moby, state->aim_target, 0, 0, 16.0f, 0.0f);
}
