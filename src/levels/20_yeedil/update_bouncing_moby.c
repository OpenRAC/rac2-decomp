#include "common.h"
#include "units.h"
#include "pvars/yeedil_boss.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"

typedef struct {
    unsigned char pad0[0x30];
    float point_x;
    float point_y;
    unsigned char pad1[0x48];
} BouncingMobyRecord;

extern float g_yeedil_grab_turn_scale __attribute__((sda));

extern float g_yeedil_jump_velocity_scale __attribute__((sda));

extern BouncingMobyRecord *g_cuboids_l20;


/* Makes the enemy fall and bounce on the ground while it turns toward the hero or its target. Returns 1 when the bouncing has stopped. */
int UpdateBouncingMoby(Moby *moby) {
    Moby *self = moby;
    YeedilBossVars *vars = moby->pvars;
    HeroMotion *hero_pos;
    float value;
    int path_index;
    BouncingMobyRecord *path_point;

    ApproachValue(&self->anim_speed, 1.0f, PER_SEC(2));

    if (self->prev_state == 2) {
        StepAngleTowardTarget(&vars->grab_turn, 1, 0.0f, g_yeedil_grab_turn_scale * DEG_PER_SEC_SQ(30));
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
        path_index = vars->path_index;
        path_point = (BouncingMobyRecord *)((path_index << 7) + (unsigned int)g_cuboids_l20);
        value = fast_arc_tan(path_point->point_x - self->position[0], path_point->point_y - self->position[1]);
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
        if (velocity < PER_SEC(1)) {
            vars->move.velocity[2] = 0;
            return 1;
        }
    }
    return 0;
}
