#include "common.h"
#include "structs/moby.h"
#include "pvars/desert_dune_monster.h"
extern int g_moby_array __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern unsigned char g_moby_nibble_table[];
extern char g_hero_position_vec[];
extern struct { char pad[0x160]; float amount; int pad164; int timer; int phase; } g_hero_l08_extra_state;
extern struct { char pad[0x464]; u8 flags[0]; } g_moby_spawn_state_flags_a;
extern struct { char pad[0x464]; u8 flags[0]; } g_moby_spawn_state_flags_b;
extern int moby_is_in_selected_zone(void *);
extern void DeleteMoby(void *);
extern float vec_distance_xy(void *, void *);
extern void hover_init_defaults(char *);
extern void creature_update_hit_reaction(char *);
extern int math_random_int_below(int);
extern int SelectNearestListedMoby(char *, char *, float, float, int, int, int, int);
extern int vec_apply_scaled_value(char *, float);
extern int moby_handle_is_gone(int);
extern int moby_handle_is_past_early_state(int);
extern void anim_start_blended(char *, int, int, int);
extern void moby_set_state(char *, int, int);
extern int flag_set_first_pending(char *);
extern int PlayMobySound(int, int, char *);
extern float math_step_value_toward_target(void *, float, void *, float, float, float);
extern void part_spawn_dust_burst_motion(char *, void *, int, float, float, float, float, float, float);
extern void creature_pick_random_target(char *);
extern int func_001163B0(void);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int math_random_int_range(int, int);
extern float fast_arc_tan(float, float);
extern int moby_move_to_target_braking(char *, float, float, int, float, float, float);
extern void creature_compute_aim_point(char *);
extern int FastDecTimer(void *);
extern float FastVecLength(void *);
extern int ClaimTaboraSlot(char *, int, int);
extern float FastDiffRots(float, float);
extern float FastAddRotations(float, float);
extern void dune_monster_sweep_attack(char *);
extern void group_advance_turn(char *);
extern int slot_release_by_key(char *);
extern int moby_dispatch_action_by_kind(char *, void *);
extern void func_002A0F48(char *);
extern void hero_copy_field_to_moby(char *);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern void group_remove_member(char *);
extern void SetDeathBits(char *, int, int);
extern void hover_update_follow_counters(char *);
extern void UpdateNearestTarget(char *, void *);

/* Per-frame state machine of a level-08 moby: wait for its trigger, rise above and sink
   below the height at +0x1C4, patrol and attack, recover
   from a hit, and on death spawn a replacement moby and clear its saved flag bits.
   Case 0 of the patrol switch repeats case 4's attack check; jump2 cross-jumps them. */
/* Updates the Desert Dune Monster moby (class 4098) each frame. */
void dune_monster_update(Moby *actor) {
    DesertDuneMonsterVars *vars;
    float local[4] __attribute__((aligned(16)));
    float local2[4] __attribute__((aligned(16)));
    int ready;
    int flags;
    float angle;
    if (!moby_is_in_selected_zone(actor->position)) return;
    vars = (actor->pvars);
    if ((actor->state) == 0) {
        u16 id = ((u16)actor->uid);
        int bits = g_moby_nibble_table[((short)id >> 1) + (g_current_map_index << 10)];
        if ((id & 1) ? (((bits >> 4) & 7) != 0) : ((bits & 7) != 0)) {
            DeleteMoby(actor);
            return;
        }
        hover_init_defaults(actor);
    }
    if (vec_distance_xy(actor->position, g_hero_position_vec) > (float)(actor->update_dist)) return;
    creature_update_hit_reaction(actor);
    switch (actor->state) {
    case 0: break;
    case 1: {
        int condition;
        ready = 0;
        switch (vars->index_in_group) {
        case 0:
        case 1:
            if (!math_random_int_below(7)) {
                SelectNearestListedMoby(actor, vars->search_center, (float)(actor->draw_dist), 0.0f,
                    (vars->plane_list_index_1D0), -1, (vars->face_box_index_1D4), -1);
                if ((vars->mood) != 2)
                    condition = ~vec_apply_scaled_value(actor, (float)(actor->draw_dist));
                else break;
                goto ready_nonzero;
            }
            break;
        case 2:
            if (actor->command) {
                (actor->command) = 0;
                ready = 1;
            }
            break;
        case 3: ready = moby_handle_is_gone((vars->handle_1EC)) != 0; break;
        case 5:
            condition = moby_handle_is_past_early_state((vars->handle_1E8));
ready_nonzero:
            ready = condition != 0;
            break;
        }
        if ((actor->command) & 2) {
            (actor->command) = 0;
            ready = 1;
        }
        if (ready && vec_apply_scaled_value(actor, (float)(actor->draw_dist)) != -1) {
            (actor->update_dist) = (vars->wake_range);
            qzero(vars->movement);
            if ((actor->next_seq) != 1) anim_start_blended(actor, 1, 0, 10);
            (actor->in_view) = 1;
            (actor->flags) &= 0xFFFE;
            moby_set_state(actor, 2, -1);
            g_hero_l08_extra_state.amount = 0.25f;
            g_hero_l08_extra_state.timer = 38;
            g_hero_l08_extra_state.phase = 0;
            if (((char *)vars->child)) {
                (vars->child->command) = 1;
                ((char *)vars->child) = 0;
            }
        }
        break;
    }
    case 2: {
        float height;
        if (flag_set_first_pending(actor)) PlayMobySound(0, 0, actor);
        math_step_value_toward_target(&actor->position[2], (vars->target_z), &vars->movement[2],
            0.0083333338f, 0.0041666669f, 0.53333336f);
        height = (vars->height);
        if ((actor->position[2]) < height + 1.5f) {
            qcopy(local, actor->position);
            local[2] = height;
            part_spawn_dust_burst_motion(actor, local, 8, 10.0f, 4.0f, 4.0f, 0.0f, 0.25f, 3.5f);
        }
        if ((actor->anim_flags) & 2) {
            ((int)actor->collision) = (actor->pclass->collision);
            (actor->flags) |= 0x1000;
            creature_pick_random_target(actor);
            if ((actor->next_seq) != (func_001163B0() & 1) + 4)
                anim_start_blended(actor, (func_001163B0() & 1) | 4, 0, 10);
            moby_set_state(actor, 4, 0);
        }
        break;
    }
    case 3: {
        float height;
        math_step_value_toward_target(&actor->position[2], (vars->height) - 1.5f, &vars->movement[2],
            0.0083333338f, 0.0041666669f, 0.53333336f);
        FastVecSub(local, vars->spawn_position, actor->position);
        FastVecScale(local, local, 0.025f);
        local[2] = 0.0f;
        FastVecAdd(actor->position, actor->position, local);
        height = (vars->height);
        if ((actor->position[2]) < height + 1.5f) {
            qcopy(local2, actor->position);
            local2[2] = height;
            part_spawn_dust_burst_motion(actor, local2, 8, 10.0f, 4.0f, 4.0f, 0.0f, 0.25f, 3.5f);
        }
        if ((actor->position[2]) < (vars->height) - 1.4f && !(actor->seq)) {
            part_spawn_dust_burst_motion(actor, actor->position, 8, 10.0f, 4.0f, 2.0f, 0.0f, 0.25f, 3.5f);
            ((int)actor->collision) = 0;
            (actor->flags) &= 0xEFFF;
            (actor->position[2]) = (vars->height);
            if (actor->next_seq) anim_start_blended(actor, 0, 0, 2);
            moby_set_state(actor, 1, -1);
            (actor->update_dist) = (vars->wander_radius);
        }
        break;
    }
    case 4:
        if (!math_random_int_below(7))
            SelectNearestListedMoby(actor, vars->search_center, (float)(actor->draw_dist), 60.0f,
                (vars->plane_list_index_1D8), (vars->corner_box_index), (vars->face_box_index_1DC), -1);
        if (vec_distance_xy(actor->position, vars->search_center) < 8.0f) (vars->alert_frames) = 120;
        switch (actor->behavior) {
        case 1:
            if (!(vars->idle_delay)) {
                u16 timer;
                (vars->idle_delay) = math_random_int_range(240, 480);
                if ((actor->next_seq) != 6) anim_start_blended(actor, 6, 0, math_random_int_range(15, 30));
                timer = (actor->state_time);
                moby_set_state(actor, 4, 0);
                (actor->state_time) = timer;
            }
            if ((vars->mood) != 2 && !(vars->chase_frames)) {
                if ((actor->next_seq) != 6) anim_start_blended(actor, 6, 0, math_random_int_range(15, 30));
                (actor->update_dist) = 255;
                moby_set_state(actor, 4, 2);
            }
            break;
        case 0:
            if (moby_move_to_target_braking(actor, 5.5f, 5.5f, 1,
                fast_arc_tan((vars->search_center[0]) - (actor->position[0]),
                             (vars->search_center[1]) - (actor->position[1])), 0.0f, 0.0f)) (vars->idle_delay) = 0;
            if (!(vars->idle_delay)) {
                if ((actor->state_time) < 60) {
                    u16 timer;
                    creature_pick_random_target(actor);
                    (vars->idle_delay) = math_random_int_range(90, 180);
                    if ((actor->next_seq) != (func_001163B0() & 1) + 2)
                        anim_start_blended(actor, (func_001163B0() & 1) | 2, 0, 30);
                    timer = (actor->state_time);
                    moby_set_state(actor, 4, 1);
                    (actor->state_time) = timer;
                } else {
                    (vars->idle_delay) = 32767;
                    qcopy(vars->wander_point, vars->spawn_position);
                    (vars->wander_point[2]) = (actor->position[2]);
                    moby_set_state(actor, 4, 4);
                }
            }
            /* Same check as case 4; jump2 cross-jumps the two, sharing the call above. */
            if ((vars->mood) != 2 && !(vars->chase_frames)) {
                if ((actor->next_seq) != 6) anim_start_blended(actor, 6, 0, math_random_int_range(15, 30));
                (actor->update_dist) = 255;
                moby_set_state(actor, 4, 2);
            }
            goto patrol_heading;
        case 4:
            if (moby_move_to_target_braking(actor, 5.5f, 5.5f, 1,
                fast_arc_tan((vars->search_center[0]) - (actor->position[0]),
                             (vars->search_center[1]) - (actor->position[1])), 0.0f, 0.0f)) {
                if (actor->next_seq) anim_start_blended(actor, 0, 0, 180);
                moby_set_state(actor, 3, -1);
            }
            if ((vars->mood) != 2 && !(vars->chase_frames)) {
                if ((actor->next_seq) != 6) anim_start_blended(actor, 6, 0, math_random_int_range(15, 30));
                (actor->update_dist) = 255;
                moby_set_state(actor, 4, 2);
            }
            goto patrol_heading;
        case 2:
            creature_compute_aim_point(actor);
            (vars->wander_point[2]) = (vars->target_z);
            if (FastDecTimer(&vars->alert_frames)) {
                moby_move_to_target_braking(actor, 5.5f, 5.5f, 1,
                    fast_arc_tan((vars->search_center[0]) - (actor->position[0]),
                                 (vars->search_center[1]) - (actor->position[1])), 0.0f, 0.0f);
            } else {
                moby_move_to_target_braking(actor, 32.0f, 12.0f, 1,
                    fast_arc_tan((vars->search_center[0]) - (actor->position[0]),
                                 (vars->search_center[1]) - (actor->position[1])), 0.0f, 0.0f);
            }
            if ((actor->anim_flags) & 2) {
                if (FastVecLength(vars->movement) < 0.016666668f) {
                    if ((actor->next_seq) != (func_001163B0() & 1) + 4)
                        anim_start_blended(actor, (func_001163B0() & 1) | 4, 0, 10);
                } else if ((actor->next_seq) != 6) anim_start_blended(actor, 6, 0, 10);
            }
            if ((vars->mood) == 2) {
                if (!FastDecTimer(&vars->patrol_delay)) goto patrol_heading;
                goto resume_patrol;
            }
            if ((vars->chase_frames) >= 240) {
resume_patrol:
            if ((actor->next_seq) != (func_001163B0() & 2) + 2)
                anim_start_blended(actor, (func_001163B0() & 2) + 2, 0, 10);
            (actor->update_dist) = (vars->wake_range);
            moby_set_state(actor, 4, 0);
            } else {
                (vars->patrol_delay) = 240;
                if (!(((actor->group) != 255 &&
                        (*(int *)(((vars->attack_turn)) + 0)) != (vars->turn_in_group)) ||
                    !FastDecTimer(&vars->claim_frames) || !ClaimTaboraSlot(actor, 1, 0) ||
                    (vars->chase_frames))) {
                    (vars->sweep) = -0.78539824f;
                    (vars->sweep_direction) = 1.0f;
                    (vars->has_claim) = 0;
                    (*(int *)&vars->speed_21C) = 0;
                    (vars->attack_count) = 0;
                    if ((actor->next_seq) != 6) anim_start_blended(actor, 6, 0, math_random_int_range(15, 30));
                    moby_set_state(actor, 4, 3);
                    (vars->attack_phase) = 0;
                    (actor->update_dist) = 255;
                }
            }
            goto patrol_heading;
        case 3:
            creature_compute_aim_point(actor);
            angle = fast_arc_tan((vars->search_center[0]) - (actor->position[0]),
                                 (vars->search_center[1]) - (actor->position[1]));
            if (FastDecTimer(&vars->alert_frames)) {
                moby_move_to_target_braking(actor, 5.5f, 5.5f, 1, angle, 0.0f,
                    -fast_arc_tan(vec_distance_xy(actor->position, vars->goal),
                        (vars->goal[2]) - (actor->position[2])));
            } else {
                moby_move_to_target_braking(actor, 32.0f, 12.0f, 1, angle, 0.0f,
                    -fast_arc_tan(vec_distance_xy(actor->position, vars->goal),
                        (vars->goal[2]) - (actor->position[2])));
            }
            switch (vars->attack_phase) {
            case 0:
                if (FastDiffRots(angle, (vars->speed_208)) < 0.6981318f) {
                    (vars->sweep) = -0.78539824f;
                    (vars->sweep_direction) = 1.0f;
                    if ((actor->next_seq) != 7) anim_start_blended(actor, 7, 0, math_random_int_range(8, 15));
                    (vars->attack_phase) = 1;
                }
                break;
            case 1:
                (vars->speed_21C) += 0.01f;
                if ((vars->speed_21C) >= 1.0f) {
                    (vars->speed_21C) = 1.0f;
                    (vars->attack_phase) = 2;
                    (vars->attack_count) = 0;
                }
                goto attack_move;
            case 2: {
                float sweep, direction;
                (vars->sweep) = FastAddRotations((vars->sweep), (vars->sweep_direction) * 0.0203621779f);
                sweep = (vars->sweep);
                direction = (vars->sweep_direction);
                if (direction > 0.0f) {
                    if (!(sweep >= 0.78539824f)) goto sweep_done;
                } else if (!(sweep <= -0.78539824f)) goto sweep_done;
                {
                    (vars->attack_delay) = 0;
                    (vars->sweep_direction) = -direction;
                    (vars->attack_count)++;
                }
sweep_done:
                if ((vars->attack_count) >= 3 && !(vars->alert_frames)) (vars->attack_phase) = 4;
                else (vars->attack_phase) = 3;
                goto attack_move;
            }
            case 3:
                if (FastDecTimer(&vars->attack_delay)) (vars->attack_phase) = 2;
                goto attack_move;
            case 4:
                (vars->speed_21C) -= 0.01f;
                if ((vars->speed_21C) <= 0.01f) {
                    (vars->attack_count) = 0;
                    (vars->attack_phase) = 5;
                }
attack_move:
                dune_monster_sweep_attack(actor);
                break;
            case 5:
                group_advance_turn(actor);
                slot_release_by_key(actor);
                (vars->has_claim) = 0;
                (vars->claim_frames) = 90;
                if ((actor->next_seq) != 6) anim_start_blended(actor, 6, 0, math_random_int_range(8, 15));
                moby_set_state(actor, 4, 0);
                break;
            default: break;

            }
            if ((vars->mood) == 2 || (vars->chase_frames) >= 240) {
                group_advance_turn(actor);
                slot_release_by_key(actor);
                (vars->claim_frames) = 0;
                if ((actor->next_seq) != 6) anim_start_blended(actor, 6, 0, math_random_int_range(8, 15));
                (actor->update_dist) = (vars->wake_range);
                moby_set_state(actor, 4, 0);
            } else (vars->patrol_delay) = 240;
patrol_heading:
            (actor->rot[2]) = (vars->speed_208);
            break;
        }
        break;
    case 5:
        (actor->update_dist) = 255;
        (actor->draw_dist) = 255;
        slot_release_by_key(actor);
        (vars->hit_frames)++;
        flags = moby_dispatch_action_by_kind(actor, &vars->reaction.fade.timer);
        (vars->speed_208) = (actor->rot[2]);
        if (flags & 1) moby_set_state(actor, 6, -1);
        else if ((flags & 2) || (*(s16 *)&vars->hit_frames) >= 115) {
            if ((vars->info.health) > 0.0f) {
                qzero(vars->push);
                (vars->reaction.phase) = 2;
                if ((actor->next_seq) != 4) anim_start_blended(actor, 4, 0, 40);
                (*(s16 *)&vars->hit_frames) = 0;
                qzero(vars->movement);
                (actor->update_dist) = (vars->wake_range);
                moby_set_state(actor, 4, 2);
                group_advance_turn(actor);
            } else moby_set_state(actor, 6, -1);
        }
        if ((flags & 4) || (actor->position[2]) < (vars->height) + 1.5f) {
            (vars->hit_frames)++;
            qcopy(local, actor->position);
            local[2] = (vars->height);
            part_spawn_dust_burst_motion(actor, local, 10, 14.0f, 6.0f, 5.5f, 0.0f, 0.5f, 4.0f);
        }
        break;
    case 6:
    case 7: {
        Moby *child;
        u16 id;
        u8 *bits;
        slot_release_by_key(actor);
        child = CreateMoby(0x8C4 /* moby class 2244 */);
        if (!child) break;
        (child->alpha) = 80;
        (child->flags) |= 0x800;
        (child->update_dist) = 255;
        (child->draw_dist) = 255;
        (child->in_view) = 1;
        (child->state) = 0;
        (child->command) = 0;
        qcopy(child->position, actor->position);
        if ((vars->height) != 0.0f) (child->position[2]) = (vars->height);
        (*(char * *)(((child->pvars)) + 4)) = actor;
        func_002A0F48(child);
        hero_copy_field_to_moby(child);
        if ((actor->state) == 7)
            SpawnExplosionEffects(actor, vars->movement, 0, 0.0f, 0.0f, 20, 6, 32,
                8.0f, 4.0f, 9.0f, 2.0f, -1, 30.0f, 1, 2, -1, 0, 0x810001);
        group_remove_member(actor);
        SetDeathBits(actor, 0, 3);
        g_moby_spawn_state_flags_a.flags[(actor->uid)] = 0;
        g_moby_spawn_state_flags_b.flags[(actor->uid)] = 0;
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
    hover_update_follow_counters(actor);
    if ((unsigned int)((actor->state) - 2) < 4 && (actor->in_view)) {
        int index = (vars->handle_1E8);
        if (index != -1 && (*(int *)(((vars->group_size)) + 0))) {
            char *target = (char *)(g_moby_array + (index << 8));
            if (!target || (*(u8 *)(target + 0x20)) == 0xFE || (*(u8 *)(target + 0x20)) == 0xFD)
                UpdateNearestTarget(actor, actor->position);
            else UpdateNearestTarget(actor, target + 0x10);
        } else UpdateNearestTarget(actor, actor->position);
    }
    if ((actor->position[0]) < 30.0f || (actor->position[0]) > 993.0f ||
        (actor->position[1]) < 30.0f || (actor->position[1]) > 993.0f ||
        (actor->position[2]) < 30.0f || (actor->position[2]) > 993.0f) {
        group_remove_member(actor);
        DeleteMoby(actor);
    }
}
