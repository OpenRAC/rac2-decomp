#include "common.h"
#include "pvars/yeedil_boss.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef struct {
    unsigned char pad0[0x30];
    float point_x;
    float point_y;
    unsigned char pad1[0x48];
} Rec_42550;

extern float g_yeedil_grab_turn_scale __attribute__((sda));

extern float g_yeedil_jump_velocity_scale __attribute__((sda));

extern Rec_42550 *g_linked_moby_table;

extern float ApproachValue(float *, float, float);

extern void StepAngleTowardTarget(char *, int, float, float);

extern float vec_distance_xy(char *, char *);

extern float coll_probe_ground_height_below(void *, int, float);

extern float fast_arc_tan(float, float);

extern int moby_start_effect_from_entry(char *, float);

extern int PlayMobySound(int, int, char *);

/* Makes the enemy fall and bounce on the ground while it turns toward the hero or its target. Returns 1 when the bouncing has stopped. */
int UpdateBouncingMoby(Moby *moby) {
    Moby *self = moby;
    YeedilBossVars *vars = moby->pvars;
    Hero *hero;
    char *hero_pos;
    float value;
    int path_index;
    Rec_42550 *path_point;

    ApproachValue(&self->anim_speed, 1.0f, 0.033333335f);

    if (self->prev_state == 2) {
        StepAngleTowardTarget(&vars->grab_turn, 1, 0.0f, g_yeedil_grab_turn_scale * 0.00014544412f);
    }
    value = vars->move.velocity[2];
    hero = &g_hero;
    self->position[2] += value;

    vars->move.velocity[2] -= vars->move.gravity;

    if (hero->state.current == HERO_STATE_SURFACE_HURT) {
        float value;
        hero_pos = &hero->motion;
        value = vec_distance_xy(hero_pos, self->position);
        if (value <= 4.0f) {
            value = hero->motion.pos[2];
            value += 5.0f;
            hero->motion.pos[2] = value;
            value = coll_probe_ground_height_below(hero_pos, 0, 0.5f);
            hero->motion.pos[2] = value;
            hero->move_lock_timer = 5;
            hero->collision_off_frames = 5;
        }
        path_index = vars->path_index;
        path_point = (Rec_42550 *)((path_index << 7) + (unsigned int)g_linked_moby_table);
        value = fast_arc_tan(path_point->point_x - self->position[0], path_point->point_y - self->position[1]);
        moby_start_effect_from_entry(self, value);

    } else {
        moby_start_effect_from_entry(self, fast_arc_tan(
            hero->motion.pos[0] - self->position[0],
            hero->motion.pos[1] - self->position[1]));
    }

    if (self->position[2] <= vars->move.ground_height) {
        float velocity;
        self->position[2] = vars->move.ground_height;
        PlayMobySound(0, 0, self);
        velocity = vars->move.velocity[2] * -g_yeedil_jump_velocity_scale;
        vars->move.velocity[2] = velocity;
        if (velocity < 0.016666668f) {
            vars->move.velocity[2] = 0;
            return 1;
        }
    }
    return 0;
}
