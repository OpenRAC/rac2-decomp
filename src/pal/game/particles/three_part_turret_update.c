#include "names.h"
/* three_part_turret_update_pal, the PAL copy of three_part_turret_update in its own unit: the state
   routine of a hovering enemy, the same C with its timers and blends at 50 Hz.
   The steering target the turn calls read is the hero field at 0x2290 (a
   struct field of g_hero, not a separate symbol): its first read, in
   state 5, records the hero's split high part in gcse's expression table
   before the position self+0x10, which gives retail's insertion order at
   the head of state 13. */
#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/particles.h"
#include "structs/three_part_turret.h"

#define KEEP_BEHAVIOR -1 /* for moby_set_state */
#define WALK_SPEEDS PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360))
#define RUN_SPEEDS PER_SEC_SQ(16), PER_SEC(8), DEG_PER_SEC(4), PER_SEC(DEG(360))

extern float FastDiffRots(float, float);
extern void euler_rotation_basis(void *, void *);
extern float math_step_value_toward_target(void *value, void *velocity, float target, float step, float acceleration,
    float maximum);

typedef struct {
    u8 pad000[0x60];
    u8 dispatch[0x1E0];
    s16 timer;          /* 0x240 */
    s16 pad242;
    s16 mode;           /* 0x244 */
    s16 alerted;        /* 0x246 */
    u8 pad248[0x8];
    u8 height[4];       /* 0x250 */
    float range;        /* 0x254 */
    int path;           /* 0x258 */
    u8 turn[4];         /* 0x25C */
    u8 pitch[4];        /* 0x260 */
    int active;         /* 0x264 */
    u8 sway[4];         /* 0x268 */
    u8 tilt[4];         /* 0x26C */
    void *parts[3];     /* 0x270 */
    u8 pad27C[0x4];
    int hold;           /* 0x280 */
    u8 pad284[0x8];
    int ticks;          /* 0x28C */
    u8 pad290[0x4];
    int open;           /* 0x294 */
    u8 pad298[0x4];
    float fade;         /* 0x29C */
    u8 pad2A0[0xB0];
    Vec4 home;        /* 0x350 */
} ThreePartTurretVars2;

extern char g_str_turret_ticks_debug[];

extern void STUB_printf(const char *, ...);
extern void gfx_register_world_draw_callback(void (*)(Moby *), Moby *);
extern void anim_start_blended_pal(Moby *, int, int, int);
extern int coll_test_hit_at_bone(Moby *, int, float, float, int, float, int, int, int);
extern float math_spring_float_to_goal(f32 *, float, void *, float, float, float);
extern float vec_spring_to_target(f32 *, void *, void *, float, float, float);
extern int moby_dispatch_action_by_kind_pal(Moby *, void *);
extern int moby_turn_toward_target_and_step_pal(Moby *, float *, float);
extern int moby_step_controller_pal(Moby *, void *, float);
extern void three_part_turret_init_update_pal(Moby *);
extern void three_part_turret_update_parts_pal(Moby *);

/* Updates the three-part turret each frame: its moods, rises, path following and attacks (PAL: 50 Hz timings). */
void three_part_turret_update_pal(Moby *self)
{
    ThreePartTurretVars2 *vars = self->pvars;
    Vec4 target, delta;
    float ground, frame, goal; /* goal: a height below the ground, so that it does not slow down */
    int result; /* 1: it is dead, 2: the reaction to the hit is over (assumed) */

    three_part_turret_init_update_pal(self);
    switch (self->behavior) {
    case TURRET_BEHAVIOR_WAIT:
        if (moby_enters_behavior(self))
            moby_set_controller_speed_limits(self, 0.0032000002f, PAL_SPEED(PER_SEC(4)), 0.0016755164f, 0.12566373f);
        if (vars->mode == 2 && vars->active) {
            moby_set_state(self, TURRET_WAKES, TURRET_BEHAVIOR_ATTACK);
            if (self->next_seq != 1) anim_start_blended_pal(self, 1, 0, 3);
            if (vars->path != -1) {
                moby_set_state(self, TURRET_FLIES_IN, TURRET_BEHAVIOR_FLY_IN);
                if (self->next_seq != 26) anim_start_blended_pal(self, 26, 0, 3);
            }
        } else if (vars->alerted) {
            moby_set_state(self, TURRET_RESTS, TURRET_BEHAVIOR_REST);
            vars->alerted = 0;
            if (vars->timer < 250) vars->timer = PAL_FRAMES(math_random_int_range(480, 600));
        }
        break;
    case TURRET_BEHAVIOR_HOVER:
        if (moby_enters_behavior(self))
            moby_set_controller_speed_limits(self, 0.0032000002f, PAL_SPEED(PER_SEC(4)), 0.0016755164f, 0.12566373f);
        if (vars->mode == 2 && vars->active) {
            moby_set_state(self, TURRET_DROPS, TURRET_BEHAVIOR_ATTACK);
            if (self->next_seq != 25) anim_start_blended_pal(self, 25, 0, 3);
        } else if (vars->alerted && vars->active) {
            vars->alerted = 0;
            moby_set_state(self, TURRET_DROPS, TURRET_BEHAVIOR_ATTACK);
            if (self->next_seq != 25) anim_start_blended_pal(self, 25, 0, 3);
        }
        break;
    case TURRET_BEHAVIOR_REST:
        if (moby_enters_behavior(self))
            moby_set_controller_speed_limits(self, 0.0032000002f, PAL_SPEED(PER_SEC(4)), 0.0016755164f, 0.12566373f);
        if (vars->mode == 2 && vars->active) {
            moby_set_state(self, TURRET_WAKES, TURRET_BEHAVIOR_ATTACK);
            if (self->next_seq != 1) anim_start_blended_pal(self, 1, 0, 3);
        } else if (vars->timer == 0) {
            moby_set_state(self, TURRET_IDLES, TURRET_BEHAVIOR_WAIT);
            if (self->next_seq != 4) anim_start_blended_pal(self, 4, 0, 8);
        }
        break;
    case TURRET_BEHAVIOR_ATTACK:
        if (moby_enters_behavior(self))
            moby_set_controller_speed_limits(self, 0.0064000003f, 0.16000001f, 0.0016755164f, 0.12566373f);
        if (vars->mode != 1 && vars->mode != HERO_NEAR) {
            if (self->state != TURRET_DROPS) {
                if (self->state != TURRET_FALLS) {
                    moby_set_state(self, TURRET_RESTS, TURRET_BEHAVIOR_REST);
                    if (self->next_seq != 7) anim_start_blended_pal(self, 7, 0, 8);
                    vars->timer = PAL_FRAMES(math_random_int_range(580, 600));
                }
            }
        }
        break;
    case TURRET_BEHAVIOR_HURT:
        result = moby_dispatch_action_by_kind_pal(self, vars->dispatch);
        if (result & 1) {
            DeleteMoby(vars->parts[0]);
            DeleteMoby(vars->parts[1]);
            DeleteMoby(vars->parts[2]);
            DeleteMoby(self);
            return;
        }
        if (result & 2) {
            if (vars->mode == 1 || vars->mode == HERO_NEAR) {
                moby_set_state(self, TURRET_WALKS, TURRET_BEHAVIOR_ATTACK);
                if (self->next_seq != 11) anim_start_blended_pal(self, 11, 0, 8);
            } else {
                moby_set_state(self, TURRET_RESTS, TURRET_BEHAVIOR_REST);
                if (self->next_seq != 7) anim_start_blended_pal(self, 7, 0, 8);
                vars->timer = PAL_FRAMES(math_random_int_range(580, 600));
            }
            if (vars->active != 1) vars->active = 1;
        }
        break;
    }

    switch (self->state) {
    case TURRET_IDLES:
        break;
    case TURRET_HOVERS:
        moby_wobble(self, vars->sway, vars->tilt, DEG(4), PAL_SPEED(PER_SEC(DEG(180))), PAL_SPEED(PER_SEC(DEG(45))));
        break;
    case TURRET_DROPS:
        vars->ticks++;
        moby_turn_toward_position(self, g_hero.moby, vars->turn, 0.001f, 0.01f, 0.1f);
        math_spring_float_to_goal(&self->rot[1], 0.0f, vars->pitch, PAL_SPEED(PER_SEC(1)), 0.0f, PAL_SPEED(PER_SEC(4)));
        math_spring_float_to_goal(&self->rot[0], 0.0f, vars->pitch, PAL_SPEED(PER_SEC(1)), 0.0f, PAL_SPEED(PER_SEC(4)));
        {
        float level = coll_probe_ground_height_below(self->position, 0, 0.5f);
        if (self->position[2] - level > 0.05f) {
            self->position[2] = self->position[2] - level * 0.00025f;
        } else {
            moby_set_state(self, 8, -1);
            if (self->next_seq != 15) anim_start_blended_pal(self, 15, 0, 2);
        }
        }
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(self, 4, -1);
            if (self->next_seq != 26) anim_start_blended_pal(self, 26, 0, 12);
        }
        break;
    case TURRET_FALLS:
        vars->ticks++;
        moby_turn_toward_position(self, g_hero.moby, vars->turn, 0.001f, 0.01f, 0.1f);
        math_spring_float_to_goal(&self->rot[1], 0.0f, vars->pitch, PAL_SPEED(PER_SEC(1)), 0.0f, PAL_SPEED(PER_SEC(4)));
        math_spring_float_to_goal(&self->rot[0], 0.0f, vars->pitch, PAL_SPEED(PER_SEC(1)), 0.0f, PAL_SPEED(PER_SEC(4)));
        ground = coll_probe_ground_height_below(self->position, 0, 0.5f);
        goal = ground - 3.0f;
        if (self->position[2] - ground > 0.05f) {
            math_step_value_toward_target(&self->position[2], vars->height, goal, PAL_SPEED(PER_SEC(1)), PAL_SPEED(PER_SEC(9.8f)), PAL_SPEED(PER_SEC(10)));
        } else {
            STUB_printf(g_str_turret_ticks_debug, vars->ticks);
            moby_set_state(self, 8, -1);
            if (self->next_seq != 15) anim_start_blended_pal(self, 15, 0, 2);
        }
        break;
    case TURRET_STATE_6:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(self, 7, -1);
            if (self->next_seq != 14) anim_start_blended_pal(self, 14, 0, 12);
        }
        break;
    case TURRET_COMES_DOWN:
        math_spring_float_to_goal(&self->rot[1], 0.0f, vars->pitch, PAL_SPEED(PER_SEC(1)), 0.0f, PAL_SPEED(PER_SEC(4)));
        euler_rotation_basis(((unsigned char *)self->rot_rows[0]), ((float *)self->rot));
        moby_turn_toward_position(self, g_hero.moby, vars->turn, 0.001f, 0.01f, 0.1f);
        ground = coll_probe_ground_height_below(self->position, 0, 0.5f);
        goal = ground - 3.0f;
        if (self->position[2] - ground > 0.05f) {
            math_step_value_toward_target(&self->position[2], vars->height, goal, 0.030000001f, PAL_SPEED(PER_SEC(9.8f)), 0.3f);
        } else {
            moby_set_state(self, 8, -1);
            if (self->next_seq != 15) anim_start_blended_pal(self, 15, 0, 2);
        }
        break;
    case TURRET_LANDS:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(self, TURRET_WALKS, TURRET_BEHAVIOR_ATTACK);
            if (self->next_seq != 8) anim_start_blended_pal(self, 8, 0, 12);
            self->position[2] = coll_probe_ground_height_below(self->position, 0, 0.5f);
        }
        break;
    case TURRET_FLIES_IN:
        target.q = vars->home.q;
        target.f[2] -= 3.0f;
        FastVecSub(&delta, &target, self->position);
        self->rot[2] = fast_arc_tan(delta.f[0], delta.f[1]);
        self->rot[1] = fast_arc_tan(vec_length_xy(&delta), delta.f[2]);
        euler_rotation_basis(((unsigned char *)self->rot_rows[0]), ((float *)self->rot));
        vec_spring_to_target(self->position, &target, vars->height, PAL_SPEED(PER_SEC(1)), 0.0f, PAL_SPEED(PER_SEC(20)));
        if (fast_vec_dist(self->position, &target) < 0.4f) {
            if (self->next_seq != 14) anim_start_blended_pal(self, 14, 0, 8);
            moby_set_state(self, 7, -1);
        }
        break;
    case TURRET_WAKES:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(self, 0.0064000003f, 0.16000001f, 0.0016755164f, 0.12566373f);
            moby_set_state(self, 12, -1);
            if (self->next_seq != 11) anim_start_blended_pal(self, 11, 0, 12);
        }
        break;
    case TURRET_WALKS:
        if (vec_distance_xy(self->position, g_hero.motion.pos) < 2.8f
            && FastDiffRots(self->rot[2], fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1])) < DEG(22)) {
            moby_set_state(self, 13, -1);
            if (self->next_seq != 16) anim_start_blended_pal(self, 16, 4, 2);
            vars->hold = 0;
        } else if (vec_distance_xy(self->position, g_hero.motion.pos) > 2.8f) {
            moby_turn_toward_target_and_step_pal(self, g_hero.motion.pos, vars->range);
        } else {
            moby_step_controller_pal(self, self->position, fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]));
        }
        if (vec_distance_xy(self->position, g_hero.motion.pos) > 5.0f && self->seq == 8) {
            if (self->next_seq != 11) anim_start_blended_pal(self, 11, 0, 3);
            moby_set_controller_speed_limits(self, 0.0064000003f, 0.16000001f, 0.0016755164f, 0.12566373f);
        }
        break;
    case TURRET_STRIKES:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            if (g_hero.damage_source_moby == self) {
                moby_set_state(self, 14, -1);
                if (self->next_seq != 17) anim_start_blended_pal(self, 17, 0, 6);
            } else if (vec_distance_xy(self->position, g_hero.motion.pos) > 4.0f) {
                moby_set_controller_speed_limits(self, 0.0064000003f, 0.16000001f, 0.0016755164f, 0.12566373f);
                moby_set_state(self, 12, -1);
                if (self->next_seq != 11) anim_start_blended_pal(self, 11, 0, 8);
            } else {
                moby_set_controller_speed_limits(self, 0.0032000002f, PAL_SPEED(PER_SEC(4)), 0.0016755164f, 0.12566373f);
                moby_set_state(self, 12, -1);
                if (self->next_seq != 8) anim_start_blended_pal(self, 8, 0, 8);
            }
        }
        frame = moby_get_anim_value(self);
        if (self->seq == 16) {
            if (frame >= 19.0f && frame <= 25.0f) {
                coll_test_hit_at_bone(self, 0, 0.35f, vars->fade, 1, 1.0f, 0, 1, 0);
                coll_test_hit_at_bone(self, 1, 0.15f, vars->fade, 1, 1.0f, 0, 1, 0);
                coll_test_hit_at_bone(self, 2, 0.15f, vars->fade, 1, 1.0f, 0, 1, 0);
            }
            if (self->seq == 16 && frame >= 17.0f && frame <= 25.0f) {
                gfx_register_world_draw_callback(gfx_draw_trail_ribbon, self);
                gfx_record_trail_point(self);
            }
        }
        moby_step_controller_pal(self, self->position, fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]));
        break;
    case TURRET_AFTER_HIT:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(self->position, g_hero.motion.pos) > 4.0f) {
                moby_set_controller_speed_limits(self, 0.0064000003f, 0.16000001f, 0.0016755164f, 0.12566373f);
                moby_set_state(self, 12, -1);
                if (self->next_seq != 11) anim_start_blended_pal(self, 11, 0, 8);
            } else {
                moby_set_controller_speed_limits(self, 0.0032000002f, PAL_SPEED(PER_SEC(4)), 0.0016755164f, 0.12566373f);
                moby_set_state(self, 12, -1);
                if (self->next_seq != 8) anim_start_blended_pal(self, 8, 0, 8);
            }
        }
        {
            float at = moby_get_anim_value(self);
            if (self->seq == 17 && (at <= 5.0f || (at >= 12.0f && at <= 15.0f)))
                vars->open = 1;
            else
                vars->open = 0;
        }
        break;
    }
    three_part_turret_update_parts_pal(self);
    gfx_register_overlay_draw_callback(three_part_turret_draw_effects, self);
}
