#include "common.h"
#include "moby_classes.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "structs/level_chunks.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/animation.h"
#include "game/particles.h"
/* tribesman_update_l11_pal, the PAL copy of tribesman_update_l11: the same C, where the
 * per-frame float rates, the blend lengths (10 -> 8, 5 -> 4, 20 -> 17, 40 -> 33) and
 * one moby_set_state argument (0x10 -> 0x13) change, and each math_random_int_range random length is scaled
 * to 50 Hz. The Joba NPC state machine (two switches over the object's
 * mode bytes 0x95 and 0x20). Its own unit for the -frac2-qcopy profile
 * (config/cflags.txt). Control-flow notes: each arm that ends in a
 * moby_set_state call has its own call and break, so jump2 cross-jumps only the
 * shared call; float compares are strict (x < c); case-local pointers keep
 * object, state and path in $s2, $s3 and $s1. moby_set_controller_speed_limits returns nothing
 * (src/game/moby/moby_set_controller_speed_limits.c; no retail call reads $v0), so the index load after it
 * may take $v0 (cases 14, 15 and 22).
 */
#include "structs/moby.h"
#include "pvars/joba_tribesman.h"
#include "structs/hero.h"
#include "pvars/barlow_tribesman.h"

typedef union { VecQuad word; float v[4]; } Vector;

extern int g_active_rider_count;
extern Moby *g_moby_pool_start_l11;
extern int g_moby_group_count_l11;
extern unsigned short *g_moby_group_lists_l11[];
extern char g_str_rider_debug_index[], g_str_debug_rider[];
extern void STUB_printf(const char *, ...);
extern void anim_start_blended_pal(void *, int, int, int);
extern void part_spawn_explosion_with_sparks_pal(void *, void *, int, float, float);
extern void SetDeathBits_pal(void *, int, int);

struct family_27f9_object;
extern LevelChunks g_level_chunks_l11 __attribute__((nosda));
extern LevelPath *g_paths_l11[];
extern char g_str_tribesman_debug[];
extern int joba_rider_update_pal(unsigned char *);
extern int moby_step_controller_pal(void *, void *, float);
extern int joba_enemy_apply_source_damage(unsigned char *);
extern int moby_turn_toward_target_l01_pal(char *, char *);
extern float MobySpringTurn(struct family_27f9_object *, float *, float, float, float, float);
extern int moby_turn_toward_target_and_step_pal(char *, float *, float);
extern int tribesman_turn_toward_point_pal(char *, char *, float, float, float, float);
extern int moby_anim_passes_pal(char *, float);
extern char *robot_spawn_debris_pal(void *, void *, void *, int, float);
extern int coll_sweep_from_object(void *, void *, int, float, float, float, int, int, int);
extern void tribesman_rearm_guard_nodes_pal(char *);

/* A group's ID list entry names an object; bit 15 only marks the list's last entry. */
static inline int group_entry_id(unsigned short *entry)
{
    return *entry & 0x7fff;
}

static inline char *moby_at(int id)
{
    return &g_moby_pool_start_l11[id];
}

static inline signed char moby_state(Moby *moby)
{
    return ((signed char)moby->state);
}

static inline short moby_class(Moby *moby)
{
    return moby->oclass;
}

static inline char *moby_vars(Moby *moby)
{
    return moby->pvars;
}

static inline int rider_kind(char *moby)
{
    return (*(int *)((char *)(moby_vars(moby)) + 0x540));
}

/* The guarded animation transition is repeated throughout both state machines. */

/* Updates a Joba Tribesman. It follows its paths, turns to face the hero, picks fight or idle
   animations, reacts to its linked mount and group, and removes itself when its health object
   says it is done (PAL: 50 Hz timings). */
void tribesman_update_l11_pal(Moby *object)
{
    Vector offset, side, point;
    JobaTribesmanVars *state;
    LevelPath *path;
    int start_frame, kind;
    float previous_z, distance, angle, other_distance, pitch, limit;
    int action_flags;

    if (g_level_chunks_l11.current != 0) return;
    if (g_hero.state.current == HERO_STATE_STAND_STILL && object->behavior != JOBA_TRIBESMAN_WAS_HIT) return;
    previous_z = object->position[2];
    state = object->pvars;
    if (joba_rider_update_pal(object) != 0) {
        DeleteMoby(object);
        return;
    }
    switch (object->behavior) {
    case 10:
        if (vec_distance_xy((((char *)object->position)), g_hero.motion.pos) < 6.0f) {
            limit = DEG(90);
            angle = fast_arc_tan(g_hero.moby->position[0] - object->position[0], g_hero.moby->position[1] - object->position[1]);
            angle = fast_subtract_rotations(angle, object->rot[2]);
            if (moby_is_switched_on(object) != 0) angle = -angle;
            if (angle > limit) angle = limit;
            else if (angle < -limit) angle = -limit;
            state->joint4_turn.goal[2] = angle;
        }
        if (g_hero.items[0].item_id != 0x41) object->behavior = JOBA_TRIBESMAN_IS_CALM;
        break;
    case JOBA_TRIBESMAN_IS_CALM: {
        Moby *linked;

        if (moby_enters_behavior(object) != 0)
            moby_set_controller_speed_limits(object, 0.0022f, PAL_SPEED(PER_SEC(2.75f)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        if ((*(short *)&state->zone) == 2) {
            if (state->escape_path != -1) {
                if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
                moby_set_state(object, JOBA_TRIBESMAN_FOLLOWS_ESCAPE_PATH, JOBA_TRIBESMAN_FIGHTS);
            }
            if (state->linked_moby_3 != -1) {
                linked = &g_moby_pool_start_l11[state->linked_moby_3];
                if ((unsigned int)((linked->state) - 5) > 1) {
                    if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
                    moby_set_state(object, JOBA_TRIBESMAN_RUNS_TO_FLYER, JOBA_TRIBESMAN_FIGHTS);
                    (linked->state) = 6;
                    object->command = 1;
                    break;
                }
                if (state->mood == 1) {
                    if (object->next_seq != 0x22)
                        anim_start_blended_pal(object, 0x22, 0, PAL_FRAMES(math_random_int_range(7, 20)));
                    moby_set_state(object, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_FIGHTS);
                } else {
                    if (state->is_walking_route != 0) {
                        if (object->next_seq != 0x21) anim_start_blended_pal(object, 0x21, 0, 8);
                        moby_set_state(object, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
                    } else {
                        state->damage_taken = 1;
                        if (object->next_seq != 14) anim_start_blended_pal(object, 14, 0, 4);
                        moby_set_state(object, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
                    }
                }
            } else {
                if (state->mount_index != -1) {
                    if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
                    moby_set_state(object, JOBA_TRIBESMAN_RUNS_TO_POST, JOBA_TRIBESMAN_FIGHTS);
                } else {
                    if (state->mood == 1) {
                        if (object->next_seq != 0x22)
                            anim_start_blended_pal(object, 0x22, 0, PAL_FRAMES(math_random_int_range(7, 20)));
                        moby_set_state(object, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_FIGHTS);
                    } else {
                        if (state->is_walking_route != 0) {
                            if (object->next_seq != 0x21) anim_start_blended_pal(object, 0x21, 0, 8);
                            moby_set_state(object, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
                        } else {
                            state->damage_taken = 1;
                            if (object->next_seq != 14) anim_start_blended_pal(object, 14, 0, 4);
                            moby_set_state(object, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
                        }
                    }
                    if (state->linked_moby == -1) break;
                    ((int)state->mount) = &g_moby_pool_start_l11[state->linked_moby];
                    moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), 0.004886923f, PAL_SPEED(DEG_PER_SEC(900)));
                    if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
                    moby_set_state(object, JOBA_TRIBESMAN_RUNS_TO_MOUNT, JOBA_TRIBESMAN_FIGHTS);
                }
            }
            break;
        } else {
            if (state->was_hit == 0) break;
            if (state->start_path != -1 && state->start_path_count == 1) {
                if (object->next_seq != 0x18)
                    anim_start_blended_pal(object, 0x18, 0, PAL_FRAMES(math_random_int_range(5, 15)));
                moby_set_state(object, JOBA_TRIBESMAN_STARTS_PATH, -1);
            } else if (state->start_path != -1 && state->start_path_count > 1) {
                if (object->next_seq != 15)
                    anim_start_blended_pal(object, 15, 0, PAL_FRAMES(math_random_int_range(5, 15)));
                moby_set_state(object, JOBA_TRIBESMAN_FOLLOWS_START_PATH, -1);
                moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), 0.004886923f, PAL_SPEED(DEG_PER_SEC(900)));
            } else {
                object->behavior = JOBA_TRIBESMAN_IS_ALERT;
                if (object->next_seq != 0x18) anim_start_blended_pal(object, 0x18, 0, 17);
            }
            if ((unsigned int)((state->zone) - 1) < 2) {
                if (state->escape_path != -1) {
                    if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
                    moby_set_state(object, JOBA_TRIBESMAN_FOLLOWS_ESCAPE_PATH, JOBA_TRIBESMAN_FIGHTS);
                } else if (state->mount_index != -1) {
                    if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
                    moby_set_state(object, JOBA_TRIBESMAN_RUNS_TO_POST, JOBA_TRIBESMAN_FIGHTS);
                } else if (state->mood == 1) {
                    if (object->next_seq != 0x22)
                        anim_start_blended_pal(object, 0x22, 0, PAL_FRAMES(math_random_int_range(7, 20)));
                    moby_set_state(object, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_FIGHTS);
                } else if (state->is_walking_route != 0) {
                    if (object->next_seq != 0x21) anim_start_blended_pal(object, 0x21, 0, 4);
                    moby_set_state(object, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
                } else {
                    state->damage_taken = 1;
                    if (object->next_seq != 14) anim_start_blended_pal(object, 14, 0, 8);
                    moby_set_state(object, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
                }
            }
            state->was_hit = 0;
            if (state->linked_moby_3 != -1) {
                linked = &g_moby_pool_start_l11[state->linked_moby_3];
                if ((unsigned int)((linked->state) - 5) > 1) {
                    if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
                    moby_set_state(object, JOBA_TRIBESMAN_RUNS_TO_FLYER, JOBA_TRIBESMAN_FIGHTS);
                    (linked->state) = 6;
                    object->command = 1;
                }
                state->was_hit = 1;
            }
            break;
        }
    }
    case JOBA_TRIBESMAN_IS_ALERT: {
        Moby *linked;

        if (moby_enters_behavior(object) != 0) state->effect_size = 6.0f;
        if (state->linked_moby_3 != -1) {
            linked = &g_moby_pool_start_l11[state->linked_moby_3];
            if ((unsigned int)((linked->state) - 5) > 1) {
                state->move.flags &= ~0x10;
                if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
                moby_set_state(object, JOBA_TRIBESMAN_RUNS_TO_FLYER, JOBA_TRIBESMAN_FIGHTS);
                (linked->state) = 6;
                object->command = 1;
            }
        }
        if ((unsigned int)((state->zone) - 1) > 1) break;
        state->move.flags &= ~0x10;
        if (state->escape_path != -1) {
            float nearest_distance;
            int node, nearest;

            if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
            nearest_distance = 100.0f;
            moby_set_state(object, JOBA_TRIBESMAN_FOLLOWS_ESCAPE_PATH, JOBA_TRIBESMAN_FIGHTS);
            node = 0;
            nearest = 0;
            for (; node < (g_paths_l11[state->escape_path]->count); ++node) {
                float d = vec_distance_xy((((char *)object->position)), &g_paths_l11[state->escape_path]->points[node].x);
                if (d < nearest_distance) {
                    nearest_distance = d;
                    nearest = node;
                }
            }
            path_set_follower_nodes(object, g_paths_l11[state->escape_path], -1, nearest);
        }
        if (state->linked_moby_3 != -1) {
            linked = &g_moby_pool_start_l11[state->linked_moby_3];
            if ((unsigned int)((linked->state) - 5) > 1) {
                state->move.flags &= ~0x10;
                if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
                moby_set_state(object, JOBA_TRIBESMAN_RUNS_TO_FLYER, JOBA_TRIBESMAN_FIGHTS);
                (linked->state) = 6;
                object->command = 1;
                break;
            }
            if (state->mood == 1) {
                if (object->next_seq != 0x19) {
                    start_frame = math_random_int_below(4);
                    anim_start_blended_pal(object, 0x19, start_frame, PAL_FRAMES(math_random_int_range(7, 20)));
                }
                moby_set_state(object, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_FIGHTS);
            } else {
                state->damage_taken = 1;
                if (object->next_seq != 14) anim_start_blended_pal(object, 14, 0, 33);
                moby_set_state(object, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
            }
        } else {
            if (state->mood == 1) {
                if (object->next_seq != 0x22) {
                    start_frame = math_random_int_below(4);
                    anim_start_blended_pal(object, 0x22, start_frame, PAL_FRAMES(math_random_int_range(7, 20)));
                }
                moby_set_state(object, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_FIGHTS);
            } else {
                state->damage_taken = 1;
                if (object->next_seq != 14) anim_start_blended_pal(object, 14, 0, 33);
                moby_set_state(object, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
            }
        }
        break;
    }
    case JOBA_TRIBESMAN_FIGHTS: {
        Moby *linked;

        if (moby_enters_behavior(object) != 0)
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(PER_SEC_SQ(DEG(780))), PAL_SPEED(DEG_PER_SEC(1020)));
        if ((unsigned int)((state->zone) - 1) > 1 && object->state != JOBA_TRIBESMAN_RUNS_TO_FLYER &&
            object->state != JOBA_TRIBESMAN_ATTACKS && object->state != JOBA_TRIBESMAN_RUNS_TO_POST && math_random_int_below(4) == 1) {
            object->anim_speed = 1.0f;
            kind = math_random_int_below(4);
            if (kind == 0) (object->next_seq != 14 ? anim_start_blended_pal(object, 14, 0, 8) : (void)0);
            else if (kind == 2) (object->next_seq != 0x1e ? anim_start_blended_pal(object, 0x1e, 0, 17) : (void)0);
            else (object->next_seq != 0x18 ? anim_start_blended_pal(object, 0x18, 0, 17) : (void)0);
            moby_set_state(object, JOBA_TRIBESMAN_STANDS, JOBA_TRIBESMAN_IS_ALERT);
            state->start_path_count = 0;
            state->attack_delay = PAL_FRAMES(math_random_int_range(580, 600));
        }
        if (state->linked_moby_3 != -1) {
            linked = &g_moby_pool_start_l11[state->linked_moby_3];
            if ((unsigned int)((linked->state) - 5) > 1) {
                if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
                moby_set_state(object, JOBA_TRIBESMAN_RUNS_TO_FLYER, JOBA_TRIBESMAN_FIGHTS);
                (linked->state) = 6;
                object->command = 1;
            }
        }
        goto check_route;
    }
    case JOBA_TRIBESMAN_SEES_GRIND: {
        Moby *linked;

        if (g_hero.state.current != HERO_STATE_RIDE) {
            if (state->linked_moby_3 != -1) {
                linked = &g_moby_pool_start_l11[state->linked_moby_3];
                if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
                moby_set_state(object, JOBA_TRIBESMAN_RUNS_TO_FLYER, JOBA_TRIBESMAN_FIGHTS);
                (linked->state) = 6;
                object->command = 1;
            } else if (state->mood != 0) {
                if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
                moby_set_state(object, JOBA_TRIBESMAN_CHASES, JOBA_TRIBESMAN_FIGHTS);
            } else {
                if (object->next_seq != 0x19) anim_start_blended_pal(object, 0x19, 0, 8);
                moby_set_state(object, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_FIGHTS);
            }
        }
        break;
    }
    case JOBA_TRIBESMAN_WAS_HIT:
        if (state->info.health > 0.0f) {
            moby_step_controller_pal(object, (((char *)object->position)),
                          fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]));
        }
        action_flags = moby_update_hit_reaction(object, &state->reaction.fade.timer);
        if ((action_flags & 1) != 0) {
            --g_active_rider_count;
            SetDeathBits_pal(object, 0, 3);
            part_queue_moby_for_glow(object, 0, 0);
            return;
        }
        if ((action_flags & 2) == 0) break;
        state->info.hit_timer = 0;
        if ((unsigned int)((state->zone) - 1) < 2) {
            if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
            moby_set_state(object, JOBA_TRIBESMAN_CHASES, JOBA_TRIBESMAN_FIGHTS);
            if (vec_distance_xy((((char *)object->position)), g_hero.motion.pos) < 2.5f) {
                angle = fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]);
                if (FastDiffRots(object->rot[2], angle) < DEG(35)) {
                    if (object->next_seq != 0x11) anim_start_blended_pal(object, 0x11, 9, 3);
                    moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                    moby_set_state(object, JOBA_TRIBESMAN_ATTACKS, JOBA_TRIBESMAN_FIGHTS);
                }
            }
            if (state->info.hit_kind == 10) {
                if (object->next_seq != 0x11) anim_start_blended_pal(object, 0x11, 9, 3);
                moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                moby_set_state(object, JOBA_TRIBESMAN_ATTACKS, JOBA_TRIBESMAN_FIGHTS);
            }
            if (g_hero.state.current == HERO_STATE_RIDE && state->goal_path != -1) {
                if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, PAL_FRAMES(math_random_int_range(5, 15)));
                moby_set_state(object, JOBA_TRIBESMAN_FOLLOWS_GOAL_PATH, JOBA_TRIBESMAN_SEES_GRIND);
            }
        } else if (state->start_path != -1) {
            state->move.flags &= ~0x10;
            if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, PAL_FRAMES(math_random_int_range(5, 15)));
            moby_set_state(object, JOBA_TRIBESMAN_FOLLOWS_START_PATH, JOBA_TRIBESMAN_IS_ALERT);
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), 0.004886923f, PAL_SPEED(DEG_PER_SEC(900)));
        } else {
            if (object->next_seq != 0x18) anim_start_blended_pal(object, 0x18, 0, 8);
            moby_set_state(object, JOBA_TRIBESMAN_STANDS, JOBA_TRIBESMAN_IS_ALERT);
            state->attack_delay = PAL_FRAMES(math_random_int_range(580, 600));
        }
        break;
    case JOBA_TRIBESMAN_WARNS:
        if (moby_enters_behavior(object) != 0)
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        if (state->mood == 1) {
            if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
            moby_set_state(object, JOBA_TRIBESMAN_CHASES, JOBA_TRIBESMAN_FIGHTS);
        }
        if ((unsigned int)((state->zone) - 1) > 1) {
            if (object->next_seq != 0x1a) anim_start_blended_pal(object, 0x1a, 0, 25);
            moby_set_state(object, JOBA_TRIBESMAN_STANDS, JOBA_TRIBESMAN_IS_ALERT);
            state->attack_delay = PAL_FRAMES(math_random_int_range(580, 600));
            state->start_path_count = 0;
        }
    check_route:
        if (g_hero.state.current == HERO_STATE_RIDE && state->goal_path != -1) {
            if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, PAL_FRAMES(math_random_int_range(5, 15)));
            moby_set_state(object, JOBA_TRIBESMAN_TURNS_TO_PLAYER, JOBA_TRIBESMAN_SEES_GRIND);
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), 0.004886923f, PAL_SPEED(DEG_PER_SEC(900)));
        }
        break;
    case JOBA_TRIBESMAN_RIDES: {
        Moby *linked;

        if (((char *)state->child_278) != 0) moby_copy_joint_transform_to_object(object, ((char *)state->child_278), 1, 0);
        linked = state->mount;
        (*(VecQuad *)object->position) = (*(VecQuad *)linked->position);
        (*(VecQuad *)object->rot) = (*(VecQuad *)linked->rot);
        {
            Moby *carrier = ((char *)state->child_280);
            (*(VecQuad *)carrier->position) = (*(VecQuad *)object->position);
            (*(VecQuad *)carrier->rot) = (*(VecQuad *)object->rot);
            (*(VecQuad *)carrier->position) = (*(VecQuad *)object->position);
            carrier->position[2] += 0.65f;
        }
        if (state->can_attack == 0 || state->mount == 0 ||
            (state->mount->state) == 0xfe || (state->mount->state) == 0xfd) {
            part_spawn_explosion_with_sparks_pal(object, state->child_278->position, -1, 0.5f, 3.0f);
            DeleteMoby(((char *)state->child_278));
            ((char *)state->child_278) = 0;
            DeleteMoby(((char *)state->child_280));
            (((BarlowTribesmanVars *)state->mount->pvars)->can_attack) = 0;
            moby_set_state(object, JOBA_TRIBESMAN_JUMPS_OFF, JOBA_TRIBESMAN_FALLS_OFF);
        } else {
            if (joba_enemy_apply_source_damage(object) == 0) break;
            part_spawn_explosion_with_sparks_pal(object, state->child_278->position, -1, 0.5f, 3.0f);
            DeleteMoby(((char *)state->child_278));
            ((char *)state->child_278) = 0;
            DeleteMoby(((char *)state->child_280));
            (((BarlowTribesmanVars *)state->mount->pvars)->can_attack) = 0;
            if (object->next_seq != 9) anim_start_blended_pal(object, 9, 0, 0);
            moby_set_state(object, JOBA_TRIBESMAN_IS_THROWN_OFF, JOBA_TRIBESMAN_FALLS_OFF);
        }
        break;
    }
    case JOBA_TRIBESMAN_FALLS_OFF:
        if (moby_enters_behavior(object) != 0 && ((char *)state->child_29C) == 0) {
            ((char *)state->child_29C) = CreateMoby(MOBY_CLASS_TRIBESMAN_HELD_OBJECT);
            if (((char *)state->child_29C) != 0) {
                state->child_29C->update_dist = object->update_dist;
                state->child_29C->draw_dist = ((unsigned short)object->draw_dist);
                state->child_29C->in_view = 1;
                ((Moby *)state->child_29C)->light = object->light;
                refresh_moby_spatial_bounds(((char *)state->child_29C));
                state->child_29C->collision = 0;
                moby_copy_joint_transform_to_object(object, ((char *)state->child_29C), 3, 0);
                state->damage_taken = 1;
                object->rot[0] = 0.0f;
                object->rot[1] = 0.0f;
                euler_rotation_basis(object->rot_rows, object->rot);
            } else {
                DeleteMoby(object);
                return;
            }
        }
        break;
    case JOBA_TRIBESMAN_IS_FLYING: {
        JobaTribesmanVars *other_pvars;
        Moby *linked;

        linked = &g_moby_pool_start_l11[state->linked_moby_3];
        state->damage_taken = 0;
        other_pvars = linked->pvars;
        if (linked->next_seq == 1) {
            linked->anim_speed = 0.65f;
            object->anim_speed = 0.65f;
            if (state->has_left != 0) {
                linked->anim_speed = 0.35f;
                object->anim_speed = 0.35f;
            }
        } else { linked->anim_speed = 1.0f; object->anim_speed = 1.0f; }
        if (object->state != JOBA_TRIBESMAN_FLIES) {
            moby_step_controller_pal(object, (((char *)object->position)), fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]));
            distance = vec_distance_xy((((char *)object->position)), g_hero.motion.near_ground_point);
            pitch = fast_arc_tan(distance, g_hero.motion.near_ground_point[2] - object->position[2]);
            if (pitch < -DEG(30)) pitch = -DEG(30);
            else if (pitch > DEG(30)) pitch = DEG(30);
            other_pvars->reaction.top_anim_time = -pitch;
            joint_turn_update(linked, &other_pvars->reaction.state, 2, 0.0432f, PAL_ACCEL(0.3f));
        }
        object->position[0] = linked->position[0];
        object->position[1] = linked->position[1];
        object->position[2] = linked->position[2] + 1.5f;
        euler_rotation_basis(linked->rot_rows, object->rot);
        if ((unsigned int)((state->zone) - 1) > 1 && object->state != JOBA_TRIBESMAN_RISES && object->state != JOBA_TRIBESMAN_FLIES) {
            if (object->next_seq != 0x1f) anim_start_blended_pal(object, 0x1f, 0, 8);
            anim_start_blended_pal(linked, 0, 0, 8);
            moby_set_state(object, JOBA_TRIBESMAN_FLIES, -1);
        }
        if (object->state == JOBA_TRIBESMAN_FLIES && (*(short *)&state->zone) == 2) {
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            if (object->next_seq != 0x20) anim_start_blended_pal(object, 0x20, 0, 8);
            moby_set_state(object, JOBA_TRIBESMAN_HOVERS, -1);
            anim_start_blended_pal(linked, 1, 0, 8);
        }
        break;
    }
    case 9:
        distance = coll_probe_ground_height_below((((char *)object->position)), 0, 0.5f);
        math_spring_float_to_goal(&object->position[2], (float *)(&state->mount_velocity), distance,
                     PAL_ACCEL(PER_SEC_SQ(2)), PAL_ACCEL(PER_SEC_SQ(1)), PAL_SPEED(0.31333333f));
        break;
    default:
        break;
    }
    switch (object->state) {
    case JOBA_TRIBESMAN_JUMPS_OFF:
    case JOBA_TRIBESMAN_IS_THROWN_OFF: {
        float range;

        if ((object->anim_flags & MOBY_ANIM_ENDED) != 0) {
            object->flags |= MOBY_IS_TARGET | MOBY_TAKES_HITS;
            ((int)object->collision) = object->pclass->collision;
            moby_set_state(object, JOBA_TRIBESMAN_STANDS, JOBA_TRIBESMAN_IS_ALERT);
            if (state->attack_delay < 250) state->attack_delay = PAL_FRAMES(math_random_int_range(480, 600));
            if (object->next_seq != 13) anim_start_blended_pal(object, 13, 0, 8);
            if (state->info.health <= 0.0f) state->info.health = 0.1f;
        }
        range = moby_get_anim_value(object);
        if (range >= 10.0f) object->position[2] = coll_probe_ground_height_below((((char *)object->position)), 0, 0.5f);
        if (range >= 1.5f && range <= 17.0f) {
            offset.v[0] = FastCos(object->rot[2] + DEG(180)) * 0.15f;
            offset.v[1] = FastSin(object->rot[2] + DEG(180)) * 0.15f;
            offset.v[2] = 0.0f;
            side.v[0] = FastCos(object->rot[2] + DEG(90)) * 0.05f;
            side.v[1] = FastSin(object->rot[2] + DEG(90)) * 0.05f;
            side.v[2] = 0.0f;
            point.word = (*(VecQuad *)object->position);
            FastVecAdd(&point, (((char *)object->position)), &side);
            FastVecAdd(&point, (((char *)object->position)), &offset);
            moby_move_over_ground(object, (((char *)object->position)), &point, 0.5f, 0.55f, 0.5f, DEG(30), 0);
        }
        break;
    }
    case JOBA_TRIBESMAN_TALKS: {
        Moby *target = ((char *)state->target);

        if (target == 0) break;
        if (state->seat == 3 && object->behavior != 10) {
            limit = DEG(90);
            angle = fast_arc_tan(target->position[0] - object->position[0], target->position[1] - object->position[1]);
            angle = fast_subtract_rotations(angle, object->rot[2]);
            if (moby_is_switched_on(object) != 0) angle = -angle;
            if (angle > limit) angle = limit;
            else if (angle < -limit) angle = -limit;
            state->joint4_turn.goal[2] = angle;
        }
    }
        if (state->seat == 1 && object->seq == 0x1c && math_random_int_below(200) == 1) {
            if (object->next_seq != 0x1b) anim_start_blended_pal(object, 0x1b, 0, 25);
            if (math_random_int_below(3) == 1) (object->next_seq != 0x1a ? anim_start_blended_pal(object, 0x1a, 0, 25) : (void)0);
        }
        if ((unsigned int)((object->seq) - 0x1a) < 2 && (object->anim_flags & MOBY_ANIM_ENDED) != 0) {
            if (object->next_seq != 0x1d) anim_start_blended_pal(object, 0x1d, 0, 25);
            if (state->target->oclass == MOBY_CLASS_JOBA_TRIBESMAN) {
                (((BarlowTribesmanVars *)state->target->pvars)->collision) = 1;
                state->seat = 2;
            }
        }
        if (object->seq == 0x1d && (object->anim_flags & MOBY_ANIM_ENDED) != 0) {
            if (object->next_seq != 0x1e) anim_start_blended_pal(object, 0x1e, 0, 25);
            if (state->seat == 1) (object->next_seq != 0x1c ? anim_start_blended_pal(object, 0x1c, 0, 25) : (void)0);
            if (state->seat == 3) {
                unsigned short *ids;
                Moby *linked;

                ids = g_moby_group_lists_l11[object->group];
                for (;;) {
                    linked = moby_at(group_entry_id(ids));
                    if (moby_state(linked) >= 0 && moby_class(linked) == MOBY_CLASS_JOBA_TRIBESMAN &&
                        rider_kind(linked) == 1)
                        break;
                    if (*(short *)ids++ < 0) goto partner_done;
                }
                ((char *)state->target) = linked;
            partner_done:;
            }
        }
        if (state->seat == 1 && object->seq == 0x1e) (object->next_seq != 0x1d ? anim_start_blended_pal(object, 0x1d, 0, 17) : (void)0);
        if (state->seat == 3 && state->target->seq == 0x1d) (object->next_seq != 0x1d ? anim_start_blended_pal(object, 0x1d, 0, 29) : (void)0);
        break;
    case JOBA_TRIBESMAN_STARTS_PATH:
        state->damage_taken = 1;
        if ((object->anim_flags & MOBY_ANIM_ENDED) != 0) {
            moby_set_state(object, JOBA_TRIBESMAN_FOLLOWS_START_PATH, -1);
            if (object->next_seq != 0x10) anim_start_blended_pal(object, 0x10, 0, 25);
            state->damage_taken = 0;
        }
        break;
    case JOBA_TRIBESMAN_FOLLOWS_START_PATH:
        if (path_follow_nodes_pal(object, g_paths_l11[state->start_path]) == 0) break;
        moby_set_state(object, JOBA_TRIBESMAN_ENDS_PATH, -1);
        if (object->next_seq != 0x18) anim_start_blended_pal(object, 0x18, 0, 17);
        if (object->behavior == JOBA_TRIBESMAN_IS_ALERT && state->exit_path != -1) moby_set_state(object, JOBA_TRIBESMAN_PAUSES_ON_EXIT_PATH, -1);
        break;
    case JOBA_TRIBESMAN_FOLLOWS_GOAL_PATH:
        if (path_follow_nodes_pal(object, g_paths_l11[state->goal_path]) != 0) {
            moby_set_state(object, JOBA_TRIBESMAN_ENDS_PATH, -1);
            if (object->next_seq != 0x18) anim_start_blended_pal(object, 0x18, 0, 17);
        }
        break;
    case JOBA_TRIBESMAN_TURNS_TO_PLAYER:
        moby_turn_toward_target_l01_pal(object, g_paths_l11[state->goal_path]->points);
        if (vec_distance_xy((((char *)object->position)), g_paths_l11[state->goal_path]->points) < 0.5f) {
            if (object->next_seq != 0x25) anim_start_blended_pal(object, 0x25, 0, 8);
            moby_set_state(object, JOBA_TRIBESMAN_GESTURES, -1);
        }
        if (state->is_leaving != 0) {
            if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, PAL_FRAMES(math_random_int_range(5, 15)));
            moby_set_state(object, JOBA_TRIBESMAN_FOLLOWS_GOAL_PATH, JOBA_TRIBESMAN_SEES_GRIND);
        }
        break;
    case JOBA_TRIBESMAN_GESTURES:
        if ((object->anim_flags & MOBY_ANIM_ENDED) != 0) {
            if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, PAL_FRAMES(math_random_int_range(5, 15)));
            moby_set_state(object, JOBA_TRIBESMAN_FOLLOWS_GOAL_PATH, JOBA_TRIBESMAN_SEES_GRIND);
            state->is_leaving = 1;
        }
        break;
    case JOBA_TRIBESMAN_ENDS_PATH:
        if ((object->anim_flags & MOBY_ANIM_ENDED) != 0) {
            moby_set_controller_speed_limits(object, 0.0022f, PAL_SPEED(PER_SEC(2.75f)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            if (moby_count_group_not_in_state(object->group, -1) > 1) {
                ((char *)state->target) = (char *)moby_find_linked_object(object);
                moby_set_state(object, JOBA_TRIBESMAN_TURNS_TO_GROUP, -1);
                if (object->next_seq != 0x1c) anim_start_blended_pal(object, 0x1c, 0, 25);
                state->seat = 1;
                if (state->target->seq == 0x1c) {
                    if (object->next_seq != 0x1e) anim_start_blended_pal(object, 0x1e, 0, 25);
                    state->seat = 2;
                }
            }
        }
        break;
    case JOBA_TRIBESMAN_TURNS_TO_GROUP:
        moby_step_controller_pal(object, (((char *)object->position)),
                      fast_arc_tan(state->target->position[0] - object->position[0], state->target->position[1] - object->position[1]));
        angle = fast_arc_tan(state->target->position[0] - object->position[0], state->target->position[1] - object->position[1]);
        if (FastDiffRots(object->rot[2], angle) < PAL_TO_USA_SPEED(PER_SEC(DEG(360)))) moby_set_state(object, JOBA_TRIBESMAN_TALKS, -1);
        break;
    case JOBA_TRIBESMAN_FOLLOWS_ENTER_PATH:
        moby_set_controller_speed_limits(object, 0.0022f, PAL_SPEED(PER_SEC(2.75f)), PAL_ACCEL(PER_SEC_SQ(DEG(780))), PAL_SPEED(DEG_PER_SEC(1020)));
        if (path_follow_nodes_pal(object, g_paths_l11[state->enter_path]) != 0) {
            moby_set_state(object, JOBA_TRIBESMAN_PAUSES, -1);
            if (object->next_seq != 13) anim_start_blended_pal(object, 13, 0, 17);
        }
        break;
    case JOBA_TRIBESMAN_FOLLOWS_ENTER_PATH_ALERT: {
        float turn_scale = 1.0f;
        float turned;

        moby_set_controller_speed_limits(object, 0.0022f, PAL_SPEED(PER_SEC(2.75f)), PAL_ACCEL(PER_SEC_SQ(DEG(1560))), PAL_SPEED(DEG_PER_SEC(2040)));
        if (path_follow_nodes_pal(object, g_paths_l11[state->enter_path]) != 0) {
            path = g_paths_l11[state->enter_path];
            distance = vec_distance_xy((((char *)object->position)), path->points);
            other_distance = vec_distance_xy((((char *)object->position)), (char *)((u8 *)path + ((path->count)) * 16));
            if (other_distance < distance) path_set_follower_nodes(object, g_paths_l11[state->enter_path], 0, (path->count) - 1);
            else path_set_follower_nodes(object, g_paths_l11[state->enter_path], (path->count) - 1, 0);
            if (math_random_int_below(5) == 1) {
                if (object->next_seq != 0x19) anim_start_blended_pal(object, 0x19, 0, 12);
                moby_set_state(object, JOBA_TRIBESMAN_PAUSES_ALERT, -1);
            }
        }
        limit = DEG(90);
        angle = fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]);
        angle = fast_subtract_rotations(angle, object->rot[2]);
        if (moby_is_switched_on(object) != 0) angle = FastAddRotations(angle, DEG(180));
        if (angle > limit) angle = limit;
        else if (angle < -limit) angle = -limit;
        turned = FastAddRotations(angle * turn_scale, state->joint4_turn.goal[2]);
        state->joint4_turn.goal[2] = turned;
        if (turned > limit) state->joint4_turn.goal[2] = limit;
        else if (turned < -limit) state->joint4_turn.goal[2] = -limit;
        break;
    }
    case JOBA_TRIBESMAN_PAUSES_ALERT:
        moby_step_controller_pal(object, (((char *)object->position)), fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]));
        if ((object->anim_flags & MOBY_ANIM_ENDED) != 0) {
            moby_set_state(object, JOBA_TRIBESMAN_FOLLOWS_ENTER_PATH_ALERT, -1);
            if (object->next_seq != 0x10) anim_start_blended_pal(object, 0x10, 0, 17);
        }
        break;
    case JOBA_TRIBESMAN_PAUSES:
        if ((object->anim_flags & MOBY_ANIM_ENDED) != 0) {
            path = g_paths_l11[state->enter_path];
            distance = vec_distance_xy((((char *)object->position)), path->points);
            other_distance = vec_distance_xy((((char *)object->position)), (char *)((u8 *)path + ((path->count)) * 16));
            if (other_distance < distance) path_set_follower_nodes(object, g_paths_l11[state->enter_path], 0, (path->count) - 1);
            else path_set_follower_nodes(object, g_paths_l11[state->enter_path], (path->count) - 1, 0);
            moby_set_state(object, JOBA_TRIBESMAN_FOLLOWS_ENTER_PATH, -1);
            if (object->next_seq != 0x10) anim_start_blended_pal(object, 0x10, 0, 17);
        }
        break;
    case JOBA_TRIBESMAN_STANDS:
        moby_turn_toward_position(object, g_hero.moby, &state->brake,
                     0.001f, 0.01f, 0.1f);
        if ((object->anim_flags & MOBY_ANIM_ENDED) != 0) {
            if (object->next_seq != 0x17) anim_start_blended_pal(object, 0x17, 0, 17);
            moby_set_state(object, JOBA_TRIBESMAN_WANDERS, -1);
            state->move.flags |= 0x10;
            if (state->exit_path != -1) (*(VecQuad *)state->goal) = (*(VecQuad *)g_paths_l11[state->exit_path]->points);
        }
        break;
    case JOBA_TRIBESMAN_WANDERS:
        state->damage_taken = 1;
        moby_turn_toward_position(object, g_hero.moby, &state->brake,
                     0.001f, 0.01f, 0.1f);
        moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(2)), PAL_SPEED(PER_SEC(1)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        moby_turn_toward_target_l01_pal((char *)object, state->goal);
        if (vec_distance_xy((((char *)object->position)), state->goal) < 2.0f) {
            state->move.flags &= ~0x10;
            moby_set_state(object, JOBA_TRIBESMAN_ENDS_WANDER, -1);
            if (object->next_seq != 0x18) anim_start_blended_pal(object, 0x18, 0, 17);
            if (state->exit_path != -1) moby_set_state(object, JOBA_TRIBESMAN_PAUSES_ON_EXIT_PATH, -1);
        }
        break;
    case JOBA_TRIBESMAN_FOLLOWS_EXIT_PATH:
        moby_set_controller_speed_limits(object, 0.0022f, PAL_SPEED(PER_SEC(2.75f)), PAL_ACCEL(PER_SEC_SQ(DEG(780))), PAL_SPEED(DEG_PER_SEC(1020)));
        if (path_follow_nodes_pal(object, g_paths_l11[state->exit_path]) != 0) {
            moby_set_state(object, JOBA_TRIBESMAN_PAUSES_ON_EXIT_PATH, -1);
            if (object->next_seq != 0x18) anim_start_blended_pal(object, 0x18, 0, 17);
        }
        break;
    case JOBA_TRIBESMAN_PAUSES_ON_EXIT_PATH:
        if ((object->anim_flags & MOBY_ANIM_ENDED) != 0) {
            path = g_paths_l11[state->exit_path];
            distance = vec_distance_xy((((char *)object->position)), path->points);
            other_distance = vec_distance_xy((((char *)object->position)), (char *)((u8 *)path + ((path->count)) * 16));
            if (other_distance < distance) path_set_follower_nodes(object, g_paths_l11[state->exit_path], 0, (path->count) - 1);
            else path_set_follower_nodes(object, g_paths_l11[state->exit_path], (path->count) - 1, 0);
            moby_set_state(object, JOBA_TRIBESMAN_FOLLOWS_EXIT_PATH, -1);
            if (object->next_seq != 0x10) anim_start_blended_pal(object, 0x10, 0, 17);
        }
        break;
    case JOBA_TRIBESMAN_CHASES: {
        JobaTribesmanVars *other_pvars;

        if (vec_distance_xy((((char *)object->position)), g_hero.motion.pos) < 3.5f && state->info.health > 1.0f) {
            state->damage_taken = 1;
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(2)), PAL_SPEED(PER_SEC(1)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            moby_set_state(object, JOBA_TRIBESMAN_CHARGES, -1);
            if (object->next_seq != 0x17) anim_start_blended_pal(object, 0x17, 0, 8);
            break;
        }
        if (vec_distance_xy((((char *)object->position)), g_hero.motion.pos) < 2.5f) {
            angle = fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]);
            if (FastDiffRots(object->rot[2], angle) < DEG(20)) {
                if (object->next_seq != 0x11) anim_start_blended_pal(object, 0x11, 0, 8);
                moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                moby_set_state(object, JOBA_TRIBESMAN_ATTACKS, JOBA_TRIBESMAN_FIGHTS);
                break;
            }
        }
        if (vec_distance_xy((((char *)object->position)), g_hero.motion.pos) < 2.5f) {
            moby_step_controller_pal(object, (((char *)object->position)), fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]));
            break;
        }
        if (state->has_route == 0) {
            moby_turn_toward_target_and_step_pal((char *)object, g_hero.motion.pos, state->angle_298);
        } else if (tribesman_turn_toward_point_pal((char *)object, (char *)(Vector *)g_hero.motion.pos, object->rot[2], 7.0f, 0.25f, state->angle_298) != 0 &&
                   object->group <= g_moby_group_count_l11 && moby_count_group_not_in_state(object->group, -1) > 1) {
            unsigned short *ids;
            unsigned int id;

            ids = g_moby_group_lists_l11[object->group];
            do {
                Moby *partner;

                id = *ids;
                partner = &g_moby_pool_start_l11[id & 0x7fff];
                other_pvars = partner->pvars;
                if (other_pvars->mood == 0) {
                    distance = vec_distance_xy(partner->position, g_hero.motion.pos);
                    other_distance = vec_distance_xy((((char *)object->position)), g_hero.motion.pos);
                    if (distance < other_distance && other_pvars->info.health > 0.0f) {
                        other_pvars->mood = 1;
                        state->mood = 0;
                        if (object->next_seq != 14) anim_start_blended_pal(object, 14, 0, 8);
                        moby_set_state(object, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
                    }
                    break;
                }
                ++ids;
            } while ((short)id >= 0);
        }
        break;
    }
    case JOBA_TRIBESMAN_RUNS_TO_FLYER: {
        JobaTribesmanVars *other_pvars;
        Moby *linked;

        linked = &g_moby_pool_start_l11[state->linked_moby_3];
        other_pvars = linked->pvars;
        if (linked->state != 5) {
            vec_spring_to_target(linked->rot, object->rot, &state->mount_velocity, PAL_ACCEL(DEG_PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(8)), PAL_SPEED(PER_SEC(DEG(360))));
            euler_rotation_basis(linked->rot_rows, linked->rot);
            linked->position[2] += (((*(float *)((char *)other_pvars + 0x5c)) - 1.2f) - linked->position[2]) * 0.11f;
        }
        moby_turn_toward_target_l01_pal((char *)object, linked->position);
        if (vec_distance_xy((((char *)object->position)), linked->position) < 1.5f && linked->state != 5) {
            linked->state = 6;
            object->position[0] = linked->position[0];
            object->position[1] = linked->position[1];
            object->position[2] = linked->position[2] + 1.5f;
            state->ride_height = linked->position[2] + 0.75f;
            if (object->next_seq != 0x1f) anim_start_blended_pal(object, 0x1f, 0, 21);
            moby_set_state(object, JOBA_TRIBESMAN_RISES, JOBA_TRIBESMAN_IS_FLYING);
            state->is_mounted = 0;
            object->command = 1;
        }
        break;
    }
    case JOBA_TRIBESMAN_RUNS_TO_POST: {
        Moby *linked;

        linked = &g_moby_pool_start_l11[state->mount_index];
        moby_turn_toward_target_l01_pal((char *)object, (char *)linked->position);
        if (vec_distance_xy((((char *)object->position)), linked->position) < 0.25f) {
            if (vec_distance_xy((((char *)object->position)), g_hero.motion.pos) < 8.0f) {
                state->damage_taken = 1;
                if (object->next_seq != 0x15) anim_start_blended_pal(object, 0x15, 0, 8);
                moby_set_state(object, JOBA_TRIBESMAN_WATCHES, -1);
            } else {
                state->damage_taken = 1;
                if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
                moby_set_state(object, JOBA_TRIBESMAN_COMES_CLOSER, JOBA_TRIBESMAN_WARNS);
            }
            if (state->mood != 0) {
                if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
                moby_set_state(object, JOBA_TRIBESMAN_CHASES, JOBA_TRIBESMAN_FIGHTS);
            }
            moby_switch(linked, 5);
        }
        break;
    }
    case JOBA_TRIBESMAN_RISES: {
        Moby *linked;

        linked = &g_moby_pool_start_l11[state->linked_moby_3];
        math_spring_float_to_goal(&linked->position[2], (float *)(&state->mount_velocity), state->ride_height,
                     PAL_ACCEL(PER_SEC_SQ(1)), PAL_ACCEL(PER_SEC_SQ(6)), PAL_SPEED(PER_SEC(2)));
        object->position[2] = (linked->position[2]) + 1.5f;
        if (math_fabs((linked->position[2]) - state->ride_height) < 0.1f) {
            if (object->next_seq != 0x20) anim_start_blended_pal(object, 0x20, 0, 4);
            moby_set_state(object, JOBA_TRIBESMAN_HOVERS, -1);
            if ((linked->next_seq) != 1) anim_start_blended_pal(linked, 1, 0, 4);
        }
        angle = fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]);
        if (FastDiffRots(object->rot[2], angle) < DEG_PER_SEC(900) && (linked->next_seq) != 1) {
            anim_start_blended_pal(linked, 1, 0, 4);
            if (object->next_seq != 0x20) anim_start_blended_pal(object, 0x20, 0, 4);
            break;
        }
        if ((linked->seq) != 1) break;
        if (moby_anim_passes_pal(linked, 6.0f) != 0 || moby_anim_passes_pal(linked, 12.0f) != 0 || moby_anim_passes_pal(linked, 0.0f) != 0) {
            moby_transform_joint_to_world(linked, 1, &offset);
            FastVecSub(&side, g_hero.motion.near_ground_point, &offset);
            vec_scale_to_length(&side, &side, PAL_SPEED(0.5f));
            robot_spawn_debris_pal(linked, &side, &offset, 0, (float)state->info.attack_damage[1]);
            break;
        } else if (moby_anim_passes_pal(linked, 3.0f) != 0 || moby_anim_passes_pal(linked, 9.0f) != 0 || moby_anim_passes_pal(linked, 15.0f) != 0) {
            moby_transform_joint_to_world(linked, 0, &offset);
            FastVecSub(&side, g_hero.motion.near_ground_point, &offset);
            vec_scale_to_length(&side, &side, PAL_SPEED(0.5f));
            robot_spawn_debris_pal(linked, &side, &offset, 0, (float)state->info.attack_damage[1]);
            break;
        }
        break;
    }
    case JOBA_TRIBESMAN_HOVERS: {
        Moby *linked;

        linked = &g_moby_pool_start_l11[state->linked_moby_3];
        if (moby_anim_passes_pal(linked, 6.0f) != 0 || moby_anim_passes_pal(linked, 12.0f) != 0 || moby_anim_passes_pal(linked, 0.0f) != 0) {
            moby_transform_joint_to_world(linked, 1, &offset);
            FastVecSub(&side, g_hero.motion.near_ground_point, &offset);
            vec_scale_to_length(&side, &side, PAL_SPEED(0.5f));
            robot_spawn_debris_pal(linked, &side, &offset, 0, (float)state->info.attack_damage[1]);
            break;
        } else if (moby_anim_passes_pal(linked, 3.0f) != 0 || moby_anim_passes_pal(linked, 9.0f) != 0 || moby_anim_passes_pal(linked, 15.0f) != 0) {
            moby_transform_joint_to_world(linked, 0, &offset);
            FastVecSub(&side, g_hero.motion.near_ground_point, &offset);
            vec_scale_to_length(&side, &side, PAL_SPEED(0.5f));
            robot_spawn_debris_pal(linked, &side, &offset, 0, (float)state->info.attack_damage[1]);
            break;
        }
        break;
    }
    case JOBA_TRIBESMAN_FLIES: {
        char *node, *next;
        Moby *mount;

        if (state->route_path == -1) break;
        moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_SPEED(DEG_PER_SEC(8)), 0.0069813184f);
        node = (char *)((u8 *)g_paths_l11[state->route_path] + (state->route_point) * 16);
        mount = &g_moby_pool_start_l11[state->linked_moby_3];
        moby_step_controller_pal(object, (((char *)object->position)), fast_arc_tan((*(float *)((char *)node + 0x10)) - object->position[0], (*(float *)((char *)node + 0x14)) - object->position[1]));
        object->position[0] = mount->position[0];
        object->position[1] = mount->position[1];
        object->position[2] = mount->position[2] + 1.5f;
        euler_rotation_basis(mount->rot_rows, object->rot);
        next = (char *)((u8 *)g_paths_l11[state->route_path] + (state->route_point) * 16);
        angle = fast_arc_tan((*(float *)((char *)next + 0x10)) - object->position[0], (*(float *)((char *)next + 0x14)) - object->position[1]);
        if (FastDiffRots(object->rot[2], angle) <= PAL_TO_USA_SPEED(PER_SEC(DEG(360)))) {
            ++state->route_point;
            if (state->route_point > 1) state->route_point = 0;
            if (object->seq == 0x20 && object->state_time > 120) {
                if (object->next_seq != 0x1f) anim_start_blended_pal(object, 0x1f, 0, 8);
                anim_start_blended_pal(mount, 0, 0, 8);
            }
        }
        if (state->is_mounted != 0) {
            STUB_printf(g_str_tribesman_debug);
            if (object->next_seq != 0x20) anim_start_blended_pal(object, 0x20, 0, 4);
            anim_start_blended_pal(mount, 1, 0, 4);
            state->is_mounted = 0;
            object->state_time = 0;
        }
        if (object->seq != 0x20) break;
        if (moby_anim_passes_pal(mount, 6.0f) != 0 || moby_anim_passes_pal(mount, 12.0f) != 0 || moby_anim_passes_pal(mount, 0.0f) != 0) {
            moby_transform_joint_to_world(mount, 1, &offset);
            vec_build_spherical_offset(side.v, 0.6f, object->rot[2],
                          fast_arc_tan(vec_distance_xy(&offset, g_hero.motion.near_ground_point), g_hero.motion.near_ground_point[2] - offset.v[2]));
            robot_spawn_debris_pal(mount, &side, &offset, 0, (float)state->info.attack_damage[1]);
        } else if (moby_anim_passes_pal(mount, 3.0f) != 0 || moby_anim_passes_pal(mount, 9.0f) != 0 || moby_anim_passes_pal(mount, 15.0f) != 0) {
            moby_transform_joint_to_world(mount, 0, &offset);
            vec_build_spherical_offset(side.v, 0.6f, object->rot[2],
                          fast_arc_tan(vec_distance_xy(&offset, g_hero.motion.near_ground_point), g_hero.motion.near_ground_point[2] - offset.v[2]));
            robot_spawn_debris_pal(mount, &side, &offset, 0, (float)state->info.attack_damage[1]);
        }
        break;
    }
    case JOBA_TRIBESMAN_TAUNTS:
        state->damage_taken = 0;
        moby_step_controller_pal(object, (((char *)object->position)), fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]));
        if ((object->anim_flags & MOBY_ANIM_ENDED) == 0 && state->is_jumping == 0 && object->seq != 15) break;
        if (vec_distance_xy((((char *)object->position)), g_hero.motion.pos) < 8.0f) {
            state->damage_taken = 1;
            if (object->next_seq != 0x15) anim_start_blended_pal(object, 0x15, 0, 8);
            moby_set_state(object, JOBA_TRIBESMAN_WATCHES, -1);
        } else {
            state->damage_taken = 1;
            if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
            moby_set_state(object, JOBA_TRIBESMAN_COMES_CLOSER, JOBA_TRIBESMAN_WARNS);
        }
        if (state->mood != 0) {
            if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
            moby_set_state(object, JOBA_TRIBESMAN_CHASES, JOBA_TRIBESMAN_FIGHTS);
        }
        break;
    case JOBA_TRIBESMAN_RUNS_TO_MOUNT:
        moby_turn_toward_target_l01_pal((char *)object, state->mount->position);
        if (vec_distance_xy((((char *)object->position)), state->mount->position) < 2.1f) {
            if (object->next_seq != 0) anim_start_blended_pal(object, 0, 0, 17);
            moby_set_state(object, JOBA_TRIBESMAN_CLIMBS_ON_MOUNT, -1);
        }
        break;
    case JOBA_TRIBESMAN_CLIMBS_ON_MOUNT:
        MobySpringTurn((struct family_27f9_object *)object, &state->brake, (state->mount->rot[2]),
                     0.003f, 0.03f, PAL_SPEED(PER_SEC(DEG(360))));
        FastVecSub(&offset, state->mount->position, (((char *)object->position)));
        vec_scale_to_length(&offset, &offset, 0.120000005f);
        FastVecAdd((((char *)object->position)), (((char *)object->position)), &offset);
        if (vec_distance_xy((((char *)object->position)), state->mount->position) < 0.05f) {
            moby_set_state(object, JOBA_TRIBESMAN_SITS, JOBA_TRIBESMAN_RIDES);
            {
                Moby *dock = state->mount;

                (*(VecQuad *)object->position) = (*(VecQuad *)dock->position);
                (*(VecQuad *)object->rot) = (*(VecQuad *)dock->rot);
            }
            ((int)object->collision) = 0;
            object->flags &= ~(MOBY_IS_TARGET | MOBY_TAKES_HITS);
            {
                char *dock_state = (state->mount->pvars);

                (*(char **)((char *)dock_state + 0x27c)) = object;
                (*(int *)((char *)dock_state + 0x2c8)) = 0;
            }
            ((char *)state->child_280) = CreateMoby(MOBY_CLASS_TRIBESMAN_RIDER_OBJECT);
            if (((char *)state->child_280) != 0) {
                state->child_280->update_dist = object->update_dist;
                state->child_280->in_view = 0;
                refresh_moby_spatial_bounds(((char *)state->child_280));
                {
                    Moby *carrier = ((char *)state->child_280);

                    (*(VecQuad *)carrier->position) = (*(VecQuad *)object->position);
                    carrier->position[2] += 0.75f;
                }
            }
            state->can_attack = 1;
        }
        break;
    case JOBA_TRIBESMAN_WATCHES:
        moby_turn_toward_position(object, g_hero.moby, &state->brake, 0.001f, 0.01f, 0.1f);
        if (vec_distance_xy((((char *)object->position)), g_hero.motion.pos) > 12.0f) {
            if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
            moby_set_state(object, JOBA_TRIBESMAN_COMES_CLOSER, -1);
        }
        if (vec_distance_xy((((char *)object->position)), g_hero.motion.pos) < 2.5f) {
            if (object->next_seq != 0x11) anim_start_blended_pal(object, 0x11, 0, 8);
            moby_set_state(object, JOBA_TRIBESMAN_ATTACKS, -1);
        }
        if (math_random_int_below(3) == 1 && (object->anim_flags & MOBY_ANIM_ENDED) != 0) {
            if (object->next_seq != 0x19) anim_start_blended_pal(object, 0x19, 0, 8);
            if (math_random_int_below(3) == 1) (object->next_seq != 0x18 ? anim_start_blended_pal(object, 0x18, 0, 8) : (void)0);
            moby_set_state(object, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
        }
        break;
    case JOBA_TRIBESMAN_COMES_CLOSER:
        if (state->has_route != 0) {
            if (tribesman_turn_toward_point_pal((char *)object, (char *)(Vector *)g_hero.motion.pos, object->rot[2], 7.0f, 0.25f, state->angle_298) != 0) {
                if (object->next_seq != 0x15) anim_start_blended_pal(object, 0x15, 0, 8);
                moby_set_state(object, JOBA_TRIBESMAN_WATCHES, -1);
            }
        } else {
            moby_turn_toward_target_and_step_pal((char *)object, g_hero.motion.pos, state->angle_298);
        }
        if (vec_distance_xy((((char *)object->position)), g_hero.motion.pos) < 8.0f) {
            if (object->next_seq != 0x15) anim_start_blended_pal(object, 0x15, 0, 8);
            moby_set_state(object, JOBA_TRIBESMAN_WATCHES, -1);
        }
        break;
    case JOBA_TRIBESMAN_CHARGES:
        if (vec_distance_xy((((char *)object->position)), g_hero.motion.pos) < 2.5f) {
            angle = fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]);
            if (FastDiffRots(object->rot[2], angle) < DEG(20)) {
                if (object->next_seq != 0x11) anim_start_blended_pal(object, 0x11, 0, 5);
                moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                moby_set_state(object, JOBA_TRIBESMAN_ATTACKS, JOBA_TRIBESMAN_FIGHTS);
                break;
            }
        }
        if (vec_distance_xy((((char *)object->position)), g_hero.motion.pos) < 2.5f) {
            moby_step_controller_pal(object, (((char *)object->position)), fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]));
            break;
        }
        if (vec_distance_xy((((char *)object->position)), g_hero.motion.pos) > 5.0f) {
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
            moby_set_state(object, JOBA_TRIBESMAN_CHASES, -1);
        } else {
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(2)), PAL_SPEED(PER_SEC(1)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            moby_turn_toward_target_and_step_pal((char *)object, g_hero.motion.pos, state->angle_298);
        }
        break;
    case JOBA_TRIBESMAN_FOLLOWS_ESCAPE_PATH:
        if (vec_distance_xy((((char *)object->position)), g_hero.motion.pos) < 2.5f) {
            if (object->next_seq != 0x11) anim_start_blended_pal(object, 0x11, 0, 2);
            moby_set_state(object, JOBA_TRIBESMAN_ATTACKS, -1);
            state->escape_path = -1;
            state->move.braking = 0.0012f;
        } else {
            state->move.braking = 0.006f;
            if (path_follow_nodes_pal(object, g_paths_l11[state->escape_path]) != 0) {
                if (state->mood == 1) {
                    if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
                    moby_set_state(object, JOBA_TRIBESMAN_CHASES, JOBA_TRIBESMAN_FIGHTS);
                } else {
                    state->damage_taken = 1;
                    if (math_random_int_below(3) == 1) {
                        if (object->next_seq != 14) anim_start_blended_pal(object, 14, 0, 8);
                        moby_set_state(object, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
                    } else {
                        if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
                        moby_set_state(object, JOBA_TRIBESMAN_COMES_CLOSER, JOBA_TRIBESMAN_WARNS);
                    }
                }
                state->escape_path = -1;
            }
        }
        break;
    case JOBA_TRIBESMAN_ATTACKS: {
        float range;

        state->damage_taken = 0;
        range = moby_get_anim_value(object);
        if (object->seq == 0x11 && range >= 10.0f && range <= 15.0f) {
            moby_transform_joint_to_world(object, 2, &offset);
            side.v[0] = FastCos(object->rot[2]) * 0.5f;
            side.v[1] = FastSin(object->rot[2]) * 0.5f;
            side.v[2] = 0.0f;
            FastVecAdd(&offset, &offset, &side);
            coll_sweep_from_object(object, &offset, 1, 0.4f, state->touch_damage, 1.0f, 0, 1, 0);
            side.v[0] = FastCos(object->rot[2]);
            side.v[1] = FastSin(object->rot[2]);
            side.v[2] = 0.0f;
            FastVecAdd(&offset, &offset, &side);
            coll_sweep_from_object(object, &offset, 1, 0.4f, state->touch_damage, 1.0f, 0, 1, 0);
        } else object->anim_speed = 1.0f;
        if ((object->anim_flags & MOBY_ANIM_ENDED) == 0) break;
        if (state->info.health > 1.0f) {
            if (object->next_seq != 0x22) anim_start_blended_pal(object, 0x22, 0, 8);
            if (math_random_int_below(2) == 1) (object->next_seq != 14 ? anim_start_blended_pal(object, 14, 0, 8) : (void)0);
            moby_set_state(object, JOBA_TRIBESMAN_RECOVERS, -1);
        } else {
            if (object->next_seq != 0x22) anim_start_blended_pal(object, 0x22, 0, 8);
            if (math_random_int_below(2) == 1) (object->next_seq != 14 ? anim_start_blended_pal(object, 14, 0, 8) : (void)0);
            moby_set_state(object, JOBA_TRIBESMAN_RECOVERS, -1);
        }
        if (object->behavior != JOBA_TRIBESMAN_FIGHTS) {
            moby_set_state(object, JOBA_TRIBESMAN_WATCHES, -1);
            if (object->next_seq != 0x15) anim_start_blended_pal(object, 0x15, 0, 8);
        }
        break;
    }
    case JOBA_TRIBESMAN_RECOVERS:
        if ((object->anim_flags & MOBY_ANIM_ENDED) != 0) {
            if (vec_distance_xy((((char *)object->position)), g_hero.motion.pos) < 2.5f) {
                if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
                moby_set_state(object, JOBA_TRIBESMAN_CHASES, -1);
            } else {
                if (object->next_seq != 15) anim_start_blended_pal(object, 15, 0, 8);
                moby_set_state(object, JOBA_TRIBESMAN_CHASES, -1);
            }
        }
        break;
    case JOBA_TRIBESMAN_SITS:
    default:
        break;
    }
    tribesman_rearm_guard_nodes_pal(object);
    if (math_fabs(object->position[2] - previous_z) < 0.005f) object->position[2] = previous_z;
}
