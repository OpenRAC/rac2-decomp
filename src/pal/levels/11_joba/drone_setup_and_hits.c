#include "names.h"
/* func_PAL_L11_0043F9A8, the PAL copy of func_L11_0043A3F8: the same C, where the value at 0xAC and
   the four func_002B60B0 arguments take their 50 Hz values. */
#include "common.h"
#include "pvars/tumbling_fighter.h"
#include "structs/moby.h"

extern int FloatToInt(float);
extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern void anim_start_blended_pal(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern void drone_kill_with_effects_pal(char *);
extern int moby_apply_damage_to_object_pal(char *, char *, int);
extern int weapon_select_aim_target(char *, int, int, int, float, float);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(char *);
extern char g_camera_l11_position[];

/* Sets up the flying drone on its first frame, then each frame handles hits and checks whether the
   hero is very close (PAL: 50 Hz values). */
void drone_setup_and_hits_pal(Moby *object) {
    TumblingFighterVars *state = object->pvars;

    if (object->state == 0) {
        state->info.look_range = FloatToInt(15.0f);
        state->info.look_height = FloatToInt(12.0f);
        state->reaction.radius = 1.0f;
        state->reaction.state = 6;
        state->reaction.behavior = 2;
        state->reaction.bounce = 0.15f;
        state->move.radius = 1.0f;
        state->move.clearance = 0.4f;
        state->move.max_step_up = 0.3f;
        state->move.max_step_down = 0.3f;
        state->move.max_slope = 1.5707965f;
        state->move.walk_angle = 0.52359885f;
        state->move.arrive_distance = 2.0f;
        state->move.gravity = 0.004f;
        *(s32 *)&state->reaction.height = 0;
        moby_set_controller_speed_limits(object, 0.4f, 0.40000004f,
                      0.0025132746f, 0.062831864f);
        if (state->info.max_health == 0) {
            state->info.max_health = 10;
            state->info.health = 10;
        }
        if (object->next_seq != 1)
            anim_start_blended_pal(object, 1, 0, 0);
        moby_set_state(object, 1, -1);
        drone_kill_with_effects_pal(object);
    }
    if (object->state >= 4)
        moby_apply_damage_to_object_pal(object, &state->reaction.fade.timer, 0);
    if (object->state >= 3 &&
        state->info.morph == 2)
        drone_kill_with_effects_pal(object);
    state->sees_target = weapon_select_aim_target(object, state->aim_target,
                                         0, 0, 255.0f, 255.0f);
    if (object->in_view != 0) {
        if (fast_vec_dist(object->position, g_camera_l11_position) < 48.0f) {
            moby_update_ground_check(object);
            object->shadow_range = 45;
        }
    }
}

