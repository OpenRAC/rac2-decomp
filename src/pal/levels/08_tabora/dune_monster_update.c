#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/checkpoint.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "game/save.h"

extern CheckpointState g_level_state_l08;
extern CheckpointState g_level_checkpoint_l08;

/* dune_monster_update_pal, the PAL copy of dune_monster_update: the same C at 50 Hz. Both math_random_int_range
 * results are scaled by ((s32)(x) * 5 + 2) / 6, with their arguments unchanged; 240 becomes 200,
 * 120 becomes 100, 115 becomes 96, 90 becomes 75, 38 becomes 32; floats 0.012f, 0.006f, 0.64000005f,
 * 0.020000001f, 0.024434613f. Callees renamed to their PAL rows. */
#include "pvars/desert_dune_monster.h"
extern Moby *g_moby_pool_start_l08 __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern unsigned char g_moby_nibble_table[];
extern CameraSystem g_camera_l08;
extern void hover_init_defaults_pal(char *);
extern void creature_update_hit_reaction_pal(char *);
extern int SelectNearestListedMoby(char *, char *, float, float, int, int, int, int);
extern int vec_apply_scaled_value(char *, float);
extern int moby_handle_is_gone(int);
extern int moby_handle_is_past_early_state(int);
extern float math_step_value_toward_target(void *, float, void *, float, float, float);
extern void part_spawn_dust_burst_motion_pal(char *, void *, int, float, float, float, float, float, float);
extern void creature_pick_random_target(char *);
extern int rand(void);
extern int moby_move_to_target_braking_pal(char *, float, float, int, float, float, float);
extern void creature_compute_aim_point(char *);
extern int FastDecTimer(void *);
extern int ClaimTaboraSlot(char *, int, int);
extern float FastDiffRots(float, float);
extern void dune_monster_sweep_attack(char *);
extern void group_advance_turn(char *);
extern void group_remove_member(char *);
extern void hover_update_follow_counters_pal(char *);

/* Per-frame state machine of a level-08 moby: wait for its trigger, rise above and sink
   below the height at +0x1C4, patrol and attack, recover
   from a hit, and on death spawn a replacement moby and clear its saved flag bits.
   Case 0 of the patrol switch repeats case 4's attack check; jump2 cross-jumps them. */
void dune_monster_update_pal(Moby *actor) {
    DesertDuneMonsterVars *vars;
    float local[4] __attribute__((aligned(16)));
    float local2[4] __attribute__((aligned(16)));
    int ready;
    int flags;
    float angle;
    if (!moby_is_in_selected_zone(actor->position)) return;
    vars = actor->pvars;
    if (actor->state == DUNE_MONSTER_STARTS) {
        u16 id = ((u16)actor->uid);
        int bits = g_moby_nibble_table[((short)id >> 1) + (g_current_map_index << 10)];
        if ((id & 1) ? (((bits >> 4) & 7) != 0) : ((bits & 7) != 0)) {
            DeleteMoby(actor);
            return;
        }
        hover_init_defaults_pal(actor);
    }
    if (vec_distance_xy(actor->position, g_camera_l08.pos) > (float)actor->update_dist) return;
    creature_update_hit_reaction_pal(actor);
    switch (actor->state) {
    case DUNE_MONSTER_STARTS: break;
    case DUNE_MONSTER_WAITS: {
        int condition;
        ready = 0;
        switch (vars->index_in_group) {
        case 0:
        case 1:
            if (!math_random_int_below(7)) {
                SelectNearestListedMoby(actor, vars->search_center, (float)actor->draw_dist, 0.0f,
                    vars->plane_list_index_1D0, -1, vars->face_box_index_1D4, -1);
                if (vars->mood != 2)
                    condition = ~vec_apply_scaled_value(actor, (float)actor->draw_dist);
                else break;
                goto ready_nonzero;
            }
            break;
        case 2:
            if (actor->command) {
                actor->command = 0;
                ready = 1;
            }
            break;
        case 3: ready = moby_handle_is_gone(vars->handle_1EC) != 0; break;
        case 5:
            condition = moby_handle_is_past_early_state(vars->handle_1E8);
ready_nonzero:
            ready = condition != 0;
            break;
        }
        if (actor->command & 2) {
            actor->command = 0;
            ready = 1;
        }
        if (ready && vec_apply_scaled_value(actor, (float)actor->draw_dist) != -1) {
            actor->update_dist = vars->wake_range;
            qzero(vars->movement);
            if (actor->next_seq != 1) anim_start_blended(actor, 1, 0, 10);
            actor->in_view = 1;
            actor->flags &= 0xFFFE;
            moby_set_state(actor, DUNE_MONSTER_COMES_UP, -1);
            g_camera_l08.shake[0].amplitude = 0.25f;
            g_camera_l08.shake[0].frames = 32;
            g_camera_l08.shake[0].frames_max = 0;
            if ((vars->child)) {
                vars->child->command = 1;
                (vars->child) = 0;
            }
        }
        break;
    }
    case DUNE_MONSTER_COMES_UP: {
        float height;
        if (flag_set_first_pending(actor)) PlayMobySound(0, 0, actor);
        math_step_value_toward_target(&actor->position[2], vars->target_z, &vars->movement[2],
            0.012f, 0.006f, PAL_SPEED(PER_SEC(32)));
        height = vars->height;
        if (actor->position[2] < height + 1.5f) {
            qcopy(local, actor->position);
            local[2] = height;
            part_spawn_dust_burst_motion_pal(actor, local, 8, 10.0f, 4.0f, 4.0f, 0.0f, 0.25f, 3.5f);
        }
        if (actor->anim_flags & 2) {
            ((int)actor->collision) = actor->pclass->collision;
            actor->flags |= 0x1000;
            creature_pick_random_target(actor);
            if (actor->next_seq != (rand() & 1) + 4)
                anim_start_blended(actor, (rand() & 1) | 4, 0, 10);
            moby_set_state(actor, DUNE_MONSTER_IS_AWAKE, 0);
        }
        break;
    }
    case DUNE_MONSTER_GOES_DOWN: {
        float height;
        math_step_value_toward_target(&actor->position[2], vars->height - 1.5f, &vars->movement[2],
            0.012f, 0.006f, PAL_SPEED(PER_SEC(32)));
        FastVecSub(local, vars->spawn_position, actor->position);
        FastVecScale(local, local, 0.025f);
        local[2] = 0.0f;
        FastVecAdd(actor->position, actor->position, local);
        height = vars->height;
        if (actor->position[2] < height + 1.5f) {
            qcopy(local2, actor->position);
            local2[2] = height;
            part_spawn_dust_burst_motion_pal(actor, local2, 8, 10.0f, 4.0f, 4.0f, 0.0f, 0.25f, 3.5f);
        }
        if (actor->position[2] < vars->height - 1.4f && !actor->seq) {
            part_spawn_dust_burst_motion_pal(actor, actor->position, 8, 10.0f, 4.0f, 2.0f, 0.0f, 0.25f, 3.5f);
            ((int)actor->collision) = 0;
            actor->flags &= 0xEFFF;
            actor->position[2] = vars->height;
            if (actor->next_seq) anim_start_blended(actor, 0, 0, 2);
            moby_set_state(actor, DUNE_MONSTER_WAITS, -1);
            actor->update_dist = vars->wander_radius;
        }
        break;
    }
    case DUNE_MONSTER_IS_AWAKE:
        if (!math_random_int_below(7))
            SelectNearestListedMoby(actor, vars->search_center, (float)actor->draw_dist, 60.0f,
                vars->plane_list_index_1D8, vars->corner_box_index, vars->face_box_index_1DC, -1);
        if (vec_distance_xy(actor->position, vars->search_center) < 8.0f) vars->alert_frames = 100;
        switch (actor->behavior) {
        case 1:
            if (!vars->idle_delay) {
                u16 timer;
                vars->idle_delay = PAL_FRAMES(math_random_int_range(240, 480));
                if (actor->next_seq != 6) anim_start_blended(actor, 6, 0, math_random_int_range(15, 30));
                timer = actor->state_time;
                moby_set_state(actor, DUNE_MONSTER_IS_AWAKE, 0);
                actor->state_time = timer;
            }
            if (vars->mood != 2 && !vars->chase_frames) {
                if (actor->next_seq != 6) anim_start_blended(actor, 6, 0, math_random_int_range(15, 30));
                actor->update_dist = 255;
                moby_set_state(actor, DUNE_MONSTER_IS_AWAKE, 2);
            }
            break;
        case 0:
            if (moby_move_to_target_braking_pal(actor, 5.5f, 5.5f, 1,
                fast_arc_tan(vars->search_center[0] - actor->position[0],
                             vars->search_center[1] - actor->position[1]), 0.0f, 0.0f)) vars->idle_delay = 0;
            if (!vars->idle_delay) {
                if (actor->state_time < 60) {
                    u16 timer;
                    creature_pick_random_target(actor);
                    vars->idle_delay = PAL_FRAMES(math_random_int_range(90, 180));
                    if (actor->next_seq != (rand() & 1) + 2)
                        anim_start_blended(actor, (rand() & 1) | 2, 0, 30);
                    timer = actor->state_time;
                    moby_set_state(actor, DUNE_MONSTER_IS_AWAKE, 1);
                    actor->state_time = timer;
                } else {
                    vars->idle_delay = 32767;
                    qcopy(vars->wander_point, vars->spawn_position);
                    vars->wander_point[2] = actor->position[2];
                    moby_set_state(actor, DUNE_MONSTER_IS_AWAKE, 4);
                }
            }
            /* Same check as case 4; jump2 cross-jumps the two, sharing the call above. */
            if (vars->mood != 2 && !vars->chase_frames) {
                if (actor->next_seq != 6) anim_start_blended(actor, 6, 0, math_random_int_range(15, 30));
                actor->update_dist = 255;
                moby_set_state(actor, DUNE_MONSTER_IS_AWAKE, 2);
            }
            goto patrol_heading;
        case 4:
            if (moby_move_to_target_braking_pal(actor, 5.5f, 5.5f, 1,
                fast_arc_tan(vars->search_center[0] - actor->position[0],
                             vars->search_center[1] - actor->position[1]), 0.0f, 0.0f)) {
                if (actor->next_seq) anim_start_blended(actor, 0, 0, 180);
                moby_set_state(actor, DUNE_MONSTER_GOES_DOWN, -1);
            }
            if (vars->mood != 2 && !vars->chase_frames) {
                if (actor->next_seq != 6) anim_start_blended(actor, 6, 0, math_random_int_range(15, 30));
                actor->update_dist = 255;
                moby_set_state(actor, DUNE_MONSTER_IS_AWAKE, 2);
            }
            goto patrol_heading;
        case 2:
            creature_compute_aim_point(actor);
            vars->wander_point[2] = vars->target_z;
            if (FastDecTimer(&vars->alert_frames)) {
                moby_move_to_target_braking_pal(actor, 5.5f, 5.5f, 1,
                    fast_arc_tan(vars->search_center[0] - actor->position[0],
                                 vars->search_center[1] - actor->position[1]), 0.0f, 0.0f);
            } else {
                moby_move_to_target_braking_pal(actor, 32.0f, 12.0f, 1,
                    fast_arc_tan(vars->search_center[0] - actor->position[0],
                                 vars->search_center[1] - actor->position[1]), 0.0f, 0.0f);
            }
            if (actor->anim_flags & 2) {
                if (FastVecLength(vars->movement) < PAL_SPEED(PER_SEC(1))) {
                    if (actor->next_seq != (rand() & 1) + 4)
                        anim_start_blended(actor, (rand() & 1) | 4, 0, 10);
                } else if (actor->next_seq != 6) anim_start_blended(actor, 6, 0, 10);
            }
            if (vars->mood == 2) {
                if (!FastDecTimer(&vars->patrol_delay)) goto patrol_heading;
                goto resume_patrol;
            }
            if (vars->chase_frames >= 200) {
resume_patrol:
            if (actor->next_seq != (rand() & 2) + 2)
                anim_start_blended(actor, (rand() & 2) + 2, 0, 10);
            actor->update_dist = vars->wake_range;
            moby_set_state(actor, DUNE_MONSTER_IS_AWAKE, 0);
            } else {
                vars->patrol_delay = 200;
                if (!((actor->group != 255 &&
                        (*(int *)((vars->attack_turn))) != vars->turn_in_group) ||
                    !FastDecTimer(&vars->claim_frames) || !ClaimTaboraSlot(actor, 1, 0) ||
                    vars->chase_frames)) {
                    vars->sweep = -DEG(45);
                    vars->sweep_direction = 1.0f;
                    vars->has_claim = 0;
                    vars->speed_21C = 0;
                    vars->attack_count = 0;
                    if (actor->next_seq != 6) anim_start_blended(actor, 6, 0, math_random_int_range(15, 30));
                    moby_set_state(actor, DUNE_MONSTER_IS_AWAKE, 3);
                    vars->attack_phase = 0;
                    actor->update_dist = 255;
                }
            }
            goto patrol_heading;
        case 3:
            creature_compute_aim_point(actor);
            angle = fast_arc_tan(vars->search_center[0] - actor->position[0],
                                 vars->search_center[1] - actor->position[1]);
            if (FastDecTimer(&vars->alert_frames)) {
                moby_move_to_target_braking_pal(actor, 5.5f, 5.5f, 1, angle, 0.0f,
                    -fast_arc_tan(vec_distance_xy(actor->position, vars->goal),
                        vars->goal[2] - actor->position[2]));
            } else {
                moby_move_to_target_braking_pal(actor, 32.0f, 12.0f, 1, angle, 0.0f,
                    -fast_arc_tan(vec_distance_xy(actor->position, vars->goal),
                        vars->goal[2] - actor->position[2]));
            }
            switch (vars->attack_phase) {
            case 0:
                if (FastDiffRots(angle, vars->speed_208) < DEG(40)) {
                    vars->sweep = -DEG(45);
                    vars->sweep_direction = 1.0f;
                    if (actor->next_seq != 7) anim_start_blended(actor, 7, 0, math_random_int_range(8, 15));
                    vars->attack_phase = 1;
                }
                break;
            case 1:
                vars->speed_21C += PAL_SPEED(0.01f);
                if (vars->speed_21C >= 1.0f) {
                    vars->speed_21C = 1.0f;
                    vars->attack_phase = 2;
                    vars->attack_count = 0;
                }
                goto attack_move;
            case 2: {
                float sweep, direction;
                vars->sweep = FastAddRotations(vars->sweep, vars->sweep_direction * 0.024434613f);
                sweep = vars->sweep;
                direction = vars->sweep_direction;
                if (direction > 0.0f) {
                    if (!(sweep >= DEG(45))) goto sweep_done;
                } else if (!(sweep <= -DEG(45))) goto sweep_done;
                {
                    vars->attack_delay = 0;
                    vars->sweep_direction = -direction;
                    vars->attack_count++;
                }
sweep_done:
                if (vars->attack_count >= 3 && !vars->alert_frames) vars->attack_phase = 4;
                else vars->attack_phase = 3;
                goto attack_move;
            }
            case 3:
                if (FastDecTimer(&vars->attack_delay)) vars->attack_phase = 2;
                goto attack_move;
            case 4:
                vars->speed_21C -= PAL_SPEED(0.01f);
                if (vars->speed_21C <= PAL_SPEED(0.01f)) {
                    vars->attack_count = 0;
                    vars->attack_phase = 5;
                }
attack_move:
                dune_monster_sweep_attack(actor);
                break;
            case 5:
                group_advance_turn(actor);
                slot_release_by_key(actor);
                vars->has_claim = 0;
                vars->claim_frames = 75;
                if (actor->next_seq != 6) anim_start_blended(actor, 6, 0, math_random_int_range(8, 15));
                moby_set_state(actor, DUNE_MONSTER_IS_AWAKE, 0);
                break;
            default: break;

            }
            if (vars->mood == 2 || vars->chase_frames >= 200) {
                group_advance_turn(actor);
                slot_release_by_key(actor);
                vars->claim_frames = 0;
                if (actor->next_seq != 6) anim_start_blended(actor, 6, 0, math_random_int_range(8, 15));
                actor->update_dist = vars->wake_range;
                moby_set_state(actor, DUNE_MONSTER_IS_AWAKE, 0);
            } else vars->patrol_delay = 200;
patrol_heading:
            actor->rot[2] = vars->speed_208;
            break;
        }
        break;
    case DUNE_MONSTER_IS_HIT:
        actor->update_dist = 255;
        actor->draw_dist = 255;
        slot_release_by_key(actor);
        vars->hit_frames++;
        flags = moby_dispatch_action_by_kind(actor, &vars->reaction.fade.timer);
        vars->speed_208 = actor->rot[2];
        if (flags & 1) moby_set_state(actor, DUNE_MONSTER_DIES, -1);
        else if ((flags & 2) || (*(s16 *)&vars->hit_frames) >= 96) {
            if (vars->info.health > 0.0f) {
                qzero(vars->push);
                vars->reaction.phase = 2;
                if (actor->next_seq != 4) anim_start_blended(actor, 4, 0, 40);
                vars->hit_frames = 0;
                qzero(vars->movement);
                actor->update_dist = vars->wake_range;
                moby_set_state(actor, DUNE_MONSTER_IS_AWAKE, 2);
                group_advance_turn(actor);
            } else moby_set_state(actor, DUNE_MONSTER_DIES, -1);
        }
        if ((flags & 4) || actor->position[2] < vars->height + 1.5f) {
            vars->hit_frames++;
            qcopy(local, actor->position);
            local[2] = vars->height;
            part_spawn_dust_burst_motion_pal(actor, local, 10, 14.0f, 6.0f, 5.5f, 0.0f, 0.5f, 4.0f);
        }
        break;
    case DUNE_MONSTER_DIES:
    case 7: {
        Moby *child;
        u16 id;
        u8 *bits;
        slot_release_by_key(actor);
        child = CreateMoby(MOBY_CLASS_ORB);
        if (!child) break;
        child->alpha = 80;
        child->flags |= 0x800;
        child->update_dist = 255;
        child->draw_dist = 255;
        child->in_view = 1;
        child->state = 0;
        child->command = 0;
        qcopy(child->position, actor->position);
        if (vars->height != 0.0f) child->position[2] = vars->height;
        (*(char * *)((child->pvars) + 4)) = actor;
        refresh_moby_spatial_bounds(child);
        moby_copy_hero_light(child);
        if (actor->state == 7)
            SpawnExplosionEffects(actor, vars->movement, 0, 0.0f, 0.0f, 20, 6, 32,
                8.0f, 4.0f, 9.0f, 2.0f, -1, 30.0f, 1, 2, -1, 0, 0x810001);
        group_remove_member(actor);
        SetDeathBits(actor, 0, 3);
        g_level_state_l08.mobys.gone[actor->uid] = 0;
        g_level_checkpoint_l08.mobys.gone[actor->uid] = 0;
        id = ((u16)actor->uid);
        bits = &g_moby_nibble_table[((short)id >> 1) + (g_current_map_index << 10)];
        {
            u8 value = *bits;
            u8 low = value & 0xF8;
            u8 high = value & 0x8F;
            value = !(id & 1) ? low : high;
            *bits = value;
        }
        DeleteMoby(actor);
        return;
    }
    case 8: break;
    }
    hover_update_follow_counters_pal(actor);
    if ((unsigned int)((actor->state) - 2) < 4 && actor->in_view) {
        int index = vars->handle_1E8;
        if (index != -1 && (*(int *)((vars->group_size)))) {
            Moby *target = &g_moby_pool_start_l08[index];
            if (!target || target->state == MOBY_FREE || target->state == MOBY_DELETED)
                UpdateNearestTarget(actor, actor->position);
            else UpdateNearestTarget(actor, target->position);
        } else UpdateNearestTarget(actor, actor->position);
    }
    if (actor->position[0] < 30.0f || actor->position[0] > 993.0f ||
        actor->position[1] < 30.0f || actor->position[1] > 993.0f ||
        actor->position[2] < 30.0f || actor->position[2] > 993.0f) {
        group_remove_member(actor);
        DeleteMoby(actor);
    }
}
