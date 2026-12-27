#include "common.h"
#include "pvars/combat_actor.h"
#include "moby_classes.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/impact.h"
extern CameraSystem g_camera_l02;
extern void enemy_attach_turn_child_parts_pal(float, void *, void *, int, void *);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void actor_tear_down_pal(char *);
extern void actor_update_loop_effect(char *);
extern Vec4 g_zero_vector_l02 __attribute__((sda));
/* Update with a lazy start: the first call (state byte +0x20 still 0) sets the actor up (a random
   sway angle of 15 to 40 degrees, either sign, two random bytes from 15 and 12, its speed and
   timing words), registers it and runs actor_tear_down_pal; every call then fires moby_update_ground_check when
   the player is within 24 units, turns the angle by the rate at +0x4CC, updates the effect,
   and for a visible actor of state 3 or more looks for the object of class 0xA03 / 0xB89 that
   it is attached to and releases it. */
void swaying_actor_update_pal(Moby *actor) {
    CombatActorVars *vars = actor->pvars;
    float sway_angle;

    if (actor->state == 0) {
        vars->blocks.move = &vars->move;
        sway_angle = math_random_float_range(15.0f, 40.0f) * DEG(1);
        vars->turn_direction = (math_random_int_below(2) != 0) ? -sway_angle : sway_angle;
        vars->info.look_range = FloatToInt(15.0f);
        vars->info.look_height = FloatToInt(12.0f);
        if (math_random_int_below(2) == 1)
            actor->flags |= MOBY_MIRRORED;
        vars->turn_degrees = 8.0f;
        vars->reaction.radius = 0.8f;
        vars->reaction.state = 10;
        vars->reaction.behavior = 5;
        vars->reaction.height = 0.8f;
        vars->reaction.bounce = 0.4f;
        vars->move.max_step_up = 0.4f;
        vars->move.radius = 0.6f;
        vars->move.clearance = 0.2f;
        vars->move.max_step_down = 0.4f;
        vars->parts_angle = 0.0f;
        vars->move.max_slope = DEG(90);
        vars->move.walk_angle = DEG(30);
        vars->move.gravity = 0.008f;
        vars->info.weight = 3;
        vars->info.morph = 1;
        enemy_spawn_child_parts(actor, vars->parts, 0, 1);
        vars->has_attack_turn = 0;
        actor_tear_down_pal(actor);
    }
    if (actor->in_view != 0) {
        if (fast_vec_dist(actor->position, g_camera_l02.pos) < 24.0f) {
            moby_update_ground_check(actor);
            actor->shadow_range = 0x16;
        }
    }
    vars->parts_angle = FastAddRotations(vars->parts_angle, vars->turn_degrees * DEG(1));
    enemy_attach_turn_child_parts_pal(vars->parts_angle, actor, vars->parts, 1, &g_zero_vector_l02);
    group_sync_counter(actor, &vars->group_glow_time);
    if (actor->in_view != 0 && actor->state >= 3) {
        Impact *contact = moby_get_hit(actor, 0x10000, 1);

        if (contact != 0 && *(char **)(&contact->source) != 0 && actor->in_view == 0 &&
            (contact->source->oclass == MOBY_CLASS_SND_EMITTER ||
             contact->source->oclass == MOBY_CLASS_BEAM_HAZARD))
            *(int *)(&contact->damage) = 0;
        if (moby_apply_damage_to_object_pal(actor, &vars->reaction, 0) == 5) {
            vars->reaction.spin[0] = 0;
            vars->reaction.spin[1] = PAL_SPEED(PER_SEC(DEG(2880)));
        }
        if (actor->state >= 2 && vars->info.morph == 2)
            actor_tear_down_pal(actor);
        actor_update_loop_effect(actor);
    }
}
