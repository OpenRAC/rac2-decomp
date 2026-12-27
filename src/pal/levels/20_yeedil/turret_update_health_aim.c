#include "common.h"
#include "moby_classes.h"
#include "pal_units.h"
#include "structs/impact.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/hero.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/yeedil_turret.h"
extern float g_turret_health_aim_scale __attribute__((sda));
extern float moby_update_aim_target_strength_pal(char *, char *);
extern int weapon_select_aim_target(char *, int, void *, int, float, float);
extern void turret_death_burst_pal(char *);

/* Handles the turret's health and aim target: sets it up on the first frame, takes damage from hits, and blows up when its health reaches zero. */
void turret_update_health_aim_pal(Moby *moby) {
    YeedilTurretVars *state;
    Impact *hit;
    Moby *hitter;
    short hit_class;
    float damage;

    state = moby->pvars;
    if (moby->state == 0) {
        moby_set_state(moby, 1, -1);
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby->collision = 0;
        qcopy(state->last_position, moby->position);
        moby->scale =
            moby->pclass->scale * g_turret_health_aim_scale;
        state->voice_index = -1;
    }
    if (moby->state == 1) {
        return;
    }
    hit = moby_get_hit(moby, 0x10000, 0);
    if (hit != 0) {
        hitter = hit->source;
        if ((unsigned int *)hitter != 0) {
            hit_class = hitter->oclass;
            if (hit_class == MOBY_CLASS_PROJECTILE_5 || hit_class == MOBY_CLASS_TARGETED_PROJECTILE_BURSTS) {
                hit = 0;
            }
        }
    }
    damage = moby_update_aim_target_strength_pal(moby, hit);
    ApproachValue(&state->info.health, 0.0f, damage);
    moby->hit_slot = MOBY_NO_HIT;
    if (state->info.health == 0.0f) {
        turret_death_burst_pal(moby);
        moby->hit_slot = MOBY_NO_HIT;
        moby_set_state(moby, 1, -1);
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
    }
    if (moby->state == 5) {
        return;
    }
    {
    char *owner = state->selected;
    if (owner != 0) {
        *(u32 *)&state->aim.moby = (u32)owner;
        qcopy(state->aim.position, (owner + 0x10));
        state->aim.position[2] = state->aim.position[2] + 0.5f;
        return;
    }
    }
    weapon_select_aim_target(moby, state->aim_target, 0, 0, 1024.0f, 37.0f);
    if ((u32)state->aim.moby != 0) {
        return;
    }
    {
        Hero *base = ((u32 *)&g_hero);
        *(u32 *)&state->aim.moby = (u32)base->moby;
        qcopy(state->aim.position, ((char *)base->motion.near_ground_point));
    }
}

extern float g_turret_bob_amplitude __attribute__((sda));
extern float g_turret_bob_phase __attribute__((sda));
extern float g_turret_bob_amount __attribute__((sda));
extern void turret_turn_toward_target_pal(char *);

/* Ends each turret frame: counts the frame, bobs the turret up and down, and turns its aim. */
void turret_update_bob_aim_pal(Moby *moby) {
    YeedilTurretVars *state = moby->pvars;
    u16 frame = moby->state_time;
    float r;

    moby->state_time = frame + 1;
    if (moby->in_view) {
        qcopy(moby->position, state->last_position);
        r = g_turret_bob_phase;
        r = FastAddRotations(state->phase, r * PAL_SPEED(DEG_PER_SEC(1)));
        state->phase = r;
        r = FastSin(r);
        {
            float amount = g_turret_bob_amount;
            moby->position[2] = moby->position[2] + g_turret_bob_amplitude * r;
            part_queue_ground_shadow(moby, amount);
        }
    }
    if ((moby->flags ^ 1) & 1) {
        turret_turn_toward_target_pal(moby);
    }
}

extern float g_turret_move_accel __attribute__((sda));
extern float g_turret_move_max_speed __attribute__((sda));
extern float g_turret_turn_gain __attribute__((sda));

/* Moves the turret toward its target spot, works out how far it must turn, and returns the distance still to go. */
float turret_move_toward_target_pal(Moby *moby) {
    YeedilTurretVars *state = moby->pvars;
    char *saved_pos = state->last_position;
    char *src = moby->position;
    float to_target[4] __attribute__((aligned(16)));
    float aim_delta[4] __attribute__((aligned(16)));
    float speed;
    float distance;
    float a;
    float turn_gain;
    float pitch;

    FastVecSub(to_target, state->goal, state->last_position);
    speed = FastVecLength(state->move.velocity);
    distance = FastVecLength(to_target);
    math_approach_target_with_braking(&speed, distance, g_turret_move_accel * PAL_ACCEL(PER_SEC_SQ(1)),
                  g_turret_move_accel * PAL_ACCEL(PER_SEC_SQ(1)),
                  g_turret_move_max_speed * PAL_SPEED(PER_SEC(1)));
    vec_scale_to_length(state->move.velocity, to_target, speed);
    qcopy(src, saved_pos);
    hero_set_control_motion_and_step(moby, state->move.velocity);
    qcopy(saved_pos, src);
    vec_transform_by_object_or_given(moby, aim_delta, state->move.velocity, 0);
    turn_gain = g_turret_turn_gain;
    a = aim_delta[1] * -turn_gain;
    state->yaw = a;
    state->pitch = aim_delta[0] * turn_gain;
    if (a > DEG(45)) {
        state->yaw = DEG(45);
    } else if (a < -DEG(45)) {
        state->yaw = -DEG(45);
    }
    pitch = state->pitch;
    if (pitch > DEG(45)) {
        state->pitch = DEG(45);
    } else if (pitch < 0.0f) {
        state->pitch = 0.0f;
    }
    return distance;
}
