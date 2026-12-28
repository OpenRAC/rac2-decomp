#include "common.h"
#include "moby_classes.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "structs/level_chunks.h"
#include "units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/collision.h"
#include "game/particles.h"
/* func_KR_L11_00426670: the Joba NPC state machine (two switches over the object's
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

extern void SetDeathBits_kr(struct Moby *moby, int flags, int);
extern int moby_anim_passes_kr(struct Moby *moby, float mark);

typedef union { VecQuad word; float v[4]; } Vector;

extern int g_active_rider_count;
extern Moby *g_moby_pool_start_l11;
extern int g_moby_group_count_l11;
extern unsigned short *g_moby_group_lists_l11[];
extern void STUB_printf(const char *, ...);

struct family_27f9_object;
extern LevelChunks g_level_chunks_l11 __attribute__((nosda));
extern LevelPath *g_paths_l11[];
extern char g_str_tribesman_debug[];
extern int joba_rider_update_kr(unsigned char *);
extern int joba_enemy_apply_source_damage(unsigned char *);
extern float MobySpringTurn(struct family_27f9_object *, float, float *, float, float, float);
extern int tribesman_turn_toward_point(char *, char *, float, float, float, float);
extern char *robot_spawn_debris(void *, void *, void *, int, float);
extern int coll_sweep_from_object(void *, void *, float, int, float, float, int, int, int);
extern void tribesman_rearm_guard_nodes(char *);

/* A group's ID list entry names an object; bit 15 only marks the list's last entry. */
static inline int group_entry_id(unsigned short *entry)
{
    return *entry & 0x7fff;
}

/* Returns the moby at the given index in the level's moby table, whose entries are 0x100 bytes
   each. */
static inline char *moby_at(int id)
{
    return &g_moby_pool_start_l11[id];
}

/* Returns a moby's state byte, read as signed so that values from 0x80 up come out negative. */
static inline signed char moby_state(Moby *moby)
{
    return ((signed char)moby->state);
}

/* Returns a moby's class number. */
static inline short moby_class(Moby *moby)
{
    return moby->oclass;
}

/* Returns a moby's pvars, its private data block. */
static inline char *moby_vars(Moby *moby)
{
    return moby->pvars;
}

/* Returns the role word in a tribesman's pvars: 1, 2 or 3 pick its part in the group's idle
   routine, where a 3 looks for a partner with role 1. */
static inline int rider_kind(char *moby)
{
    return (*(int *)((char *)(moby_vars(moby)) + 0x540));
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
} TribesmanVars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
} TribesmanVars2;

typedef struct {
    /* 0x000 */ u8 pad_000[0x27C];
    /* 0x27C */ u8 *unk_27C;
    /* 0x280 */ u8 pad_280[0x48];
    /* 0x2C8 */ s32 unk_2C8;
} TribesmanVars2_;

/* Updates a Joba Tribesman. It follows its paths, turns to face the hero, picks fight or idle animations, reacts to its linked mount and group, and removes itself when its health object says it is done. */
void tribesman_update_l11_kr(Moby *moby)
{
    Vector offset, side, point;
    JobaTribesmanVars *pvars;
    LevelPath *path;
    int start_frame, kind;
    float previous_z, distance, angle, other_distance, pitch, limit;
    int action_flags;

    if (g_level_chunks_l11.current != 0) return;
    if (g_hero.state.current == HERO_STATE_STAND_STILL && moby->behavior != JOBA_TRIBESMAN_WAS_HIT) return;
    previous_z = moby->position[2];
    pvars = moby->pvars;
    if (joba_rider_update_kr(moby) != 0) {
        DeleteMoby(moby);
        return;
    }
    switch (moby->behavior) {
    case 10:
        if (vec_distance_xy((((char *)moby->position)), g_hero.motion.pos) < 6.0f) {
            limit = DEG(90);
            angle = fast_arc_tan(g_hero.moby->position[0] - moby->position[0], g_hero.moby->position[1] - moby->position[1]);
            angle = fast_subtract_rotations(angle, moby->rot[2]);
            if (moby_is_switched_on(moby) != 0) angle = -angle;
            if (angle > limit) angle = limit;
            else if (angle < -limit) angle = -limit;
            pvars->joint4_turn.goal[2] = angle;
        }
        if (g_hero.items[0].item_id != 0x41) moby->behavior = JOBA_TRIBESMAN_IS_CALM;
        break;
    case JOBA_TRIBESMAN_IS_CALM: {
        Moby *linked;

        if (moby_enters_behavior(moby) != 0)
            moby_set_controller_speed_limits(moby, PER_SEC_SQ(5.5f), PER_SEC(2.75f), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        if ((*(short *)&pvars->zone) == 2) {
            if (pvars->escape_path != -1) {
                if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
                moby_set_state(moby, JOBA_TRIBESMAN_FOLLOWS_ESCAPE_PATH, JOBA_TRIBESMAN_FIGHTS);
            }
            if (pvars->linked_moby_3 != -1) {
                linked = &g_moby_pool_start_l11[pvars->linked_moby_3];
                if ((unsigned int)((linked->state) - 5) > 1) {
                    if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
                    moby_set_state(moby, JOBA_TRIBESMAN_RUNS_TO_FLYER, JOBA_TRIBESMAN_FIGHTS);
                    (linked->state) = 6;
                    moby->command = 1;
                    break;
                }
                if (pvars->mood == 1) {
                    if (moby->next_seq != 0x22)
                        anim_start_blended(moby, 0x22, 0, math_random_int_range(7, 20));
                    moby_set_state(moby, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_FIGHTS);
                } else {
                    if (pvars->is_walking_route != 0) {
                        if (moby->next_seq != 0x21) anim_start_blended(moby, 0x21, 0, 10);
                        moby_set_state(moby, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
                    } else {
                        pvars->damage_taken = 1;
                        if (moby->next_seq != 14) anim_start_blended(moby, 14, 0, 5);
                        moby_set_state(moby, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
                    }
                }
            } else {
                if (pvars->mount_index != -1) {
                    if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
                    moby_set_state(moby, JOBA_TRIBESMAN_RUNS_TO_POST, JOBA_TRIBESMAN_FIGHTS);
                } else {
                    if (pvars->mood == 1) {
                        if (moby->next_seq != 0x22)
                            anim_start_blended(moby, 0x22, 0, math_random_int_range(7, 20));
                        moby_set_state(moby, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_FIGHTS);
                    } else {
                        if (pvars->is_walking_route != 0) {
                            if (moby->next_seq != 0x21) anim_start_blended(moby, 0x21, 0, 10);
                            moby_set_state(moby, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
                        } else {
                            pvars->damage_taken = 1;
                            if (moby->next_seq != 14) anim_start_blended(moby, 14, 0, 5);
                            moby_set_state(moby, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
                        }
                    }
                    if (pvars->linked_moby == -1) break;
                    ((int)pvars->mount) = &g_moby_pool_start_l11[pvars->linked_moby];
                    moby_set_controller_speed_limits(moby, PER_SEC_SQ(14), PER_SEC(7), DEG_PER_SEC_SQ(700), DEG_PER_SEC(900));
                    if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
                    moby_set_state(moby, JOBA_TRIBESMAN_RUNS_TO_MOUNT, JOBA_TRIBESMAN_FIGHTS);
                }
            }
            break;
        } else {
            if (pvars->was_hit == 0) break;
            if (pvars->start_path != -1 && pvars->start_path_count == 1) {
                if (moby->next_seq != 0x18)
                    anim_start_blended(moby, 0x18, 0, math_random_int_range(5, 15));
                moby_set_state(moby, JOBA_TRIBESMAN_STARTS_PATH, -1);
            } else if (pvars->start_path != -1 && pvars->start_path_count > 1) {
                if (moby->next_seq != 15)
                    anim_start_blended(moby, 15, 0, math_random_int_range(5, 15));
                moby_set_state(moby, JOBA_TRIBESMAN_FOLLOWS_START_PATH, -1);
                moby_set_controller_speed_limits(moby, PER_SEC_SQ(14), PER_SEC(7), DEG_PER_SEC_SQ(700), DEG_PER_SEC(900));
            } else {
                moby->behavior = JOBA_TRIBESMAN_IS_ALERT;
                if (moby->next_seq != 0x18) anim_start_blended(moby, 0x18, 0, 20);
            }
            if ((unsigned int)((pvars->zone) - 1) < 2) {
                if (pvars->escape_path != -1) {
                    if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
                    moby_set_state(moby, JOBA_TRIBESMAN_FOLLOWS_ESCAPE_PATH, JOBA_TRIBESMAN_FIGHTS);
                } else if (pvars->mount_index != -1) {
                    if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
                    moby_set_state(moby, JOBA_TRIBESMAN_RUNS_TO_POST, JOBA_TRIBESMAN_FIGHTS);
                } else if (pvars->mood == 1) {
                    if (moby->next_seq != 0x22)
                        anim_start_blended(moby, 0x22, 0, math_random_int_range(7, 20));
                    moby_set_state(moby, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_FIGHTS);
                } else if (pvars->is_walking_route != 0) {
                    if (moby->next_seq != 0x21) anim_start_blended(moby, 0x21, 0, 5);
                    moby_set_state(moby, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
                } else {
                    pvars->damage_taken = 1;
                    if (moby->next_seq != 14) anim_start_blended(moby, 14, 0, 10);
                    moby_set_state(moby, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
                }
            }
            pvars->was_hit = 0;
            if (pvars->linked_moby_3 != -1) {
                linked = &g_moby_pool_start_l11[pvars->linked_moby_3];
                if ((unsigned int)((linked->state) - 5) > 1) {
                    if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
                    moby_set_state(moby, JOBA_TRIBESMAN_RUNS_TO_FLYER, JOBA_TRIBESMAN_FIGHTS);
                    (linked->state) = 6;
                    moby->command = 1;
                }
                pvars->was_hit = 1;
            }
            break;
        }
    }
    case JOBA_TRIBESMAN_IS_ALERT: {
        Moby *linked;

        if (moby_enters_behavior(moby) != 0) pvars->effect_size = 6.0f;
        if (pvars->linked_moby_3 != -1) {
            linked = &g_moby_pool_start_l11[pvars->linked_moby_3];
            if ((unsigned int)((linked->state) - 5) > 1) {
                pvars->move.flags &= ~0x10;
                if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
                moby_set_state(moby, JOBA_TRIBESMAN_RUNS_TO_FLYER, JOBA_TRIBESMAN_FIGHTS);
                (linked->state) = 6;
                moby->command = 1;
            }
        }
        if ((unsigned int)((pvars->zone) - 1) > 1) break;
        pvars->move.flags &= ~0x10;
        if (pvars->escape_path != -1) {
            float nearest_distance;
            int node, nearest;

            if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
            nearest_distance = 100.0f;
            moby_set_state(moby, JOBA_TRIBESMAN_FOLLOWS_ESCAPE_PATH, JOBA_TRIBESMAN_FIGHTS);
            node = 0;
            nearest = 0;
            for (; node < (g_paths_l11[pvars->escape_path]->count); ++node) {
                float d = vec_distance_xy((((char *)moby->position)), &g_paths_l11[pvars->escape_path]->points[node].x);
                if (d < nearest_distance) {
                    nearest_distance = d;
                    nearest = node;
                }
            }
            path_set_follower_nodes(moby, g_paths_l11[pvars->escape_path], -1, nearest);
        }
        if (pvars->linked_moby_3 != -1) {
            linked = &g_moby_pool_start_l11[pvars->linked_moby_3];
            if ((unsigned int)((linked->state) - 5) > 1) {
                pvars->move.flags &= ~0x10;
                if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
                moby_set_state(moby, JOBA_TRIBESMAN_RUNS_TO_FLYER, JOBA_TRIBESMAN_FIGHTS);
                (linked->state) = 6;
                moby->command = 1;
                break;
            }
            if (pvars->mood == 1) {
                if (moby->next_seq != 0x19) {
                    start_frame = math_random_int_below(4);
                    anim_start_blended(moby, 0x19, start_frame, math_random_int_range(7, 20));
                }
                moby_set_state(moby, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_FIGHTS);
            } else {
                pvars->damage_taken = 1;
                if (moby->next_seq != 14) anim_start_blended(moby, 14, 0, 40);
                moby_set_state(moby, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
            }
        } else {
            if (pvars->mood == 1) {
                if (moby->next_seq != 0x22) {
                    start_frame = math_random_int_below(4);
                    anim_start_blended(moby, 0x22, start_frame, math_random_int_range(7, 20));
                }
                moby_set_state(moby, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_FIGHTS);
            } else {
                pvars->damage_taken = 1;
                if (moby->next_seq != 14) anim_start_blended(moby, 14, 0, 40);
                moby_set_state(moby, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
            }
        }
        break;
    }
    case JOBA_TRIBESMAN_FIGHTS: {
        Moby *linked;

        if (moby_enters_behavior(moby) != 0)
            moby_set_controller_speed_limits(moby, PER_SEC_SQ(14), PER_SEC(7), PER_SEC_SQ(DEG(780)), DEG_PER_SEC(1020));
        if ((unsigned int)((pvars->zone) - 1) > 1 && moby->state != JOBA_TRIBESMAN_RUNS_TO_FLYER &&
            moby->state != JOBA_TRIBESMAN_ATTACKS && moby->state != JOBA_TRIBESMAN_RUNS_TO_POST && math_random_int_below(4) == 1) {
            moby->anim_speed = 1.0f;
            kind = math_random_int_below(4);
            if (kind == 0) (moby->next_seq != 14 ? anim_start_blended(moby, 14, 0, 10) : (void)0);
            else if (kind == 2) (moby->next_seq != 0x1e ? anim_start_blended(moby, 0x1e, 0, 20) : (void)0);
            else (moby->next_seq != 0x18 ? anim_start_blended(moby, 0x18, 0, 20) : (void)0);
            moby_set_state(moby, JOBA_TRIBESMAN_STANDS, JOBA_TRIBESMAN_IS_ALERT);
            pvars->start_path_count = 0;
            pvars->attack_delay = math_random_int_range(580, 600);
        }
        if (pvars->linked_moby_3 != -1) {
            linked = &g_moby_pool_start_l11[pvars->linked_moby_3];
            if ((unsigned int)((linked->state) - 5) > 1) {
                if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
                moby_set_state(moby, JOBA_TRIBESMAN_RUNS_TO_FLYER, JOBA_TRIBESMAN_FIGHTS);
                (linked->state) = 6;
                moby->command = 1;
            }
        }
        goto check_route;
    }
    case JOBA_TRIBESMAN_SEES_GRIND: {
        Moby *linked;

        if (g_hero.state.current != HERO_STATE_RIDE) {
            if (pvars->linked_moby_3 != -1) {
                linked = &g_moby_pool_start_l11[pvars->linked_moby_3];
                if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
                moby_set_state(moby, JOBA_TRIBESMAN_RUNS_TO_FLYER, JOBA_TRIBESMAN_FIGHTS);
                (linked->state) = 6;
                moby->command = 1;
            } else if (pvars->mood != 0) {
                if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
                moby_set_state(moby, JOBA_TRIBESMAN_CHASES, JOBA_TRIBESMAN_FIGHTS);
            } else {
                if (moby->next_seq != 0x19) anim_start_blended(moby, 0x19, 0, 10);
                moby_set_state(moby, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_FIGHTS);
            }
        }
        break;
    }
    case JOBA_TRIBESMAN_WAS_HIT:
        if (pvars->info.health > 0.0f) {
            moby_step_controller(moby, (((char *)moby->position)),
                          fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]));
        }
        action_flags = moby_update_hit_reaction(moby, &pvars->reaction.fade.timer);
        if ((action_flags & 1) != 0) {
            --g_active_rider_count;
            SetDeathBits_kr(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, 0);
            return;
        }
        if ((action_flags & 2) == 0) break;
        pvars->info.hit_timer = 0;
        if ((unsigned int)((pvars->zone) - 1) < 2) {
            if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
            moby_set_state(moby, JOBA_TRIBESMAN_CHASES, JOBA_TRIBESMAN_FIGHTS);
            if (vec_distance_xy((((char *)moby->position)), g_hero.motion.pos) < 2.5f) {
                angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
                if (FastDiffRots(moby->rot[2], angle) < DEG(35)) {
                    if (moby->next_seq != 0x11) anim_start_blended(moby, 0x11, 9, 4);
                    moby_set_controller_speed_limits(moby, PER_SEC_SQ(14), PER_SEC(7), DEG_PER_SEC(4), PER_SEC(DEG(360)));
                    moby_set_state(moby, JOBA_TRIBESMAN_ATTACKS, JOBA_TRIBESMAN_FIGHTS);
                }
            }
            if (pvars->info.hit_kind == 10) {
                if (moby->next_seq != 0x11) anim_start_blended(moby, 0x11, 9, 4);
                moby_set_controller_speed_limits(moby, PER_SEC_SQ(14), PER_SEC(7), DEG_PER_SEC(4), PER_SEC(DEG(360)));
                moby_set_state(moby, JOBA_TRIBESMAN_ATTACKS, JOBA_TRIBESMAN_FIGHTS);
            }
            if (g_hero.state.current == HERO_STATE_RIDE && pvars->goal_path != -1) {
                if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, math_random_int_range(5, 15));
                moby_set_state(moby, JOBA_TRIBESMAN_FOLLOWS_GOAL_PATH, JOBA_TRIBESMAN_SEES_GRIND);
            }
        } else if (pvars->start_path != -1) {
            pvars->move.flags &= ~0x10;
            if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, math_random_int_range(5, 15));
            moby_set_state(moby, JOBA_TRIBESMAN_FOLLOWS_START_PATH, JOBA_TRIBESMAN_IS_ALERT);
            moby_set_controller_speed_limits(moby, PER_SEC_SQ(14), PER_SEC(7), DEG_PER_SEC_SQ(700), DEG_PER_SEC(900));
        } else {
            if (moby->next_seq != 0x18) anim_start_blended(moby, 0x18, 0, 10);
            moby_set_state(moby, JOBA_TRIBESMAN_STANDS, JOBA_TRIBESMAN_IS_ALERT);
            pvars->attack_delay = math_random_int_range(580, 600);
        }
        break;
    case JOBA_TRIBESMAN_WARNS:
        if (moby_enters_behavior(moby) != 0)
            moby_set_controller_speed_limits(moby, PER_SEC_SQ(14), PER_SEC(7), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        if (pvars->mood == 1) {
            if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
            moby_set_state(moby, JOBA_TRIBESMAN_CHASES, JOBA_TRIBESMAN_FIGHTS);
        }
        if ((unsigned int)((pvars->zone) - 1) > 1) {
            if (moby->next_seq != 0x1a) anim_start_blended(moby, 0x1a, 0, 30);
            moby_set_state(moby, JOBA_TRIBESMAN_STANDS, JOBA_TRIBESMAN_IS_ALERT);
            pvars->attack_delay = math_random_int_range(580, 600);
            pvars->start_path_count = 0;
        }
    check_route:
        if (g_hero.state.current == HERO_STATE_RIDE && pvars->goal_path != -1) {
            if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, math_random_int_range(5, 15));
            moby_set_state(moby, JOBA_TRIBESMAN_TURNS_TO_PLAYER, JOBA_TRIBESMAN_SEES_GRIND);
            moby_set_controller_speed_limits(moby, PER_SEC_SQ(14), PER_SEC(7), DEG_PER_SEC_SQ(700), DEG_PER_SEC(900));
        }
        break;
    case JOBA_TRIBESMAN_RIDES: {
        Moby *linked;

        if (((char *)pvars->child_278) != 0) moby_copy_joint_transform_to_object(moby, ((char *)pvars->child_278), 1, 0);
        linked = pvars->mount;
        (*(VecQuad *)moby->position) = (*(VecQuad *)linked->position);
        (*(VecQuad *)moby->rot) = (*(VecQuad *)linked->rot);
        {
            Moby *carrier = ((char *)pvars->child_280);
            (*(VecQuad *)carrier->position) = (*(VecQuad *)moby->position);
            (*(VecQuad *)carrier->rot) = (*(VecQuad *)moby->rot);
            (*(VecQuad *)carrier->position) = (*(VecQuad *)moby->position);
            (carrier->position[2]) += 0.65f;
        }
        if (pvars->can_attack == 0 || pvars->mount == 0 ||
            (pvars->mount->state) == 0xfe || (pvars->mount->state) == 0xfd) {
            part_spawn_explosion_with_sparks(moby, pvars->child_278->position, -1, 0.5f, 3.0f);
            DeleteMoby(((char *)pvars->child_278));
            ((char *)pvars->child_278) = 0;
            DeleteMoby(((char *)pvars->child_280));
            (((BarlowTribesmanVars *)pvars->mount->pvars)->can_attack) = 0;
            moby_set_state(moby, JOBA_TRIBESMAN_JUMPS_OFF, JOBA_TRIBESMAN_FALLS_OFF);
        } else {
            if (joba_enemy_apply_source_damage(moby) == 0) break;
            part_spawn_explosion_with_sparks(moby, pvars->child_278->position, -1, 0.5f, 3.0f);
            DeleteMoby(((char *)pvars->child_278));
            ((char *)pvars->child_278) = 0;
            DeleteMoby(((char *)pvars->child_280));
            (((BarlowTribesmanVars *)pvars->mount->pvars)->can_attack) = 0;
            if (moby->next_seq != 9) anim_start_blended(moby, 9, 0, 0);
            moby_set_state(moby, JOBA_TRIBESMAN_IS_THROWN_OFF, JOBA_TRIBESMAN_FALLS_OFF);
        }
        break;
    }
    case JOBA_TRIBESMAN_FALLS_OFF:
        if (moby_enters_behavior(moby) != 0 && ((char *)pvars->child_29C) == 0) {
            ((char *)pvars->child_29C) = CreateMoby(MOBY_CLASS_TRIBESMAN_HELD_OBJECT);
            if (((char *)pvars->child_29C) != 0) {
                pvars->child_29C->update_dist = moby->update_dist;
                pvars->child_29C->draw_dist = ((unsigned short)moby->draw_dist);
                pvars->child_29C->in_view = 1;
                ((Moby *)pvars->child_29C)->light = moby->light;
                refresh_moby_spatial_bounds(((char *)pvars->child_29C));
                pvars->child_29C->collision = 0;
                moby_copy_joint_transform_to_object(moby, ((char *)pvars->child_29C), 3, 0);
                pvars->damage_taken = 1;
                moby->rot[0] = 0.0f;
                moby->rot[1] = 0.0f;
                euler_rotation_basis(moby->rot_rows, moby->rot);
            } else {
                DeleteMoby(moby);
                return;
            }
        }
        break;
    case JOBA_TRIBESMAN_IS_FLYING: {
        JobaTribesmanVars *other_pvars;
        Moby *linked;

        linked = &g_moby_pool_start_l11[pvars->linked_moby_3];
        pvars->damage_taken = 0;
        other_pvars = ((char *)linked->pvars);
        if ((linked->next_seq) == 1) {
            (linked->anim_speed) = 0.65f;
            moby->anim_speed = 0.65f;
            if (pvars->has_left != 0) {
                (linked->anim_speed) = 0.35f;
                moby->anim_speed = 0.35f;
            }
        } else { (linked->anim_speed) = 1.0f; moby->anim_speed = 1.0f; }
        if (moby->state != JOBA_TRIBESMAN_FLIES) {
            moby_step_controller(moby, (((char *)moby->position)), fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]));
            distance = vec_distance_xy((((char *)moby->position)), g_hero.motion.near_ground_point);
            pitch = fast_arc_tan(distance, g_hero.motion.near_ground_point[2] - moby->position[2]);
            if (pitch < -DEG(30)) pitch = -DEG(30);
            else if (pitch > DEG(30)) pitch = DEG(30);
            other_pvars->reaction.top_anim_time = -pitch;
            joint_turn_update(linked, &other_pvars->reaction.state, 2, 0.03f, 0.3f);
        }
        moby->position[0] = (linked->position[0]);
        moby->position[1] = (linked->position[1]);
        moby->position[2] = (linked->position[2]) + 1.5f;
        euler_rotation_basis(linked->rot_rows[0], moby->rot);
        if ((unsigned int)((pvars->zone) - 1) > 1 && moby->state != JOBA_TRIBESMAN_RISES && moby->state != JOBA_TRIBESMAN_FLIES) {
            if (moby->next_seq != 0x1f) anim_start_blended(moby, 0x1f, 0, 10);
            anim_start_blended(linked, 0, 0, 10);
            moby_set_state(moby, JOBA_TRIBESMAN_FLIES, -1);
        }
        if (moby->state == JOBA_TRIBESMAN_FLIES && (*(short *)&pvars->zone) == 2) {
            moby_set_controller_speed_limits(moby, PER_SEC_SQ(14), PER_SEC(7), DEG_PER_SEC(4), PER_SEC(DEG(360)));
            if (moby->next_seq != 0x20) anim_start_blended(moby, 0x20, 0, 10);
            moby_set_state(moby, JOBA_TRIBESMAN_HOVERS, -1);
            anim_start_blended(linked, 1, 0, 10);
        }
        break;
    }
    case 9:
        distance = coll_probe_ground_height_below((((char *)moby->position)), 0, 0.5f);
        math_spring_float_to_goal(&moby->position[2], (float *)(&pvars->mount_velocity), distance,
                     PER_SEC_SQ(2), PER_SEC_SQ(1), 0.31333333f);
        break;
    default:
        break;
    }
    switch (moby->state) {
    case JOBA_TRIBESMAN_JUMPS_OFF:
    case JOBA_TRIBESMAN_IS_THROWN_OFF: {
        float range;

        if ((moby->anim_flags & MOBY_ANIM_ENDED) != 0) {
            moby->flags |= MOBY_IS_TARGET | MOBY_TAKES_HITS;
            ((int)moby->collision) = moby->pclass->collision;
            moby_set_state(moby, JOBA_TRIBESMAN_STANDS, JOBA_TRIBESMAN_IS_ALERT);
            if (pvars->attack_delay < 300) pvars->attack_delay = math_random_int_range(480, 600);
            if (moby->next_seq != 13) anim_start_blended(moby, 13, 0, 10);
            if (pvars->info.health <= 0.0f) pvars->info.health = 0.1f;
        }
        range = moby_get_anim_value(moby);
        if (range >= 10.0f) moby->position[2] = coll_probe_ground_height_below((((char *)moby->position)), 0, 0.5f);
        if (range >= 1.5f && range <= 17.0f) {
            offset.v[0] = FastCos(moby->rot[2] + DEG(180)) * 0.15f;
            offset.v[1] = FastSin(moby->rot[2] + DEG(180)) * 0.15f;
            offset.v[2] = 0.0f;
            side.v[0] = FastCos(moby->rot[2] + DEG(90)) * 0.05f;
            side.v[1] = FastSin(moby->rot[2] + DEG(90)) * 0.05f;
            side.v[2] = 0.0f;
            point.word = (*(VecQuad *)moby->position);
            FastVecAdd(&point, (((char *)moby->position)), &side);
            FastVecAdd(&point, (((char *)moby->position)), &offset);
            moby_move_over_ground(moby, (((char *)moby->position)), &point, 0.5f, 0.55f, 0.5f, DEG(30), 0);
        }
        break;
    }
    case JOBA_TRIBESMAN_TALKS: {
        Moby *target = ((char *)pvars->target);

        if (target == 0) break;
        if (pvars->seat == 3 && moby->behavior != 10) {
            limit = DEG(90);
            angle = fast_arc_tan(target->position[0] - moby->position[0], target->position[1] - moby->position[1]);
            angle = fast_subtract_rotations(angle, moby->rot[2]);
            if (moby_is_switched_on(moby) != 0) angle = -angle;
            if (angle > limit) angle = limit;
            else if (angle < -limit) angle = -limit;
            pvars->joint4_turn.goal[2] = angle;
        }
    }
        if (pvars->seat == 1 && moby->seq == 0x1c && math_random_int_below(200) == 1) {
            if (moby->next_seq != 0x1b) anim_start_blended(moby, 0x1b, 0, 30);
            if (math_random_int_below(3) == 1) (moby->next_seq != 0x1a ? anim_start_blended(moby, 0x1a, 0, 30) : (void)0);
        }
        if ((unsigned int)((moby->seq) - 0x1a) < 2 && (moby->anim_flags & MOBY_ANIM_ENDED) != 0) {
            if (moby->next_seq != 0x1d) anim_start_blended(moby, 0x1d, 0, 30);
            if (pvars->target->oclass == MOBY_CLASS_JOBA_TRIBESMAN) {
                (((BarlowTribesmanVars *)pvars->target->pvars)->collision) = 1;
                pvars->seat = 2;
            }
        }
        if (moby->seq == 0x1d && (moby->anim_flags & MOBY_ANIM_ENDED) != 0) {
            if (moby->next_seq != 0x1e) anim_start_blended(moby, 0x1e, 0, 30);
            if (pvars->seat == 1) (moby->next_seq != 0x1c ? anim_start_blended(moby, 0x1c, 0, 30) : (void)0);
            if (pvars->seat == 3) {
                unsigned short *ids;
                Moby *linked;

                ids = g_moby_group_lists_l11[moby->group];
                for (;;) {
                    linked = moby_at(group_entry_id(ids));
                    if (moby_state(linked) >= 0 && moby_class(linked) == MOBY_CLASS_JOBA_TRIBESMAN &&
                        rider_kind(linked) == 1)
                        break;
                    if (*(short *)ids++ < 0) goto partner_done;
                }
                ((char *)pvars->target) = linked;
            partner_done:;
            }
        }
        if (pvars->seat == 1 && moby->seq == 0x1e) (moby->next_seq != 0x1d ? anim_start_blended(moby, 0x1d, 0, 20) : (void)0);
        if (pvars->seat == 3 && pvars->target->seq == 0x1d) (moby->next_seq != 0x1d ? anim_start_blended(moby, 0x1d, 0, 35) : (void)0);
        break;
    case JOBA_TRIBESMAN_STARTS_PATH:
        pvars->damage_taken = 1;
        if ((moby->anim_flags & MOBY_ANIM_ENDED) != 0) {
            moby_set_state(moby, JOBA_TRIBESMAN_FOLLOWS_START_PATH, -1);
            if (moby->next_seq != 0x10) anim_start_blended(moby, 0x10, 0, 30);
            pvars->damage_taken = 0;
        }
        break;
    case JOBA_TRIBESMAN_FOLLOWS_START_PATH:
        if (path_follow_nodes(moby, g_paths_l11[pvars->start_path]) == 0) break;
        moby_set_state(moby, JOBA_TRIBESMAN_ENDS_PATH, -1);
        if (moby->next_seq != 0x18) anim_start_blended(moby, 0x18, 0, 20);
        if (moby->behavior == JOBA_TRIBESMAN_IS_ALERT && pvars->exit_path != -1) moby_set_state(moby, JOBA_TRIBESMAN_PAUSES_ON_EXIT_PATH, -1);
        break;
    case JOBA_TRIBESMAN_FOLLOWS_GOAL_PATH:
        if (path_follow_nodes(moby, g_paths_l11[pvars->goal_path]) != 0) {
            moby_set_state(moby, JOBA_TRIBESMAN_ENDS_PATH, -1);
            if (moby->next_seq != 0x18) anim_start_blended(moby, 0x18, 0, 20);
        }
        break;
    case JOBA_TRIBESMAN_TURNS_TO_PLAYER:
        moby_turn_toward_target_l01(moby, g_paths_l11[pvars->goal_path]->points);
        if (vec_distance_xy((((char *)moby->position)), g_paths_l11[pvars->goal_path]->points) < 0.5f) {
            if (moby->next_seq != 0x25) anim_start_blended(moby, 0x25, 0, 10);
            moby_set_state(moby, JOBA_TRIBESMAN_GESTURES, -1);
        }
        if (pvars->is_leaving != 0) {
            if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, math_random_int_range(5, 15));
            moby_set_state(moby, JOBA_TRIBESMAN_FOLLOWS_GOAL_PATH, JOBA_TRIBESMAN_SEES_GRIND);
        }
        break;
    case JOBA_TRIBESMAN_GESTURES:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) != 0) {
            if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, math_random_int_range(5, 15));
            moby_set_state(moby, JOBA_TRIBESMAN_FOLLOWS_GOAL_PATH, JOBA_TRIBESMAN_SEES_GRIND);
            pvars->is_leaving = 1;
        }
        break;
    case JOBA_TRIBESMAN_ENDS_PATH:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) != 0) {
            moby_set_controller_speed_limits(moby, PER_SEC_SQ(5.5f), PER_SEC(2.75f), DEG_PER_SEC(4), PER_SEC(DEG(360)));
            if (moby_count_group_not_in_state(moby->group, -1) > 1) {
                ((char *)pvars->target) = (char *)moby_find_linked_object(moby);
                moby_set_state(moby, JOBA_TRIBESMAN_TURNS_TO_GROUP, -1);
                if (moby->next_seq != 0x1c) anim_start_blended(moby, 0x1c, 0, 30);
                pvars->seat = 1;
                if (pvars->target->seq == 0x1c) {
                    if (moby->next_seq != 0x1e) anim_start_blended(moby, 0x1e, 0, 30);
                    pvars->seat = 2;
                }
            }
        }
        break;
    case JOBA_TRIBESMAN_TURNS_TO_GROUP:
        moby_step_controller(moby, (((char *)moby->position)),
                      fast_arc_tan(pvars->target->position[0] - moby->position[0], pvars->target->position[1] - moby->position[1]));
        angle = fast_arc_tan(pvars->target->position[0] - moby->position[0], pvars->target->position[1] - moby->position[1]);
        if (FastDiffRots(moby->rot[2], angle) < DEG(5)) moby_set_state(moby, JOBA_TRIBESMAN_TALKS, -1);
        break;
    case JOBA_TRIBESMAN_FOLLOWS_ENTER_PATH:
        moby_set_controller_speed_limits(moby, PER_SEC_SQ(5.5f), PER_SEC(2.75f), PER_SEC_SQ(DEG(780)), DEG_PER_SEC(1020));
        if (path_follow_nodes(moby, g_paths_l11[pvars->enter_path]) != 0) {
            moby_set_state(moby, JOBA_TRIBESMAN_PAUSES, -1);
            if (moby->next_seq != 13) anim_start_blended(moby, 13, 0, 20);
        }
        break;
    case JOBA_TRIBESMAN_FOLLOWS_ENTER_PATH_ALERT: {
        float turn_scale = 1.0f;
        float turned;

        moby_set_controller_speed_limits(moby, PER_SEC_SQ(5.5f), PER_SEC(2.75f), PER_SEC_SQ(DEG(1560)), DEG_PER_SEC(2040));
        if (path_follow_nodes(moby, g_paths_l11[pvars->enter_path]) != 0) {
            path = g_paths_l11[pvars->enter_path];
            distance = vec_distance_xy((((char *)moby->position)), path->points);
            other_distance = vec_distance_xy((((char *)moby->position)), (char *)((u8 *)path + ((path->count)) * 16));
            if (other_distance < distance) path_set_follower_nodes(moby, g_paths_l11[pvars->enter_path], 0, (path->count) - 1);
            else path_set_follower_nodes(moby, g_paths_l11[pvars->enter_path], (path->count) - 1, 0);
            if (math_random_int_below(5) == 1) {
                if (moby->next_seq != 0x19) anim_start_blended(moby, 0x19, 0, 15);
                moby_set_state(moby, JOBA_TRIBESMAN_PAUSES_ALERT, -1);
            }
        }
        limit = DEG(90);
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
        angle = fast_subtract_rotations(angle, moby->rot[2]);
        if (moby_is_switched_on(moby) != 0) angle = FastAddRotations(angle, DEG(180));
        if (angle > limit) angle = limit;
        else if (angle < -limit) angle = -limit;
        turned = FastAddRotations(angle * turn_scale, pvars->joint4_turn.goal[2]);
        pvars->joint4_turn.goal[2] = turned;
        if (turned > limit) pvars->joint4_turn.goal[2] = limit;
        else if (turned < -limit) pvars->joint4_turn.goal[2] = -limit;
        break;
    }
    case JOBA_TRIBESMAN_PAUSES_ALERT:
        moby_step_controller(moby, (((char *)moby->position)), fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]));
        if ((moby->anim_flags & MOBY_ANIM_ENDED) != 0) {
            moby_set_state(moby, JOBA_TRIBESMAN_FOLLOWS_ENTER_PATH_ALERT, -1);
            if (moby->next_seq != 0x10) anim_start_blended(moby, 0x10, 0, 20);
        }
        break;
    case JOBA_TRIBESMAN_PAUSES:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) != 0) {
            path = g_paths_l11[pvars->enter_path];
            distance = vec_distance_xy((((char *)moby->position)), path->points);
            other_distance = vec_distance_xy((((char *)moby->position)), (char *)((u8 *)path + ((path->count)) * 16));
            if (other_distance < distance) path_set_follower_nodes(moby, g_paths_l11[pvars->enter_path], 0, (path->count) - 1);
            else path_set_follower_nodes(moby, g_paths_l11[pvars->enter_path], (path->count) - 1, 0);
            moby_set_state(moby, JOBA_TRIBESMAN_FOLLOWS_ENTER_PATH, -1);
            if (moby->next_seq != 0x10) anim_start_blended(moby, 0x10, 0, 20);
        }
        break;
    case JOBA_TRIBESMAN_STANDS:
        moby_turn_toward_position(moby, g_hero.moby, &pvars->brake,
                     0.001f, 0.01f, 0.1f);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) != 0) {
            if (moby->next_seq != 0x17) anim_start_blended(moby, 0x17, 0, 20);
            moby_set_state(moby, JOBA_TRIBESMAN_WANDERS, -1);
            pvars->move.flags |= 0x10;
            if (pvars->exit_path != -1) (*(VecQuad *)pvars->goal) = (*(VecQuad *)g_paths_l11[pvars->exit_path]->points);
        }
        break;
    case JOBA_TRIBESMAN_WANDERS:
        pvars->damage_taken = 1;
        moby_turn_toward_position(moby, g_hero.moby, &pvars->brake,
                     0.001f, 0.01f, 0.1f);
        moby_set_controller_speed_limits(moby, PER_SEC_SQ(2), PER_SEC(1), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        moby_turn_toward_target_l01(moby, pvars->goal);
        if (vec_distance_xy((((char *)moby->position)), pvars->goal) < 2.0f) {
            pvars->move.flags &= ~0x10;
            moby_set_state(moby, JOBA_TRIBESMAN_ENDS_WANDER, -1);
            if (moby->next_seq != 0x18) anim_start_blended(moby, 0x18, 0, 20);
            if (pvars->exit_path != -1) moby_set_state(moby, JOBA_TRIBESMAN_PAUSES_ON_EXIT_PATH, -1);
        }
        break;
    case JOBA_TRIBESMAN_FOLLOWS_EXIT_PATH:
        moby_set_controller_speed_limits(moby, PER_SEC_SQ(5.5f), PER_SEC(2.75f), PER_SEC_SQ(DEG(780)), DEG_PER_SEC(1020));
        if (path_follow_nodes(moby, g_paths_l11[pvars->exit_path]) != 0) {
            moby_set_state(moby, JOBA_TRIBESMAN_PAUSES_ON_EXIT_PATH, -1);
            if (moby->next_seq != 0x18) anim_start_blended(moby, 0x18, 0, 20);
        }
        break;
    case JOBA_TRIBESMAN_PAUSES_ON_EXIT_PATH:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) != 0) {
            path = g_paths_l11[pvars->exit_path];
            distance = vec_distance_xy((((char *)moby->position)), path->points);
            other_distance = vec_distance_xy((((char *)moby->position)), (char *)((u8 *)path + ((path->count)) * 16));
            if (other_distance < distance) path_set_follower_nodes(moby, g_paths_l11[pvars->exit_path], 0, (path->count) - 1);
            else path_set_follower_nodes(moby, g_paths_l11[pvars->exit_path], (path->count) - 1, 0);
            moby_set_state(moby, JOBA_TRIBESMAN_FOLLOWS_EXIT_PATH, -1);
            if (moby->next_seq != 0x10) anim_start_blended(moby, 0x10, 0, 20);
        }
        break;
    case JOBA_TRIBESMAN_CHASES: {
        JobaTribesmanVars *other_pvars;

        if (vec_distance_xy((((char *)moby->position)), g_hero.motion.pos) < 3.5f && pvars->info.health > 1.0f) {
            pvars->damage_taken = 1;
            moby_set_controller_speed_limits(moby, PER_SEC_SQ(2), PER_SEC(1), DEG_PER_SEC(4), PER_SEC(DEG(360)));
            moby_set_state(moby, JOBA_TRIBESMAN_CHARGES, -1);
            if (moby->next_seq != 0x17) anim_start_blended(moby, 0x17, 0, 10);
            break;
        }
        if (vec_distance_xy((((char *)moby->position)), g_hero.motion.pos) < 2.5f) {
            angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
            if (FastDiffRots(moby->rot[2], angle) < DEG(20)) {
                if (moby->next_seq != 0x11) anim_start_blended(moby, 0x11, 0, 10);
                moby_set_controller_speed_limits(moby, PER_SEC_SQ(14), PER_SEC(7), DEG_PER_SEC(4), PER_SEC(DEG(360)));
                moby_set_state(moby, JOBA_TRIBESMAN_ATTACKS, JOBA_TRIBESMAN_FIGHTS);
                break;
            }
        }
        if (vec_distance_xy((((char *)moby->position)), g_hero.motion.pos) < 2.5f) {
            moby_step_controller(moby, (((char *)moby->position)), fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]));
            break;
        }
        if (pvars->has_route == 0) {
            moby_turn_toward_target_and_step(moby, g_hero.motion.pos, pvars->angle_298);
        } else if (tribesman_turn_toward_point(moby, (char *)(Vector *)g_hero.motion.pos, moby->rot[2], 7.0f, 0.25f, pvars->angle_298) != 0 &&
                   moby->group <= g_moby_group_count_l11 && moby_count_group_not_in_state(moby->group, -1) > 1) {
            unsigned short *ids;
            unsigned int id;

            ids = g_moby_group_lists_l11[moby->group];
            do {
                Moby *partner;

                id = *ids;
                partner = &g_moby_pool_start_l11[id & 0x7fff];
                other_pvars = partner->pvars;
                if (other_pvars->mood == 0) {
                    distance = vec_distance_xy(partner->position, g_hero.motion.pos);
                    other_distance = vec_distance_xy((((char *)moby->position)), g_hero.motion.pos);
                    if (distance < other_distance && other_pvars->info.health > 0.0f) {
                        other_pvars->mood = 1;
                        pvars->mood = 0;
                        if (moby->next_seq != 14) anim_start_blended(moby, 14, 0, 10);
                        moby_set_state(moby, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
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

        linked = &g_moby_pool_start_l11[pvars->linked_moby_3];
        other_pvars = ((char *)linked->pvars);
        if ((linked->state) != 5) {
            vec_spring_to_target(linked->rot, moby->rot, &pvars->mount_velocity, DEG_PER_SEC(4), DEG_PER_SEC(8), PER_SEC(DEG(360)));
            euler_rotation_basis(linked->rot_rows[0], linked->rot);
            (linked->position[2]) += (((*(float *)((char *)other_pvars + 0x5c)) - 1.2f) - (linked->position[2])) * 0.11f;
        }
        moby_turn_toward_target_l01(moby, linked->position);
        if (vec_distance_xy((((char *)moby->position)), linked->position) < 1.5f && (linked->state) != 5) {
            (linked->state) = 6;
            moby->position[0] = (linked->position[0]);
            moby->position[1] = (linked->position[1]);
            moby->position[2] = (linked->position[2]) + 1.5f;
            pvars->ride_height = (linked->position[2]) + 0.75f;
            if (moby->next_seq != 0x1f) anim_start_blended(moby, 0x1f, 0, 25);
            moby_set_state(moby, JOBA_TRIBESMAN_RISES, JOBA_TRIBESMAN_IS_FLYING);
            pvars->is_mounted = 0;
            moby->command = 1;
        }
        break;
    }
    case JOBA_TRIBESMAN_RUNS_TO_POST: {
        Moby *linked;

        linked = &g_moby_pool_start_l11[pvars->mount_index];
        moby_turn_toward_target_l01(moby, linked->position);
        if (vec_distance_xy((((char *)moby->position)), linked->position) < 0.25f) {
            if (vec_distance_xy((((char *)moby->position)), g_hero.motion.pos) < 8.0f) {
                pvars->damage_taken = 1;
                if (moby->next_seq != 0x15) anim_start_blended(moby, 0x15, 0, 10);
                moby_set_state(moby, JOBA_TRIBESMAN_WATCHES, -1);
            } else {
                pvars->damage_taken = 1;
                if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
                moby_set_state(moby, JOBA_TRIBESMAN_COMES_CLOSER, JOBA_TRIBESMAN_WARNS);
            }
            if (pvars->mood != 0) {
                if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
                moby_set_state(moby, JOBA_TRIBESMAN_CHASES, JOBA_TRIBESMAN_FIGHTS);
            }
            moby_switch(linked, 5);
        }
        break;
    }
    case JOBA_TRIBESMAN_RISES: {
        Moby *linked;

        linked = &g_moby_pool_start_l11[pvars->linked_moby_3];
        math_spring_float_to_goal(&linked->position[2], (float *)(&pvars->mount_velocity), pvars->ride_height,
                     PER_SEC_SQ(1), PER_SEC_SQ(6), PER_SEC(2));
        moby->position[2] = (linked->position[2]) + 1.5f;
        if (math_fabs((linked->position[2]) - pvars->ride_height) < 0.1f) {
            if (moby->next_seq != 0x20) anim_start_blended(moby, 0x20, 0, 5);
            moby_set_state(moby, JOBA_TRIBESMAN_HOVERS, -1);
            if ((linked->next_seq) != 1) anim_start_blended(linked, 1, 0, 5);
        }
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
        if (FastDiffRots(moby->rot[2], angle) < DEG_PER_SEC(900) && (linked->next_seq) != 1) {
            anim_start_blended(linked, 1, 0, 5);
            if (moby->next_seq != 0x20) anim_start_blended(moby, 0x20, 0, 5);
            break;
        }
        if ((linked->seq) != 1) break;
        if (moby_anim_passes_kr(linked, 6.0f) != 0 || moby_anim_passes_kr(linked, 12.0f) != 0 || moby_anim_passes_kr(linked, 0.0f) != 0) {
            moby_transform_joint_to_world(linked, 1, &offset);
            FastVecSub(&side, g_hero.motion.near_ground_point, &offset);
            vec_scale_to_length(&side, &side, 0.5f);
            robot_spawn_debris(linked, &side, &offset, 0, (float)pvars->info.attack_damage[1]);
            break;
        } else if (moby_anim_passes_kr(linked, 3.0f) != 0 || moby_anim_passes_kr(linked, 9.0f) != 0 || moby_anim_passes_kr(linked, 15.0f) != 0) {
            moby_transform_joint_to_world(linked, 0, &offset);
            FastVecSub(&side, g_hero.motion.near_ground_point, &offset);
            vec_scale_to_length(&side, &side, 0.5f);
            robot_spawn_debris(linked, &side, &offset, 0, (float)pvars->info.attack_damage[1]);
            break;
        }
        break;
    }
    case JOBA_TRIBESMAN_HOVERS: {
        Moby *linked;

        linked = &g_moby_pool_start_l11[pvars->linked_moby_3];
        if (moby_anim_passes_kr(linked, 6.0f) != 0 || moby_anim_passes_kr(linked, 12.0f) != 0 || moby_anim_passes_kr(linked, 0.0f) != 0) {
            moby_transform_joint_to_world(linked, 1, &offset);
            FastVecSub(&side, g_hero.motion.near_ground_point, &offset);
            vec_scale_to_length(&side, &side, 0.5f);
            robot_spawn_debris(linked, &side, &offset, 0, (float)pvars->info.attack_damage[1]);
            break;
        } else if (moby_anim_passes_kr(linked, 3.0f) != 0 || moby_anim_passes_kr(linked, 9.0f) != 0 || moby_anim_passes_kr(linked, 15.0f) != 0) {
            moby_transform_joint_to_world(linked, 0, &offset);
            FastVecSub(&side, g_hero.motion.near_ground_point, &offset);
            vec_scale_to_length(&side, &side, 0.5f);
            robot_spawn_debris(linked, &side, &offset, 0, (float)pvars->info.attack_damage[1]);
            break;
        }
        break;
    }
    case JOBA_TRIBESMAN_FLIES: {
        TribesmanVars *node;
    TribesmanVars2 *next;
        Moby *mount;

        if (pvars->route_path == -1) break;
        moby_set_controller_speed_limits(moby, PER_SEC_SQ(14), PER_SEC(7), DEG_PER_SEC_SQ(400), PER_SEC(DEG(20)));
        node = (char *)((u8 *)g_paths_l11[pvars->route_path] + (pvars->route_point) * 16);
        mount = &g_moby_pool_start_l11[pvars->linked_moby_3];
        moby_step_controller(moby, (((char *)moby->position)), fast_arc_tan((node->unk_10) - moby->position[0], (node->unk_14) - moby->position[1]));
        moby->position[0] = mount->position[0];
        moby->position[1] = mount->position[1];
        moby->position[2] = mount->position[2] + 1.5f;
        euler_rotation_basis(mount->rot_rows, moby->rot);
        next = (char *)((u8 *)g_paths_l11[pvars->route_path] + (pvars->route_point) * 16);
        angle = fast_arc_tan((next->unk_10) - moby->position[0], (next->unk_14) - moby->position[1]);
        if (FastDiffRots(moby->rot[2], angle) <= DEG(5)) {
            ++pvars->route_point;
            if (pvars->route_point > 1) pvars->route_point = 0;
            if (moby->seq == 0x20 && moby->state_time > 120) {
                if (moby->next_seq != 0x1f) anim_start_blended(moby, 0x1f, 0, 10);
                anim_start_blended(mount, 0, 0, 10);
            }
        }
        if (pvars->is_mounted != 0) {
            STUB_printf(g_str_tribesman_debug);
            if (moby->next_seq != 0x20) anim_start_blended(moby, 0x20, 0, 5);
            anim_start_blended(mount, 1, 0, 5);
            pvars->is_mounted = 0;
            moby->state_time = 0;
        }
        if (moby->seq != 0x20) break;
        if (moby_anim_passes_kr(mount, 6.0f) != 0 || moby_anim_passes_kr(mount, 12.0f) != 0 || moby_anim_passes_kr(mount, 0.0f) != 0) {
            moby_transform_joint_to_world(mount, 1, &offset);
            vec_build_spherical_offset(side.v, 0.5f, moby->rot[2],
                          fast_arc_tan(vec_distance_xy(&offset, g_hero.motion.near_ground_point), g_hero.motion.near_ground_point[2] - offset.v[2]));
            robot_spawn_debris(mount, &side, &offset, 0, (float)pvars->info.attack_damage[1]);
        } else if (moby_anim_passes_kr(mount, 3.0f) != 0 || moby_anim_passes_kr(mount, 9.0f) != 0 || moby_anim_passes_kr(mount, 15.0f) != 0) {
            moby_transform_joint_to_world(mount, 0, &offset);
            vec_build_spherical_offset(side.v, 0.5f, moby->rot[2],
                          fast_arc_tan(vec_distance_xy(&offset, g_hero.motion.near_ground_point), g_hero.motion.near_ground_point[2] - offset.v[2]));
            robot_spawn_debris(mount, &side, &offset, 0, (float)pvars->info.attack_damage[1]);
        }
        break;
    }
    case JOBA_TRIBESMAN_TAUNTS:
        pvars->damage_taken = 0;
        moby_step_controller(moby, (((char *)moby->position)), fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]));
        if ((moby->anim_flags & MOBY_ANIM_ENDED) == 0 && pvars->is_jumping == 0 && moby->seq != 15) break;
        if (vec_distance_xy((((char *)moby->position)), g_hero.motion.pos) < 8.0f) {
            pvars->damage_taken = 1;
            if (moby->next_seq != 0x15) anim_start_blended(moby, 0x15, 0, 10);
            moby_set_state(moby, JOBA_TRIBESMAN_WATCHES, -1);
        } else {
            pvars->damage_taken = 1;
            if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
            moby_set_state(moby, JOBA_TRIBESMAN_COMES_CLOSER, JOBA_TRIBESMAN_WARNS);
        }
        if (pvars->mood != 0) {
            if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
            moby_set_state(moby, JOBA_TRIBESMAN_CHASES, JOBA_TRIBESMAN_FIGHTS);
        }
        break;
    case JOBA_TRIBESMAN_RUNS_TO_MOUNT:
        moby_turn_toward_target_l01(moby, pvars->mount->position);
        if (vec_distance_xy((((char *)moby->position)), pvars->mount->position) < 2.1f) {
            if (moby->next_seq != 0) anim_start_blended(moby, 0, 0, 20);
            moby_set_state(moby, JOBA_TRIBESMAN_CLIMBS_ON_MOUNT, -1);
        }
        break;
    case JOBA_TRIBESMAN_CLIMBS_ON_MOUNT:
        MobySpringTurn(moby, (pvars->mount->rot[2]), &pvars->brake, 0.003f, 0.03f, PER_SEC(DEG(360)));
        FastVecSub(&offset, pvars->mount->position, (((char *)moby->position)));
        vec_scale_to_length(&offset, &offset, PER_SEC(6));
        FastVecAdd((((char *)moby->position)), (((char *)moby->position)), &offset);
        if (vec_distance_xy((((char *)moby->position)), pvars->mount->position) < 0.05f) {
            moby_set_state(moby, JOBA_TRIBESMAN_SITS, JOBA_TRIBESMAN_RIDES);
            {
                Moby *dock = pvars->mount;

                (*(VecQuad *)moby->position) = (*(VecQuad *)dock->position);
                (*(VecQuad *)moby->rot) = (*(VecQuad *)dock->rot);
            }
            ((int)moby->collision) = 0;
            moby->flags &= ~(MOBY_IS_TARGET | MOBY_TAKES_HITS);
            {
                TribesmanVars2_ *dock_state = (pvars->mount->pvars);

                (dock_state->unk_27C) = moby;
                (dock_state->unk_2C8) = 0;
            }
            ((char *)pvars->child_280) = CreateMoby(MOBY_CLASS_TRIBESMAN_RIDER_OBJECT);
            if (((char *)pvars->child_280) != 0) {
                pvars->child_280->update_dist = moby->update_dist;
                pvars->child_280->in_view = 0;
                refresh_moby_spatial_bounds(((char *)pvars->child_280));
                {
                    Moby *carrier = ((char *)pvars->child_280);

                    (*(VecQuad *)carrier->position) = (*(VecQuad *)moby->position);
                    (carrier->position[2]) += 0.75f;
                }
            }
            pvars->can_attack = 1;
        }
        break;
    case JOBA_TRIBESMAN_WATCHES:
        moby_turn_toward_position(moby, g_hero.moby, &pvars->brake, 0.001f, 0.01f, 0.1f);
        if (vec_distance_xy((((char *)moby->position)), g_hero.motion.pos) > 12.0f) {
            if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
            moby_set_state(moby, JOBA_TRIBESMAN_COMES_CLOSER, -1);
        }
        if (vec_distance_xy((((char *)moby->position)), g_hero.motion.pos) < 2.5f) {
            if (moby->next_seq != 0x11) anim_start_blended(moby, 0x11, 0, 10);
            moby_set_state(moby, JOBA_TRIBESMAN_ATTACKS, -1);
        }
        if (math_random_int_below(3) == 1 && (moby->anim_flags & MOBY_ANIM_ENDED) != 0) {
            if (moby->next_seq != 0x19) anim_start_blended(moby, 0x19, 0, 10);
            if (math_random_int_below(3) == 1) (moby->next_seq != 0x18 ? anim_start_blended(moby, 0x18, 0, 10) : (void)0);
            moby_set_state(moby, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
        }
        break;
    case JOBA_TRIBESMAN_COMES_CLOSER:
        if (pvars->has_route != 0) {
            if (tribesman_turn_toward_point(moby, (char *)(Vector *)g_hero.motion.pos, moby->rot[2], 7.0f, 0.25f, pvars->angle_298) != 0) {
                if (moby->next_seq != 0x15) anim_start_blended(moby, 0x15, 0, 10);
                moby_set_state(moby, JOBA_TRIBESMAN_WATCHES, -1);
            }
        } else {
            moby_turn_toward_target_and_step(moby, g_hero.motion.pos, pvars->angle_298);
        }
        if (vec_distance_xy((((char *)moby->position)), g_hero.motion.pos) < 8.0f) {
            if (moby->next_seq != 0x15) anim_start_blended(moby, 0x15, 0, 10);
            moby_set_state(moby, JOBA_TRIBESMAN_WATCHES, -1);
        }
        break;
    case JOBA_TRIBESMAN_CHARGES:
        if (vec_distance_xy((((char *)moby->position)), g_hero.motion.pos) < 2.5f) {
            angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
            if (FastDiffRots(moby->rot[2], angle) < DEG(20)) {
                if (moby->next_seq != 0x11) anim_start_blended(moby, 0x11, 0, 6);
                moby_set_controller_speed_limits(moby, PER_SEC_SQ(14), PER_SEC(7), DEG_PER_SEC(4), PER_SEC(DEG(360)));
                moby_set_state(moby, JOBA_TRIBESMAN_ATTACKS, JOBA_TRIBESMAN_FIGHTS);
                break;
            }
        }
        if (vec_distance_xy((((char *)moby->position)), g_hero.motion.pos) < 2.5f) {
            moby_step_controller(moby, (((char *)moby->position)), fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]));
            break;
        }
        if (vec_distance_xy((((char *)moby->position)), g_hero.motion.pos) > 5.0f) {
            moby_set_controller_speed_limits(moby, PER_SEC_SQ(14), PER_SEC(7), DEG_PER_SEC(4), PER_SEC(DEG(360)));
            if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
            moby_set_state(moby, JOBA_TRIBESMAN_CHASES, -1);
        } else {
            moby_set_controller_speed_limits(moby, PER_SEC_SQ(2), PER_SEC(1), DEG_PER_SEC(4), PER_SEC(DEG(360)));
            moby_turn_toward_target_and_step(moby, g_hero.motion.pos, pvars->angle_298);
        }
        break;
    case JOBA_TRIBESMAN_FOLLOWS_ESCAPE_PATH:
        if (vec_distance_xy((((char *)moby->position)), g_hero.motion.pos) < 2.5f) {
            if (moby->next_seq != 0x11) anim_start_blended(moby, 0x11, 0, 2);
            moby_set_state(moby, JOBA_TRIBESMAN_ATTACKS, -1);
            pvars->escape_path = -1;
            pvars->move.braking = PER_SEC_SQ(3);
        } else {
            pvars->move.braking = PER_SEC_SQ(15);
            if (path_follow_nodes(moby, g_paths_l11[pvars->escape_path]) != 0) {
                if (pvars->mood == 1) {
                    if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
                    moby_set_state(moby, JOBA_TRIBESMAN_CHASES, JOBA_TRIBESMAN_FIGHTS);
                } else {
                    pvars->damage_taken = 1;
                    if (math_random_int_below(3) == 1) {
                        if (moby->next_seq != 14) anim_start_blended(moby, 14, 0, 10);
                        moby_set_state(moby, JOBA_TRIBESMAN_TAUNTS, JOBA_TRIBESMAN_WARNS);
                    } else {
                        if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
                        moby_set_state(moby, JOBA_TRIBESMAN_COMES_CLOSER, JOBA_TRIBESMAN_WARNS);
                    }
                }
                pvars->escape_path = -1;
            }
        }
        break;
    case JOBA_TRIBESMAN_ATTACKS: {
        float range;

        pvars->damage_taken = 0;
        range = moby_get_anim_value(moby);
        if (moby->seq == 0x11 && range >= 10.0f && range <= 15.0f) {
            moby_transform_joint_to_world(moby, 2, &offset);
            side.v[0] = FastCos(moby->rot[2]) * 0.5f;
            side.v[1] = FastSin(moby->rot[2]) * 0.5f;
            side.v[2] = 0.0f;
            FastVecAdd(&offset, &offset, &side);
            coll_sweep_from_object(moby, &offset, 0.4f, 1, pvars->touch_damage, 1.0f, 0, 1, 0);
            side.v[0] = FastCos(moby->rot[2]);
            side.v[1] = FastSin(moby->rot[2]);
            side.v[2] = 0.0f;
            FastVecAdd(&offset, &offset, &side);
            coll_sweep_from_object(moby, &offset, 0.4f, 1, pvars->touch_damage, 1.0f, 0, 1, 0);
        } else moby->anim_speed = 1.0f;
        if ((moby->anim_flags & MOBY_ANIM_ENDED) == 0) break;
        if (pvars->info.health > 1.0f) {
            if (moby->next_seq != 0x22) anim_start_blended(moby, 0x22, 0, 10);
            if (math_random_int_below(2) == 1) (moby->next_seq != 14 ? anim_start_blended(moby, 14, 0, 10) : (void)0);
            moby_set_state(moby, JOBA_TRIBESMAN_RECOVERS, -1);
        } else {
            if (moby->next_seq != 0x22) anim_start_blended(moby, 0x22, 0, 10);
            if (math_random_int_below(2) == 1) (moby->next_seq != 14 ? anim_start_blended(moby, 14, 0, 10) : (void)0);
            moby_set_state(moby, JOBA_TRIBESMAN_RECOVERS, -1);
        }
        if (moby->behavior != JOBA_TRIBESMAN_FIGHTS) {
            moby_set_state(moby, JOBA_TRIBESMAN_WATCHES, -1);
            if (moby->next_seq != 0x15) anim_start_blended(moby, 0x15, 0, 10);
        }
        break;
    }
    case JOBA_TRIBESMAN_RECOVERS:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) != 0) {
            if (vec_distance_xy((((char *)moby->position)), g_hero.motion.pos) < 2.5f) {
                if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
                moby_set_state(moby, JOBA_TRIBESMAN_CHASES, -1);
            } else {
                if (moby->next_seq != 15) anim_start_blended(moby, 15, 0, 10);
                moby_set_state(moby, JOBA_TRIBESMAN_CHASES, -1);
            }
        }
        break;
    case JOBA_TRIBESMAN_SITS:
    default:
        break;
    }
    tribesman_rearm_guard_nodes(moby);
    if (math_fabs(moby->position[2] - previous_z) < 0.005f) moby->position[2] = previous_z;
}
