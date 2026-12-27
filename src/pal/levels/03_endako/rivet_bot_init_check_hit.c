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
void rivet_bot_init_check_hit_pal(Moby *self) {
    EndakoPathActorVars *st = self->pvars;

    if (self->state == 0) {
        st->info.look_range = FloatToInt(20.0f);
        st->info.look_height = FloatToInt(14.4f);
        st->reaction.state = 7;
        st->reaction.bounce = 0.4f;
        st->reaction.behavior = 3;
        st->reaction.radius = 0.5f;
        st->reaction.height = 0.5f;
        st->reaction.min_height = self->position[2] - 2.0f;
        st->move.flags |= 0x15;
        st->move.arrive_distance = 0.05f;
        st->move.clearance = 0.25f;
        st->move.radius = 0.5f;
        st->move.max_step_up = 0.75f;
        st->move.max_step_down = 0.75f;
        st->move.max_slope = DEG(45);
        st->move.walk_angle = DEG(30);
        st->info.weight = 3;
        st->move.ground_material = -1;
        st->slot = -1;
        if (st->path == -1) {
            DeleteMoby(self);
            return;
        }
        moby_set_state(self, ENDAKO_ACTOR_STANDS, ENDAKO_ACTOR_IS_CALM);
        if (self->next_seq != 0)
            anim_start_blended_pal(self, 0, 0, 0);
    }
    if (self->in_view != 0) {
        if (fast_vec_dist(self->position, g_camera_l03.pos) < 48.0f) {
            moby_update_ground_check(self);
            self->shadow_range = 0x2D;
        }
    }
    st->move.max_speed = g_rivet_bot_rate_c * PAL_SPEED(PER_SEC(1));
    st->move.accel = g_rivet_bot_rate_a * PAL_ACCEL(PER_SEC_SQ(1));
    st->move.braking = g_rivet_bot_rate_b * PAL_ACCEL(PER_SEC_SQ(1));
    if (moby_apply_damage_to_object_pal(self, &st->reaction.fade.timer, 0))
        rivet_bot_mark_stream_pal(self);
    weapon_select_aim_target(self, st->aim_target, 0, 0, 16.0f, 0.0f);
}
