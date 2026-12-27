#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/yeedil_boss.h"

typedef struct {
    unsigned char pad0[0x30];
    float f30;
    float f34;
    unsigned char pad1[0x48];
} BouncingMobyRecord;
extern float g_yeedil_grab_turn_scale __attribute__((sda));
extern float g_yeedil_jump_velocity_scale __attribute__((sda));
extern BouncingMobyRecord *g_cuboids_l20;

/* Makes the enemy fall and bounce on the ground while it turns toward the hero or its target. Returns 1 when the bouncing has stopped. (PAL) */
int UpdateBouncingMoby_pal(Moby *moby) {
    Moby *self = moby;
    YeedilBossVars *vars = moby->pvars;
    HeroMotion *hero_pos;
    float value;
    int link_index;
    BouncingMobyRecord *path_point;

    ApproachValue(&self->anim_speed, 1.0f, PAL_SPEED(PER_SEC(2)));

    if (self->prev_state == 2) {
        StepAngleTowardTarget(&vars->grab_turn, 1, 0.0f, g_yeedil_grab_turn_scale * PAL_SPEED(DEG_PER_SEC_SQ(30)));
    }
    value = vars->move.velocity[2];
    self->position[2] += value;

    vars->move.velocity[2] -= vars->move.gravity;

    if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
        float value;
        hero_pos = &g_hero.motion;
        value = vec_distance_xy(hero_pos, self->position);
        if (value <= 4.0f) {
            value = g_hero.motion.pos[2];
            value += 5.0f;
            g_hero.motion.pos[2] = value;
            value = coll_probe_ground_height_below(hero_pos, 0, 0.5f);
            g_hero.motion.pos[2] = value;
            g_hero.move_lock_timer = 5;
            g_hero.collision_off_frames = 5;
        }
        link_index = vars->path_index;
        path_point = (BouncingMobyRecord *)((link_index << 7) + (unsigned int)g_cuboids_l20);
        value = fast_arc_tan(path_point->f30 - self->position[0], path_point->f34 - self->position[1]);
        moby_start_effect_from_entry(self, value);

    } else {
        moby_start_effect_from_entry(self, fast_arc_tan(
            g_hero.motion.pos[0] - self->position[0],
            g_hero.motion.pos[1] - self->position[1]));
    }

    if (self->position[2] <= vars->move.ground_height) {
        float velocity;
        self->position[2] = vars->move.ground_height;
        PlayMobySound(0, 0, self);
        velocity = vars->move.velocity[2] * -g_yeedil_jump_velocity_scale;
        vars->move.velocity[2] = velocity;
        if (velocity < PAL_SPEED(PER_SEC(1))) {
            vars->move.velocity[2] = 0;
            return 1;
        }
    }
    return 0;
}

extern float g_yeedil_jump_small_angle __attribute__((sda));
extern float g_yeedil_jump_angle __attribute__((sda));
extern float g_yeedil_jump_accel __attribute__((sda));
extern float g_yeedil_jump_height __attribute__((sda));

/* Gets the enemy ready to jump. It picks the turn speed, remembers the ground height and works out how fast to go up. (PAL) */
void yeedil_boss_start_jump_pal(Moby *actor)
{
    YeedilBossVars *state = actor->pvars;
    moby_set_controller_speed_limits((unsigned char *)actor, 0.0f, 0.0f,
                 g_yeedil_jump_small_angle * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                 g_yeedil_jump_angle * PAL_SPEED(DEG_PER_SEC(1)));
    state->move.gravity = g_yeedil_jump_accel * PAL_ACCEL(PER_SEC_SQ(1));
    state->move.ground_height = coll_probe_ground_height_below(actor->position, 0, 0.5f);
    qzero(state->move.velocity);
    state->move.velocity[2] = square_root(state->move.gravity * 2.0f * g_yeedil_jump_height);
}
