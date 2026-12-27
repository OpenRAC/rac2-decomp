#include "common.h"
#include "structs/impact.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/moby.h"
#include "pvars/armed_enemy.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/particles.h"

/* A unit of its own so that the call to armed_enemy_drop_held_and_reset goes through its symbol: USA v2.00
   has that function as assembly at an address of its own, and a call within one object can
   only reach the object's own copy. */

extern CameraSystem g_camera_l02;
extern void armed_enemy_find_partner(char *);
extern int armed_enemy_is_holding_in_attack(char *, void *);
extern void enemy_release_effect_record(char *);
extern void armed_enemy_drop_held_and_reset(char *, int, int);

/* State 0 of the actor: fills its state record (a random heading of 10 to 30 degrees, either
   sign, then about twenty constants), queues enemy_release_effect_record; then, while it is drawn, the
   per-frame part (the pulse test against g_camera_eye_l02, the 0x15/0x10 animation switch,
   armed_enemy_drop_held_and_reset and armed_enemy_find_partner).
   Spelling: the signed heading is a variable of its own, set after the coin flip and stored
   first. Its pseudo then crosses no call, so sched1 ties its store to that call by an
   anti-dependence (priority 3) and the zero store at 0x2F4 goes first, as in retail; stored
   from `ang` itself, the two stores tie at priority 4 and the dying `ang` wins. The constant
   stores come out in an order of the scheduler's own (the statement order below is the
   measured one), and DEG(1), DEG(90) and DEG(30) are retail's bits. */
/* Sets up the armed enemy on its first frame, then each frame checks for hits, plays the death animation when its health runs out and runs its partner logic. */
void armed_enemy_update(Moby *self) {
    ArmedEnemyVars *state = self->pvars;
    float ang;
    float dir;
    Impact *found_target;

    if (self->state == 0) {
        state->blocks.move = &state->move.radius;
        state->info.look_range = FloatToInt(15.0f);
        state->info.look_height = FloatToInt(16.0f);
        ang = math_random_float_range(10.0f, 30.0f) * DEG(1);
        if (math_random_int_below(2) != 0)
            dir = -ang;
        else
            dir = ang;
        state->turn_direction = dir;
        state->reaction.state = 0x14;
        state->reaction.behavior = 7;
        state->reaction.radius = 1.3f;
        state->reaction.height = 1.3f;
        state->reaction.burn_particles = 2;
        state->move.run_anim = 3;
        state->reaction.bounce = 0.4f;
        state->move.turn_left_anim = 5;
        state->move.max_step_up = 0.3f;
        state->move.walk_anim = 2;
        state->move.max_anim_speed = 0.5f;
        state->move.radius = 1.0f;
        state->move.clearance = 0.2f;
        state->move.max_step_down = 0.3f;
        state->move.max_slope = DEG(90);
        state->move.walk_angle = DEG(30);
        state->timer = 0;
        state->move.arrive_distance = 0.01f;
        state->move.gravity = PER_SEC_SQ(20);
        state->info.weight = 3;
        state->info.is_living = 1;
        state->info.aim_height = 0.75f;
        if (math_random_int_below(2) == 0)
            self->flags |= MOBY_MIRRORED;
        state->child = 0;
        enemy_release_effect_record(self);
    }
    if (self->in_view != 0) {
        if (fast_vec_dist(self->position, g_camera_l02.pos) < 24.0f) {
            moby_update_ground_check(self);
            self->shadow_range = 0x16;
        }
        if (self->in_view != 0 && self->state >= ARMED_ENEMY_STANDS) {
            state->reaction.special_damage = 1.0f;
            found_target = moby_get_hit(self, 0x10000, 1);
            if ((char *)found_target != 0) {
                state->reaction.special_damage = 1.0f;
                if (armed_enemy_is_holding_in_attack(self, found_target) != 0) {
                    state->reaction.state = 0x13;
                    moby_apply_damage_to_object(self, &state->reaction.fade.timer, 1);
                    state->reaction.state = 0x14;
                    if ((int)(void *)state->child != 0 && state->timer == 0 &&
                        self->in_view != 0) {
                        part_spawn_dust_pairs(state->child->position, 2);
                        state->timer = 0x3C;
                    }
                } else {
                    moby_apply_damage_to_object(self, &state->reaction.fade.timer, 0);
                }
            } else {
                moby_apply_damage_to_object(self, &state->reaction.fade.timer, 0);
            }
            if (state->info.health <= 0.0f && self->state != 0x15) {
                moby_set_state(self, 0x15, ARMED_ENEMY_IS_HIT);
                if (self->next_seq != 0x10)
                    anim_start_blended(self, 0x10, 0, 0);
            }
            if (self->state >= 2 && state->info.morph == 2)
                armed_enemy_drop_held_and_reset(self, 1, 1);
            armed_enemy_find_partner(self);
        }
    }
}
