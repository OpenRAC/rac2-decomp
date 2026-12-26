#include "names.h"
/* func_PAL_L03_00422F18, the PAL copy of func_L03_0041DAD0: the same C, where rename func_002A7470 becomes func_PAL_002A7E68; rename func_002B0ED8 becomes func_PAL_002B1A50; rename func_L03_0041E240 becomes func_PAL_L03_00423688. */
#include "common.h"
#include "pvars/endako_path_actor.h"
#include "structs/moby.h"

extern int FloatToInt(float);
extern void moby_set_state(void *, int, int);
extern float g_rivet_bot_rate_c __attribute__((sda));
extern float g_rivet_bot_rate_a __attribute__((sda));
extern float g_rivet_bot_rate_b __attribute__((sda));
extern u8 g_camera_pose_buffer[];
extern void DeleteMoby(void *);
extern void anim_start_blended_pal(void *, int, int, int);
extern void moby_update_ground_check(void *);
extern float fast_vec_dist(void *, void *);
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
        if (state->unk_210 == -1) {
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
    weapon_select_aim_target(moby, state->unk_214, 0, 0, 16.0f, 0.0f);
}
