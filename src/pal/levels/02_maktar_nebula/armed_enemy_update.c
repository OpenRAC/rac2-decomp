#include "include_asm.h"

#include "common.h"
#include "pvars/armed_enemy.h"
#include "structs/moby.h"

extern char g_camera_l02_position;
extern float fast_vec_dist(void *, void *);
extern int FloatToInt(float);
extern void anim_start_blended_pal(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern int math_random_int_below(int);
extern float math_random_float_range(float, float);
extern void moby_update_ground_check(char *);
extern void *moby_get_hit(char *, int, int);
extern int moby_apply_damage_to_object_pal(char *, char *, int);
extern void armed_enemy_find_partner(char *);
extern int armed_enemy_is_holding_in_attack(char *, void *);
extern void part_spawn_dust_pairs_pal(char *, int);
extern void enemy_release_effect_record(char *);
extern void armed_enemy_drop_held_and_reset_pal(char *, int, int);

/* State 0 of the actor: fills its state record (a random heading of 10 to 30 degrees, either
   sign, then about twenty constants), queues func_L02_003D2390; then, while it is drawn, the
   per-frame part (the pulse test against D_L02_001BA500, the 0x15/0x10 animation switch,
   func_PAL_L02_003D64F8 and func_L02_003D1998).
   Spelling: the signed heading is a variable of its own, set after the coin flip and stored
   first. Its pseudo then crosses no call, so sched1 ties its store to that call by an
   anti-dependence (priority 3) and the zero store at 0x2F4 goes first, as in retail; stored
   from `ang` itself, the two stores tie at priority 4 and the dying `ang` wins. The constant
   stores come out in an order of the scheduler's own (the statement order below is the
   measured one), and 0.017453294f, 1.5707965f and 0.52359885f are retail's bits. */

void armed_enemy_update_pal(Moby *self) {
    ArmedEnemyVars *state = self->pvars;
    float ang;
    float dir;
    char *part;

    if (self->state == 0) {
        state->blocks.move = &state->move.radius;
        state->info.look_range = FloatToInt(15.0f);
        state->info.look_height = FloatToInt(16.0f);
        ang = math_random_float_range(10.0f, 30.0f) * 0.017453294f;
        if (math_random_int_below(2) != 0)
            dir = -ang;
        else
            dir = ang;
        state->unk_2E8 = dir;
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
        state->move.max_slope = 1.5707965f;
        state->move.walk_angle = 0.52359885f;
        state->timer = 0;
        state->move.arrive_distance = 0.01f;
        state->move.gravity = 0.008f;
        state->info.weight = 3;
        state->info.unk_09 = 1;
        state->info.aim_height = 0.75f;
        if (math_random_int_below(2) == 0)
            self->flags |= MOBY_MIRRORED;
        *(s32 *)&state->child = 0;
        enemy_release_effect_record(self);
    }
    if (self->in_view != 0) {
        if (fast_vec_dist(self->position, &g_camera_l02_position) < 24.0f) {
            moby_update_ground_check(self);
            self->shadow_range = 0x16;
        }
        if (self->in_view != 0 && self->state >= 3) {
            state->reaction.special_damage = 1.0f;
            part = moby_get_hit(self, 0x10000, 1);
            if (part != 0) {
                state->reaction.special_damage = 1.0f;
                if (armed_enemy_is_holding_in_attack(self, part) != 0) {
                    state->reaction.state = 0x13;
                    moby_apply_damage_to_object_pal(self, &state->reaction.fade.timer, 1);
                    state->reaction.state = 0x14;
                    if ((s32)state->child != 0 && state->timer == 0 &&
                        self->in_view != 0) {
                        part_spawn_dust_pairs_pal((char *)(s32)state->child + 0x10, 2);
                        state->timer = 0x32;
                    }
                } else {
                    moby_apply_damage_to_object_pal(self, &state->reaction.fade.timer, 0);
                }
            } else {
                moby_apply_damage_to_object_pal(self, &state->reaction.fade.timer, 0);
            }
            if (state->info.health <= 0.0f && self->state != 0x15) {
                moby_set_state(self, 0x15, 7);
                if (self->next_seq != 0x10)
                    anim_start_blended_pal(self, 0x10, 0, 0);
            }
            if (self->state >= 2 && state->info.morph == 2)
                armed_enemy_drop_held_and_reset_pal(self, 1, 1);
            armed_enemy_find_partner(self);
        }
    }
}

