#include "common.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "structs/level_chunks.h"
#include "units.h"
#include "enums/hero_state.h"
#include "structs/checkpoint.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "structs/moby.h"

extern CheckpointState g_level_state_l08;
extern CheckpointState g_level_checkpoint_l08;

/* sandfly_update_us2, the USA v2.00 copy of sandfly_update: the same C, with a new test of game
   state 0x6F after the height gates, a new clear of the 0x34 bit on actors in state 4 and above, and
   the destroy path calling SetDeathBits_us2 for SetDeathBits, with flag 0x1000 when the 0x18A byte is 2. */
#include "pvars/sandfly.h"

extern float math_step_value_toward_target(void *, float, void *, float, float, float);
extern void part_spawn_dust_burst(void *, void *, int, float, float, float, float, float, float);
extern int coll_test_point(void *, float, int, void *);
extern float math_wrap_angle_to_pi(float);
extern void sandfly_pick_flight_target(void *);
extern int sandfly_move_toward_target(void *, float, float, float, float, float, float, float, float);
extern void sandfly_pick_random_target(void *);
extern int coll_sweep_from_object(void *, void *, float, float, float, int, int, int, int);
extern void snd_stop_queued(void *);
extern void part_spawn_ground_sparkles(void *);
extern void part_spawn_spark_shower_l08(void *, void *);
extern void SetDeathBits_us2(void *, int, int);
extern CollisionHit g_collision_hit_l08 NOT_SDA;
extern int g_level_frame_count_l08 MACRO_ADDR;
extern Vec4 g_zero_vector_l08 __attribute__((sda));
extern unsigned char g_mission_flags_l08[] __attribute__((sda));
extern unsigned char g_moby_group_flags[];
extern Moby *g_moby_pool_start_l08 __attribute__((sda));
extern LevelChunks g_level_chunks_l08;
extern unsigned char g_moby_nibble_table[];

extern int g_current_map_index MACRO_ADDR;
extern void sandfly_check_hit(char *);
extern void sandfly_init(char *);
extern void sandfly_tick_timers(char *);
extern int SelectNearestListedMoby(char *, char *, float, float, int, int, int, int);
extern int moby_is_linked_running_2_l08(int);
extern int moby_is_linked_gone_4_l08(int);
extern int moby_is_linked_gone_3_l08(int);
extern int moby_is_linked_running_or_gone_2_l08(int);
extern void STUB_printf(char *, int, int);
extern char g_str_sandfly_debug[];
extern int FastDecTimer(short *);

/* Apply the height gates, dispatch the actor state, and update timers and bounds. */
void sandfly_update_us2(Moby *actor) {
    SandflyVars *vars;
    int ready;
    int condition;
    float local[4];
    float z;
    int mode = g_level_chunks_l08.count;
    if (mode != 0) {
        float height = actor->position[2];
        if (height < g_level_chunks_l08.plane_points[0][2] && g_level_chunks_l08.current == 1) return;
        if (g_level_chunks_l08.plane_points[0][2] < height && g_level_chunks_l08.current == 0) return;
        if (mode == 2) {
            if (g_level_chunks_l08.plane_points[1][2] < height && g_level_chunks_l08.current == 1) return;
            if (height < g_level_chunks_l08.plane_points[1][2] && g_level_chunks_l08.current == mode) return;
        }
    }
    vars = actor->pvars;
    if (g_hero.state.current == HERO_STATE_STAND_STILL) {
        actor->in_view = 0;
        actor->flags |= 1;
        return;
    }
    if ((actor->flags & 1) && actor->state >= SANDFLY_LEAPS) {
        actor->flags &= 0xFFFE;
        actor->in_view = 1;
    }
    sandfly_check_hit(actor);
    switch (actor->state) {
    case SANDFLY_STARTS: {
        int id = vars->moby_index_184;
        if (id != -1) {
            Moby *other = &g_moby_pool_start_l08[id];
            if (other->mission != MISSION_NONE) {
                unsigned short tag = (u16)other->uid;
                if (g_level_checkpoint_l08.mobys.gone[(short)tag] ||
                    ((g_moby_nibble_table[((short)tag >> 1) + (g_current_map_index << 10)] >> ((tag & 1) ? 4 : 0)) & 7)) {
                    unsigned short ownTag = (unsigned short)actor->uid;
                    if ((g_moby_nibble_table[((short)ownTag >> 1) + (g_current_map_index << 10)] >> ((ownTag & 1) ? 4 : 0)) & 7) goto destroy;
                }
            }
        }
        sandfly_init(actor);
        break;
    }
    case SANDFLY_WAITS:
        ready = 0;
        switch (vars->attack_step) {
        case 0:
            if (!math_random_int_below(7)) {
                /* Result 2 is false; normalize this with the other nonzero triggers. */
                condition = SelectNearestListedMoby(actor, (char *)vars + 0x100,
                    (float)vars->plane_list_index, 0.0f,
                    vars->face_box_index_190, vars->edge_box_index_198,
                    vars->zone, -1) ^ 2;
                goto normalize;
            }
            break;
        case 1:
            if (vars->moby_index_180 != -1) ready = moby_is_linked_running_2_l08(vars->moby_index_180) != 0;
            else {
                STUB_printf(g_str_sandfly_debug, actor->oclass, actor->uid);
                vars->attack_step = 0;
            }
            break;
        case 2: condition = actor->command; goto normalize;
        case 3: ready = moby_is_linked_gone_4_l08(vars->moby_index_1AC) != 0; break;
        case 4: ready = moby_is_linked_gone_3_l08(vars->moby_index_180) != 0; break;
        case 5:
            condition = moby_is_linked_running_or_gone_2_l08(vars->moby_index_184);
normalize:
            ready = condition != 0;
            break;
        }
        if (actor->command & 2) ready = 1;
        if (ready) {
            actor->update_dist = vars->update_distance;
            qzero(vars->movement);
            vars->timer = math_random_int_range(0, 180);
            moby_set_state(actor, SANDFLY_WAITS_TO_RISE, -1);
        }
        break;
    case SANDFLY_WAITS_TO_RISE:
        if (FastDecTimer(&vars->timer)) {
            if (actor->next_seq) anim_start_blended(actor, 0, 0, 10);
            actor->in_view = 1;
            actor->flags &= 0xFFFE;
            moby_set_state(actor, SANDFLY_DIGS, 0);
        }
        break;
    case SANDFLY_DIGS:
        z = actor->position[2];
        switch (actor->behavior) {
        case 0: z = vars->ground_z; break;
        case 1: z = vars->lowest_z - 1.7f; break;
        }
        if (flag_set_first_pending(actor)) PlayMobySound(4, 0, actor);
        math_step_value_toward_target(&actor->position[2], z, &vars->movement[2],
                       PER_SEC_SQ(25), PER_SEC_SQ(15), 0.5f);
        if (moby_get_anim_value(actor) < 12.0f) {
            qcopy(local, actor->position);
            local[2] = vars->lowest_z;
            part_spawn_dust_burst(actor, local, 3, 1.0f, 1.5f, 0.5f, 0.0f, 0.1f, 0.8f);
        }
        if (math_fabs(actor->position[2] - z) < 0.2f) {
            switch (actor->behavior) {
            case 0:
                actor->flags |= 0x1000;
                if (actor->next_seq != 3) anim_start_blended(actor, 3, 0, 3);
                vars->timer = math_random_int_range(180, 360);
                moby_set_state(actor, SANDFLY_TAKES_OFF, -1);
                break;
            case 1:
                actor->flags &= 0xEFFF;
                if (actor->next_seq != 1) anim_start_blended(actor, 1, 0, 3);
                vars->timer = 0;
                actor->in_view = 0;
                actor->flags |= 1;
                moby_set_state(actor, SANDFLY_WAITS, -1);
                break;
            }
        }
        break;
    case SANDFLY_LEAPS:
        FastVecAdd(actor->position, actor->position, vars->movement);
        vars->movement[2] -= PER_SEC_SQ(9.8f);
        actor->position[2] += 0.75f;
        if (coll_test_point(actor->position, 0.75f, 0, actor)) {
            if ((char *)g_collision_hit_l08.moby == 0 || (g_collision_hit_l08.moby->oclass) != 0x945) {
                if (actor->next_seq != 3) anim_start_blended(actor, 3, 0, 3);
                vars->timer = math_random_int_range(180, 360);
                moby_set_state(actor, SANDFLY_TAKES_OFF, -1);
            }
        }
        if (vars->movement[2] < 0 || actor->state_time > 240) {
            if (actor->next_seq != 3) anim_start_blended(actor, 3, 0, 3);
            vars->timer = math_random_int_range(180, 360);
            moby_set_state(actor, SANDFLY_TAKES_OFF, -1);
        }
        actor->position[2] -= 0.75f;
        vars->movement[2] -= PER_SEC_SQ(9.8f);
        if (actor->position[2] < vars->lowest_z)
            actor->position[2] = vars->lowest_z;
        break;
    case SANDFLY_TAKES_OFF: {
        float angle = vars->angle;
        float phase;
        if (actor->state_time == 0 || g_level_frame_count_l08 % 50 == actor->uid % 50) {
            if (angle > 0.0f) angle = math_random_float_range(0.2f, 0.5f) * -(PI / 2);
            else angle = math_random_float_range(0.2f, 0.5f) * (PI / 2);
        }
        vars->offset_x = FastCos(FastAddRotations(actor->rot[2], angle)) * 2.0f;
        vars->offset_y = FastSin(FastAddRotations(actor->rot[2], angle)) * 2.0f;
        vars->unk_168 = 0;
        FastVecAdd(&vars->offset_x, &vars->offset_x, actor->position);
        phase = math_wrap_angle_to_pi(IntToFloat(g_level_frame_count_l08) * 0.025f);
        sandfly_pick_flight_target(actor);
        if (sandfly_move_toward_target(actor, 360.0f, 180.0f, 560.0f, 20.0f, 0.0f, 16.0f,
                              vars->goal[3] + 1.7f + 1.0f + FastSin(phase), -2.0f))
            angle *= 1.025f;
        vars->angle = angle;
        if (vars->timer == 0) {
            if (actor->next_seq != 1) anim_start_blended(actor, 1, 0, 3);
            moby_set_state(actor, SANDFLY_WANDERS, 0);
        }
        break;
    }
    case SANDFLY_WANDERS:
        switch (actor->behavior) {
        case 0:
            if (vars->timer == 0) {
                vars->timer = math_random_int_range(30, 90);
                if (vars->timer >= 7 && actor->next_seq != 3)
                    anim_start_blended(actor, 3, 0, 3);
                moby_set_state(actor, SANDFLY_WANDERS, 1);
            }
            break;
        case 1:
            sandfly_move_toward_target(actor, 120.0f, 360.0f, 120.0f, 30.0f, 0.0f, 8.0f,
                              vars->goal[3] + 1.7f, 1.0f);
            if (vars->timer == 0) {
                sandfly_pick_random_target(actor);
                vars->timer = math_random_int_range(0, 0);
                if (vars->timer >= 7 && actor->next_seq != 1)
                    anim_start_blended(actor, 1, 0, 3);
                moby_set_state(actor, SANDFLY_WANDERS, 0);
            }
            break;
        case 2:
            qcopy(&vars->offset_x, vars->goal);
            if (sandfly_move_toward_target(actor, 120.0f, 360.0f, 120.0f, 30.0f, 0.0f, 8.0f,
                                  vars->goal[3] + 1.7f, 1.0f) & 8) {
                if (actor->next_seq != 2) anim_start_blended(actor, 2, 0, 10);
                moby_set_state(actor, SANDFLY_DIGS, 1);
            }
            break;
        }
        if (SelectNearestListedMoby(actor, (char *)vars + 0x100, (float)actor->draw_dist, 0.0f,
                             vars->face_box_index_19C, vars->edge_box_index_1A4, vars->fly_zone, -1) != 2) {
            if (!math_random_int_below(9)) {
                vars->life = math_random_int_range(300, 360);
                moby_set_state(actor, SANDFLY_HUNTS, 0);
            }
        } else if (actor->state == SANDFLY_WANDERS && vars->has_landed == 0) {
            moby_set_state(actor, SANDFLY_WANDERS, 2);
        }
        break;
    case SANDFLY_HUNTS:
        switch (actor->behavior) {
        case 0:
            if (vars->timer == 0) {
                vars->timer = math_random_int_range(30, 90);
                if (vars->timer >= 7 && actor->next_seq != 3)
                    anim_start_blended(actor, 3, 0, 3);
                moby_set_state(actor, SANDFLY_HUNTS, 1);
            }
            break;
        case 1:
            if (sandfly_move_toward_target(actor, 250.0f, 180.0f, 250.0f, 32.0f, 0.1f, 13.0f,
                                  vars->goal[3] + 1.7f, 1.0f) & 8)
                vars->timer = 0;
            if (vars->timer == 0) {
                sandfly_pick_random_target(actor);
                vars->timer = math_random_int_range(0, 0);
                if (vars->timer >= 7 && actor->next_seq != 1)
                    anim_start_blended(actor, 1, 0, 3);
                moby_set_state(actor, SANDFLY_HUNTS, 0);
            }
            break;
        }
        if (SelectNearestListedMoby(actor, (char *)vars + 0x100, (float)actor->draw_dist, (float)vars->plane_list_index,
                             vars->face_box_index_19C, vars->edge_box_index_1A4, vars->fly_zone, -1) == 2 ||
            g_hero.state.current == HERO_STATE_RIDE || g_hero.state.control_mode == HERO_MODE_SWIM ||
            g_hero.state.control_mode == HERO_MODE_WATER_SURFACE) {
            vars->attack_kind = 2;
            if (vars->life == 0) moby_set_state(actor, SANDFLY_WANDERS, 0);
        } else if (*(int *)vars->group_count < 3 && vars->attack_delay == 0 &&
                    vec_distance_xy(actor->position, vars->home) < 12.0f) {
            vars->unk_18C = 1;
            qcopy(&vars->offset_x, vars->home);
            moby_set_state(actor, SANDFLY_ATTACKS, 0);
            ++*(int *)vars->group_count;
        }
        break;
    case SANDFLY_ATTACKS: {
        qcopy(&vars->offset_x, vars->home);
        switch (actor->behavior) {
        case 0:
            sandfly_move_toward_target(actor, 260.0f, 180.0f, 270.0f, 32.0f, 0.15f, 8.0f, 0.4f, 0.5f);
            if (vec_distance_xy(actor->position, vars->home) < 1.5f &&
                math_fabs(actor->position[2] - vars->home[2]) < 1.1f) {
                if (actor->next_seq != 4) anim_start_blended(actor, 4, 0, 3);
                moby_set_state(actor, SANDFLY_ATTACKS, 1);
            }
            break;
        case 1:
            sandfly_move_toward_target(actor, 260.0f, 180.0f, 270.0f, 32.0f, 0.15f, 8.0f, 0.3f, 0.5f);
            moby_set_state(actor, SANDFLY_ATTACKS, 2);
            break;
        case 2:
            if (actor->seq == 4) {
                if (moby_get_anim_value(actor) > 19.5f && moby_get_anim_value(actor) < 29.0f) {
                    moby_transform_joint_to_world(actor, 1, local);
                    coll_sweep_from_object(actor, local, 0.5f, (float)vars->info.damage, 1.0f, 1, 0, 1, 0);
                }
                if (actor->anim_flags & 2) {
                    vars->timer = 120;
                    vars->attack_delay = math_random_int_range(180, 260);
                    if (actor->next_seq != 1) anim_start_blended(actor, 1, 0, 3);
                    moby_set_state(actor, SANDFLY_ATTACKS, 3);
                }
            }
            break;
        case 3:
            sandfly_move_toward_target(actor, 260.0f, 180.0f, 270.0f, 32.0f, 0.15f, 8.0f, 0.3f, 0.5f);
            if (FastDecTimer(&vars->timer)) {
                if (vec_distance_xy(actor->position, vars->home) < 1.5f &&
                    math_fabs(actor->position[2] - vars->home[2]) < 1.1f) {
                    if (actor->next_seq != 4) anim_start_blended(actor, 4, 0, 3);
                    moby_set_state(actor, SANDFLY_ATTACKS, 1);
                } else {
                    qcopy(&vars->offset_x, vars->home);
                    moby_set_state(actor, SANDFLY_ATTACKS, 0);
                }
            }
            break;
        }
        if (SelectNearestListedMoby(actor, (char *)vars + 0x100, (float)actor->draw_dist, (float)vars->plane_list_index,
                             vars->face_box_index_19C, vars->edge_box_index_1A4, vars->fly_zone, -1) == 2 ||
            g_hero.state.current == HERO_STATE_RIDE || g_hero.state.control_mode == HERO_MODE_SWIM ||
            g_hero.state.control_mode == HERO_MODE_WATER_SURFACE) {
            snd_stop_queued(actor);
            if (vars->life != 0) {
                vars->timer = 0;
                if (actor->next_seq != 3) anim_start_blended(actor, 3, 0, 3);
                moby_set_state(actor, SANDFLY_WANDERS, 0);
            } else {
                FastVecSub(&vars->offset_x, actor->position, &vars->offset_x);
                FastVecAdd(&vars->offset_x, &vars->offset_x, actor->position);
                vec_scale_to_length(&vars->offset_x, &vars->offset_x, 5.0f);
                sandfly_pick_flight_target(actor);
                sandfly_move_toward_target(actor, 260.0f, 180.0f, 270.0f, 32.0f, 0.15f, 8.0f, 0.3f, 0.5f);
                vars->timer = 0;
                if (actor->next_seq != 3) anim_start_blended(actor, 3, 0, 3);
                vars->attack_delay = math_random_int_range(180, 260);
                moby_set_state(actor, SANDFLY_HUNTS, 0);
            }
        }
        break;
    }
    case SANDFLY_IS_HIT: {
        int result;
        ++vars->stuck_frames;
        if (flag_set_first_pending(actor)) PlayMobySound(0, 0, actor);
        result = moby_dispatch_action_by_kind(actor, &vars->reaction.fade.timer);
        if (result & 1) {
            moby_set_state(actor, SANDFLY_DIES, -1);
        } else if ((result & 2) || vars->stuck_frames > 360) {
            vars->reaction.phase = 2;
            if (actor->next_seq != 1) anim_start_blended(actor, 1, 0, 3);
            vars->stuck_frames = 0;
            qzero(vars->movement);
            if (vars->info.health <= 0.0f) moby_set_state(actor, SANDFLY_DIES, -1);
            else moby_set_state(actor, SANDFLY_HUNTS, 0);
        }
        break;
    }
    case SANDFLY_DIES: {
        u16 tag;
        int kind;
        u32 bits;
        if (flag_set_first_pending(actor)) PlayMobySound(1, 0, actor);
        part_spawn_ground_sparkles(actor);
        part_spawn_spark_shower_l08(actor, &g_zero_vector_l08);
        SpawnExplosionEffects(actor, vars->movement, 0, 0.0f, 0.0f, 4, 0, 0,
                      2.0f, 1.0f, 9.0f, 1.0f, -1, 0.0f, 0, 0, -1, 1, 0x810001);
        snd_stop_queued(actor);
        SetDeathBits_us2(actor, vars->has_landed == 2 ? 0x1000 : 0, 3);
        g_level_state_l08.mobys.gone[actor->uid] = actor->mission + 2;
        kind = actor->mission;
        if (kind == 255 || (!(g_mission_flags_l08[(u8)kind] & 0x80) &&
                            (g_moby_group_flags[(u8)kind + (g_current_map_index << 4)] & 0x80))) {
            g_level_checkpoint_l08.mobys.gone[actor->uid] = kind + 2;
        }
        tag = ((u16)actor->uid);
        if (tag & 1) {
            bits = g_moby_nibble_table[((s16)tag >> 1) + (g_current_map_index << 10)];
            if (((bits >> 4) & 7) != 7)
                g_moby_nibble_table[((s16)tag >> 1) + (g_current_map_index << 10)] = bits + 0x10;
        } else {
            bits = g_moby_nibble_table[((s16)tag >> 1) + (g_current_map_index << 10)];
            if ((bits & 7) != 7)
                g_moby_nibble_table[((s16)tag >> 1) + (g_current_map_index << 10)] = bits + 1;
        }
destroy:
        DeleteMoby(actor);
        return;
    }
    }
    sandfly_tick_timers(actor);
    if (actor->position[0] < 20.0f || 1003.0f < actor->position[0] ||
        actor->position[1] < 20.0f || 1003.0f < actor->position[1] ||
        actor->position[2] < 20.0f || 1003.0f < actor->position[2]) DeleteMoby(actor);
}
