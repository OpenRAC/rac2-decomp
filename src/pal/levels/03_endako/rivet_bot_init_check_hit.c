#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
/* rivet_bot_init_check_hit_pal, the PAL copy of rivet_bot_init_check_hit: the same C, where rename anim_start_blended becomes anim_start_blended_pal; rename moby_apply_damage_to_object becomes moby_apply_damage_to_object_pal; rename rivet_bot_mark_stream becomes rivet_bot_mark_stream_pal. */
#include "pvars/endako_path_actor.h"
#include "structs/moby.h"

extern float g_rivet_bot_rate_c __attribute__((sda));
extern float g_rivet_bot_rate_a __attribute__((sda));
extern float g_rivet_bot_rate_b __attribute__((sda));
extern CameraSystem g_camera_l03;
extern void anim_start_blended_pal(void *, int, int, int);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern int weapon_select_aim_target(void *, int, int, int, float, float);
extern void rivet_bot_mark_stream_pal(u8 *);

/* Rivet bot init and hit check: sets it up on its first frame, then marks the stream when it is hit (PAL). */
void rivet_bot_init_check_hit_pal(Moby *moby) {
    EndakoPathActorVars *state = moby->pvars;

    if (moby->state == 0) {
        state->info.look_range = FloatToInt(20.0f);
        state->info.look_height = FloatToInt(14.4f);
        state->reaction.state = 7;
        state->reaction.bounce = 0.4f;
        state->reaction.behavior = 3;
        state->reaction.radius = 0.5f;
        state->reaction.height = 0.5f;
        state->reaction.min_height = moby->position[2] - 2.0f;
        state->move.flags |= 0x15;
        state->move.arrive_distance = 0.05f;
        state->move.clearance = 0.25f;
        state->move.radius = 0.5f;
        state->move.max_step_up = 0.75f;
        state->move.max_step_down = 0.75f;
        state->move.max_slope = DEG(45);
        state->move.walk_angle = DEG(30);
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
        if (fast_vec_dist(moby->position, g_camera_l03.pos) < 48.0f) {
            moby_update_ground_check(moby);
            moby->shadow_range = 0x2D;
        }
    }
    state->move.max_speed = g_rivet_bot_rate_c * PAL_SPEED(PER_SEC(1));
    state->move.accel = g_rivet_bot_rate_a * PAL_ACCEL(PER_SEC_SQ(1));
    state->move.braking = g_rivet_bot_rate_b * PAL_ACCEL(PER_SEC_SQ(1));
    if (moby_apply_damage_to_object_pal(moby, &state->reaction.fade.timer, 0))
        rivet_bot_mark_stream_pal(moby);
    weapon_select_aim_target(moby, state->aim_target, 0, 0, 16.0f, 0.0f);
}
