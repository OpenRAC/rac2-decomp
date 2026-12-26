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
extern void anim_start_blended(void *, int, int, int);
extern void moby_update_ground_check(void *);
extern float fast_vec_dist(void *, void *);
extern int moby_apply_damage_to_object(void *, void *, int);
extern int weapon_select_aim_target(void *, int, int, int, float, float);
extern void rivet_bot_mark_stream(u8 *);

/* Sets up the path robot on its first frame and checks if it was hit. */
void rivet_bot_init_check_hit(Moby *self) {
    EndakoPathActorVars *st = self->pvars;

    if (self->state == 0) {
        st->info.look_range = FloatToInt(20.0f);
        st->info.look_height = FloatToInt(14.399999618530273f);
        st->reaction.state = 7;
        st->reaction.bounce = 0.4000000059604645f;
        st->reaction.behavior = 3;
        st->reaction.radius = 0.5f;
        st->reaction.height = 0.5f;
        st->reaction.min_height = self->position[2] - 2.0f;
        st->move.flags |= 0x15;
        st->move.arrive_distance = 0.05000000074505806f;
        st->move.clearance = 0.25f;
        st->move.radius = 0.5f;
        st->move.max_step_up = 0.75f;
        st->move.max_step_down = 0.75f;
        st->move.max_slope = 0.7853982448577881f;
        st->move.walk_angle = 0.523598849773407f;
        st->info.weight = 3;
        st->move.ground_material = -1;
        st->slot = -1;
        if (st->unk_210 == -1) {
            DeleteMoby(self);
            return;
        }
        moby_set_state(self, 1, 0);
        if (self->next_seq != 0)
            anim_start_blended(self, 0, 0, 0);
    }
    if (self->in_view != 0) {
        if (fast_vec_dist(self->position, g_camera_pose_buffer) < 48.0f) {
            moby_update_ground_check(self);
            self->shadow_range = 0x2D;
        }
    }
    st->move.max_speed = g_rivet_bot_rate_c * 0.01666666753590107f;
    st->move.accel = g_rivet_bot_rate_a * 0.00027777778450399637f;
    st->move.braking = g_rivet_bot_rate_b * 0.00027777778450399637f;
    if (moby_apply_damage_to_object(self, &st->reaction.fade.timer, 0))
        rivet_bot_mark_stream(self);
    weapon_select_aim_target(self, st->unk_214, 0, 0, 16.0f, 0.0f);
}
