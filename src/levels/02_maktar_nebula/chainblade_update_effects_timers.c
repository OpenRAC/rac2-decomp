#include "common.h"
#include "moby_classes.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/sliding_platform.h"
#include "pvars/brawler_legs.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/chainblade.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/particles.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/render.h"


extern void chainblade_free_chain_links(Moby *);

extern void chainblade_free_effect_trail(char *);

extern void SpawnJointParticleBursts(char *, int, int);

extern void chainblade_draw_glows(char *);

extern void chainblade_draw_arm_glows(char *);

extern void chainblade_draw_blade_flares(char *);

extern void chainblade_draw_joint_flares(char *, int, int);

extern void chainblade_draw_joint_flare(char *, int);

extern void boss_draw_joint_glow_facing_cam(char *, int);

extern void boss_draw_joint_four_glow(char *);

extern void boss_draw_joint_four_glow_facing_cam(char *);

extern void boss_draw_joint_glow(char *, int);


extern void heavy_lancer_update(char *);

extern CameraSystem g_camera_l02;

extern int g_moby_pool_start_l02 __attribute__((sda));

/* Per-frame upkeep for the Chainblade: jet puffs while flying, glow drawing, timers, and a timer reset when it is the target. */
void chainblade_update_effects_timers(Moby *self) {
    ChainbladeVars *state = self->pvars;

    if (self->behavior == CHAINBLADE_IN_AIR ||
        self->state == CHAINBLADE_IS_HIT_IN_AIR) {
        SpawnJointParticleBursts(self, 2, 0);
        SpawnJointParticleBursts(self, 3, 1);
    }
    gfx_add_draw_callback_third(chainblade_draw_glows, self);
    if (self->state_time < 0xFFFF) {
        self->state_time++;
    }
    if (g_hero.damage_source_moby != 0 &&
        (g_hero.damage_source_moby == self || g_hero.damage_source_moby->oclass == MOBY_CLASS_CHAINBLADE)) {
        state->throw_frames = -1;
    }
    state->throw_frames = (unsigned short)state->throw_frames + 1;
    state->timer = state->timer + 1;
    joint_turn_set_cheat_scale(self, &state->joint6_turn, 6, 1, 2.5f);
}

/* Puts the Chainblade back to its idle pose: frees its chain links, plays the idle animation and clears the hit flags. */
void chainblade_reset_to_idle(Moby *self) {
    ChainbladeVars *state = self->pvars;

    if (state->links != 0) {
        chainblade_free_chain_links(self);
    }
    anim_start_blended(self, 0, 0, 3);
    MobyAnimAdvance(self);
    moby_set_state(self, CHAINBLADE_WAITS, 0);
    self->flags =
        (self->flags & 0xEFFF) | 3;
    self->collision = 0;
    self->in_view = 0;
}

/* Remembers which helper unit the Chainblade is working with. */
void chainblade_set_helper(Moby *self, int helper) {
    *(int *)(self->pvars + 0x310) = helper;
}

/* Advances the actor's step counter until the float at +0x20 no longer lies below the share
   (3 - step) / 3 of the count at +0x24, then latches the done flag; once only. */
/* Moves the boss to its next health phase once its health has dropped far enough, and flags the change. */
void chainblade_advance_health_phase(Moby *self) {
    ChainbladeVars *state = self->pvars;

    if (state->was_hit != 0)
        return;
    state->phase++;
    while (state->info.health <
           (float)state->info.max_health * (3.0f - (float)state->phase) * PER_SEC(20))
        state->phase++;
    state->was_hit = 1;
}

/* Clears the flag that says a health phase change just happened. */
void chainblade_clear_phase_flag(Moby *self) {
    ChainbladeVars *state = self->pvars;

    if (state->was_hit != 0) {
        state->was_hit = 0;
    }
}

/* Tells if the helper unit is active and the boss health has dropped below the current phase limit. */
int chainblade_is_helper_ready(Moby *self) {
    ChainbladeVars *state = self->pvars;
    Moby *helper = state->boss;
    unsigned char helperState;
    int hit = 0;

    if (helper != 0) {
        helperState = helper->state;
        if (helperState != MOBY_FREE) {
            if (helperState != MOBY_DELETED) {
                if (helperState >= 3) {
                    if (state->info.health <
                        (float)state->info.max_health *
                            (3.0f - (float)state->phase) * PER_SEC(20)) {
                        hit = 1;
                    }
                }
            }
        }
    }
    return hit;
}

/* Decides if the boss should take off: after a wait, with rising odds the longer it waits. */
int chainblade_should_take_off(Moby *self) {
    ChainbladeVars *state = self->pvars;
    short timer = state->timer;
    int delta;

    if (timer < 0x12C) {
        return 0;
    }
    if (timer < 0x1F5) {
        delta = 0x1F4 - state->throw_frames;
        if (delta > 0) {
            if (math_random_int_below(delta) != 0) {
                return 0;
            }
        }
    }
    state->throw_frames = 0;
    state->timer = 0;
    return 1;
}


extern float math_approach_target_with_direction_mode(char *, float, char *, float, float, float, int);


/* Steers the Chainblade smoothly towards a goal position, a heading and a tilt. */
void chainblade_steer_toward(Moby *self, VecQuad *goal, float heading, float tilt) {
    ChainbladeVars *state = self->pvars;
    VecQuad vec = *goal;
    float *v = (float *)&vec;

    math_step_value_toward_target(self->position, state->move.velocity, v[0], 0.025f, 0.025f, PER_SEC(90));
    math_step_value_toward_target(&self->position[1], &state->move.velocity[1], v[1], 0.025f, 0.025f, PER_SEC(90));
    math_step_value_toward_target(&self->position[2], &state->move.velocity[2], v[2], 0.025f, 0.025f, PER_SEC(90));
    math_approach_target_with_direction_mode(&self->rot[2], heading, &state->move.turn_velocity, DEG(0.2f), DEG(0.2f), DEG_PER_SEC(760), 0);
    math_approach_target_with_direction_mode(&self->rot[1], tilt, &state->pitch_velocity, state->move.turn_accel, state->move.turn_braking, state->move.max_turn_speed, 0);
    moby_bob(self, &state->random_angle, &state->orbit_speed, 0.5f, DEG(5), -1.0f);
}

/* Creates the five chain link objects and prepares the two joint blocks they hang from. */
void chainblade_spawn_chain_links(Moby *self) {
    ChainbladeVars *state = self->pvars;
    char **slots = (char **)(&state->links);
    int i;

    FastMemSet(&state->right_block, 0, 0x40);
    AttachManipulator(self, 1, &state->right_block);
    FastMemSet(&state->left_block, 0, 0x40);
    AttachManipulator(self, 0, &state->left_block);
    for (i = 0; i < 5; i++) {
        Moby *link = CreateMoby(i + 0xA19 /* moby class 2585 + i */);

        *slots = (char *)link;
        if (link != 0) {
            *(unsigned char *)(*slots + 0x30) = 0;
            *(unsigned short *)(*slots + 0x32) = (u16)self->draw_dist;
            *(unsigned long long *)(*slots + 0x38) =
                self->light;
            *(unsigned short *)(*slots + 0x34) |= 1;
            *(unsigned char *)(*slots + 0x31) = 0;
        }
        slots++;
    }
}

/* Starts a chain throw on one side: shows the five chain links and resets the throw counters. */
void chainblade_start_chain_throw(Moby *self, int side) {
    ChainbladeVars *state = self->pvars;
    char **slots;
    int i;

    if (side == 1) {
        state->right_block.scale_on = side;
        state->right_block.scale.f[2] = 0.0001f;
        state->right_block.scale.f[1] = 0.0001f;
        state->right_block.scale.f[0] = 0.0001f;
    } else {
        state->left_block.scale_on = 1;
        state->left_block.scale.f[2] = 0.0001f;
        state->left_block.scale.f[1] = 0.0001f;
        state->left_block.scale.f[0] = 0.0001f;
    }
    state->has_hit = 0;
    {
        unsigned char one = 1;

        slots = (char **)&state->links;
        for (i = 4; i >= 0; i--) {
            if (slots[0] != 0) {
                *(unsigned short *)(slots[0] + 0x34) =
                    *(unsigned short *)(slots[0] + 0x34) & 0xFFFE;
                *(unsigned char *)(slots[0] + 0x31) = one;
                moby_copy_joint_transform_to_object(self, slots[0], side, 0);
            }
            slots++;
        }
    }
    state->elapsed = 0;
}

/* Ends the chain throw: frees the effect trail, hides the chain links and restores the joint settings. */
void chainblade_end_chain_throw(Moby *self) {
    ChainbladeVars *state = self->pvars;
    Moby *trail = state->child;
    char **slots;
    char *node;
    int i;

    if (trail != 0) {
        chainblade_free_effect_trail(trail);
        state->child = 0;
    }
    state->left_block.scale_on = 0;
    state->left_block.scale.f[2] = 1.0f;
    state->left_block.scale.f[1] = 1.0f;
    state->left_block.scale.f[0] = 1.0f;
    state->right_block.scale.f[2] = 1.0f;
    state->right_block.scale.f[1] = 1.0f;
    state->right_block.scale.f[0] = 1.0f;
    state->right_block.scale_on = 0;
    slots = (char **)&state->links;
    for (i = 4; i >= 0; i--) {
        node = slots[0];
        if (node != 0) {
            *(unsigned short *)(node + 0x34) = *(unsigned short *)(node + 0x34) | 1;
            *(unsigned char *)(slots[0] + 0x31) = 0;
        }
        slots++;
    }
}

/* Frees the chain links and the effect trail and releases the joint blocks they used. */
void chainblade_free_chain_links(Moby *self) {
    ChainbladeVars *state = self->pvars;
    Moby *trail = state->child;
    char **slots;
    Manipulator *leftBlock;
    int i;

    if (trail != 0) {
        chainblade_free_effect_trail(trail);
        state->child = 0;
    }
    leftBlock = &state->left_block;
    slots = (char **)&state->links;
    for (i = 4; i >= 0; i--) {
        if (slots[0] != 0) {
            DeleteMoby(slots[0]);
            slots[0] = 0;
        }
        slots++;
    }
    if (state->right_block.attached != 0) {
        moby_detach_manipulator(self, &state->right_block);
    }
    if (state->left_block.attached != 0) {
        moby_detach_manipulator(self, leftBlock);
    }
    FastMemSet(leftBlock, 0, 0x40);
    FastMemSet(leftBlock, 0, 0x40);
}


/* Frees every node of a linked effect trail, one after another. */
void chainblade_free_effect_trail(char *node) {
    char *current;

    while (node != 0) {
        current = node;
        node = *(char **)(node + 0x34);
        part_kill(current);
    }
}

/* Draws all the glow effects of the Chainblade for the current phase and animation. */
void chainblade_draw_glows(char *self) {
    Moby *state = self;
    unsigned char mode;

    chainblade_draw_blade_flares(state);
    mode = state->behavior;
    if (mode == 2) {
        chainblade_draw_arm_glows(state);
    }
    mode = state->seq;
    if (mode == 2) {
        gfx_draw_curved_path_segments(state);
    }
}

/* Draws the glows at the two arm joints, the second one mirrored. */
void chainblade_draw_arm_glows(char *self) {
    chainblade_draw_joint_flares(self, 2, 0);
    chainblade_draw_joint_flares(self, 3, 1);
}

/* Draws the glow flares at both blade joints. */
void chainblade_draw_blade_flares(char *self) {
    chainblade_draw_joint_flare(self, 4);
    chainblade_draw_joint_flare(self, 5);
}

/* Whether the object's variant byte is one of the later ones. */
/* Tells if the Chainblade's state number is 3 or higher. */
int chainblade_is_state_active(Moby *self) {
    return self->state >= CHAINBLADE_FLIES_TO_REST;
}


extern void armed_enemy_setup(char *, int);

extern void actor_revive(char *, int);

extern void flamethrower_robot_wake(char *, int);

extern void blade_ball_wake(char *, int);

/* Builds a four-float vector and hands it to the two vector helpers, tints the three colour
   records of the actor's state from it, then walks the three actors the state points at:
   each gets the angle to the hero written at 0xF8 and the behaviour its type selects. */
/* Places the three actors the Chainblade was holding around its body, turns each towards the hero, resets each by its type, then lets go of them. */
void chainblade_release_held_actors(Moby *self) {
    float anchor[4];
    SlidingPlatformVars *state = self->pvars;
    char *actor;
    int i;
    int count;

    anchor[0] = 0.0f;
    anchor[1] = -9.0f;
    anchor[2] = -3.3f;
    anchor[3] = 0.0f;
    matrix_mul_vec3(anchor, anchor, self->rot_rows);
    FastVecAdd(anchor, anchor, self->position);
    if (state->actor_10 != 0) {
        *(float *)((state->actor_10) + 0x10) = anchor[0] - 2.0f;
        *(float *)((state->actor_10) + 0x14) = anchor[1];
        *(float *)((state->actor_10) + 0x18) = anchor[2];
        *(float *)((state->actor_10) + 0x1C) = anchor[3];
    }
    if (state->actor_14 != 0) {
        *(float *)((state->actor_14) + 0x10) = anchor[0];
        *(float *)((state->actor_14) + 0x14) = anchor[1] + 1.0f;
        *(float *)((state->actor_14) + 0x18) = anchor[2];
        *(float *)((state->actor_14) + 0x1C) = anchor[3];
    }
    if (state->actor_18 != 0) {
        *(float *)((state->actor_18) + 0x10) = anchor[0];
        *(float *)((state->actor_18) + 0x14) = anchor[1] - 1.0f;
        *(float *)((state->actor_18) + 0x18) = anchor[2];
        *(float *)((state->actor_18) + 0x1C) = anchor[3];
    }
    actor = state->actor_10;
    for (count = 0, i = 0; i < 3; i++) {

        if (i == 1) {
            actor = state->actor_14;
        }
        if (i == 2) {
            actor = state->actor_18;
        }
        if (actor == 0) {
            continue;
        }
        *(int *)(actor + 0xF0) = 0;
        *(int *)(actor + 0xF4) = 0;
        ((Moby *)actor)->rot[2] =
            fast_arc_tan(g_hero.motion.pos[0] - ((Moby *)actor)->position[0],
                          g_hero.motion.pos[1] - ((Moby *)actor)->position[1]);
        *(int *)(actor + 0xFC) = 0;
        switch (((Moby *)actor)->oclass) {
        case MOBY_CLASS_MEGACORP_GLADIATOR: /* moby class 2506 */
            armed_enemy_setup(actor, 0);
            break;
        case MOBY_CLASS_MSR_CHAINSAW_MODEL: /* moby class 2850 */
            actor_revive(actor, 0);
            break;
        case MOBY_CLASS_MEGACORP_SECURITY_ROBOT_FLAMETHROWER: /* Megacorp Security Robot - Flamethrower */
            flamethrower_robot_wake(actor, 0);
            break;
        case MOBY_CLASS_PX6_BLADEBALL: /* PX6 BladeBall */
            ((Moby *)actor)->position[2] = ((Moby *)actor)->position[2] + 0.5f;
            blade_ball_wake(actor, FloatToInt((float)count * PER_SEC(10)));
            break;
        }
    }
    state->actor_10 = 0;
    state->actor_14 = 0;
    state->actor_18 = 0;
}

/* Updates the turret's linked object each frame: animates it, copies its tint, draws effects and hides it when the camera is very close. */
void turret_update_linked_object(Moby *self) {
    BrawlerLegsVars *state = self->pvars;
    int red, green, blue;

    gfx_update_color_fade(self, &state->flash);
    if (state->flash == 0) {
        if (state->is_started == 0) {
            set_moby_color(self, state->color,
                          state->color_2, state->color_3);
            state->is_started = 1;
        }
    } else {
        state->is_started = 0;
    }
    get_moby_color(self, &red, &green, &blue);
    set_moby_color(
        (char *)(g_moby_pool_start_l02 +
                 (((BrawlerLegsVars *)self->pvars)->body << 8)),
        red, green, blue);
    gfx_add_draw_callback_third(heavy_lancer_update, self);
    if (self->in_view != 0) {
        if (fast_vec_dist(self->position, g_camera_l02.pos) < 64.0f) {
            moby_update_ground_check(self);
            self->shadow_range = 0x3C;
        }
    }
    self->height_max = 1.0f;
    if (self->state_time <= 0xFFFE) {
        self->state_time += 1;
    }
}


extern int coll_process_hit(void *, float, int, char *, void *);

typedef struct {
    char pad0[0x18];
    unsigned char b18;
    unsigned char b19;
    unsigned short h1a;
    char pad1c[0x14];
} TurretBeamHitsRecord;

/* Runs only while the state's target pointer (+0x240) is set.  The word at +0x98 of the object
   table entry the state selects (+0x244) is zeroed for the duration and put back at the end.
   Four rounds, for the joint pairs (1, 2), (3, 4), (5, 6) and (7, 8): the two joint positions
   (moby_transform_joint_to_world), coll_project_point_on_segment on them and the target's position, the offset from the
   actor's position to its result, a vector made of the offset's first two floats turned a
   quarter turn, scaled by FastVecScale (2.0) and completed with 1.0 and HIT_PUSH_MARK, an effect
   record started from it (make_hit_descriptor), and two coll_process_hit calls on that record (0.65 and
   0.95). */
/* Fires four beam hits from pairs of joints at the target, each leaving a hit effect. */
void turret_spawn_beam_hits(Moby *self) {
    BrawlerLegsVars *state = self->pvars;
    float jointStart[4];
    float jointEnd[4];
    float hit[4];
    float diff[4];
    float perp[4];
    TurretBeamHitsRecord rec;
    Moby *obj;
    int saved;
    char *selfPos;
    float *offset;
    int i;
    int startJoint;
    int endJoint;
    float one;

    if (state->body_part != 0) {
        obj = (char *)((state->body << 8) + g_moby_pool_start_l02);
        one = 1.0f;
        saved = obj->collision;
        obj->collision = 0;
        offset = diff;
        selfPos = self->position;
        for (i = 0; i < 4; i++) {
            startJoint = i * 2 + 1;
            endJoint = i * 2 + 2;
            moby_transform_joint_to_world(self, startJoint, jointStart);
            moby_transform_joint_to_world(self, endJoint, jointEnd);
            coll_project_point_on_segment(hit, jointStart, jointEnd, (char *)state->body_part + 0x10);
            FastVecSub(offset, hit, selfPos);
            perp[0] = -diff[1];
            perp[1] = diff[0];
            perp[2] = 0.0f;
            FastVecScale(perp, perp, 2.0f);
            perp[2] = one;
            perp[3] = HIT_PUSH_MARK;
            make_hit_descriptor(&rec, self, 0x10001, perp, (float)state->info.attack_damage[0]);
            rec.b18 = 0;
            rec.b19 = 1;
            rec.h1a = (u16)self->oclass;
            coll_process_hit(hit, 0.65f, 0, self, &rec);
            coll_process_hit(jointEnd, 0.95f, 0, self, &rec);
        }
        *(int *)((((BrawlerLegsVars *)self->pvars)->body << 8) + g_moby_pool_start_l02 + 0x98) = saved;
    }
}

/* Updates the joints and effects of the linked object one by one. */
void turret_update_linked_joints(Moby *self) {
    boss_draw_joint_glow_facing_cam(
        (char *)(g_moby_pool_start_l02 +
                 (*(int *)(self->pvars + 0x244) << 8)), 0);
    boss_draw_joint_glow_facing_cam(
        (char *)(g_moby_pool_start_l02 +
                 (*(int *)(self->pvars + 0x244) << 8)), 1);
    boss_draw_joint_glow(
        (char *)(g_moby_pool_start_l02 +
                 (*(int *)(self->pvars + 0x244) << 8)), 5);
    boss_draw_joint_glow(
        (char *)(g_moby_pool_start_l02 +
                 (*(int *)(self->pvars + 0x244) << 8)), 6);
    boss_draw_joint_four_glow(
        (char *)(g_moby_pool_start_l02 +
                 (*(int *)(self->pvars + 0x244) << 8)));
    boss_draw_joint_four_glow_facing_cam(
        (char *)(g_moby_pool_start_l02 +
                 (*(int *)(self->pvars + 0x244) << 8)));
}

/* boss_draw_joint_four_glow uses its dedicated G16 vector unit. */

/* Switches the object to state 7. */
void moby_switch_to_state_seven(char *self) {
    moby_set_state(self, 7, -1);
}
