#include "names.h"
/* func_US2_L08_00424F74, the USA v2.00 copy of func_L08_00423970: the same C, with a new test of game
   state 0x6F after the height gates, a new clear of the 0x34 bit on actors in state 4 and above, and
   the destroy path calling func_US2_002A7AA8 for func_002A6C58, with flag 0x1000 when the 0x18A byte is 2. */
#include "common.h"
#include "pvars/sandfly.h"
#include "structs/moby.h"


extern float math_fabs(float);
extern float moby_get_anim_value(void *);
extern int flag_set_first_pending(void *);
extern int PlayMobySound(int, int, void *);
extern float math_step_value_toward_target(void *, float, void *, float, float, float);
extern void part_spawn_dust_burst(void *, void *, int, float, float, float, float, float, float);
extern void FastVecAdd(void *, void *, void *);
extern int coll_test_point(void *, float, int, void *);
extern float math_random_float_range(float, float);
extern float FastAddRotations(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern float IntToFloat(int);
extern float math_wrap_angle_to_pi(float);
extern void sandfly_pick_flight_target(void *);
extern int sandfly_move_toward_target(void *, float, float, float, float, float, float, float, float);
extern void sandfly_pick_random_target(void *);
extern float vec_distance_xy(void *, void *);
extern int coll_sweep_from_object(void *, void *, float, float, float, int, int, int, int);
extern void snd_stop_queued(void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern int moby_dispatch_action_by_kind(void *, void *);
extern void part_spawn_ground_sparkles(void *);
extern void part_l08_spawn_spark_shower(void *, void *);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern void SetDeathBits_us2(void *, int, int);
extern char *g_hero_moby_target NOT_SDA;
extern int g_frame_l08_counter MACRO_ADDR;
extern struct { char pad[0x2294]; int state; int pad2298; int secondaryState; } g_hero;
extern char g_str_effect_name[] __attribute__((sda));
extern struct { char pad[0x464]; u8 flags[0]; } g_moby_spawn_state_flags_a;
extern unsigned char g_moby_state_flags[] __attribute__((sda));
extern unsigned char g_moby_group_flags[];
extern s32 g_moby_array __attribute__((sda));
typedef struct {
    int state;
    char pad04[8];
    int mode;
    char pad10[0x18];
    float height;
    char pad2C[0xC];
    float second_height;
} HeightGate;
extern HeightGate g_init_context;
extern struct { char pad[0x464]; u8 flags[0]; } g_moby_spawn_state_flags_b;
extern unsigned char g_moby_nibble_table[];

extern int g_current_map_index MACRO_ADDR;
extern void sandfly_check_hit(char *);
extern void sandfly_init(char *);
extern void sandfly_tick_timers(char *);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern int SelectNearestListedMoby(char *, char *, float, float, int, int, int, int);
extern int moby_l08_is_linked_running_2(int);
extern int moby_l08_is_linked_gone_4(int);
extern int moby_l08_is_linked_gone_3(int);
extern int moby_l08_is_linked_running_or_gone_2(int);
extern void STUB_printf(char *, int, int);
extern char g_str_sandfly_debug[];
extern int FastDecTimer(short *);
extern void anim_start_blended(char *, int, int, int);
extern void moby_set_state(char *, int, int);
extern void DeleteMoby(char *);

/* Apply the height gates, dispatch the actor state, and update timers and bounds. */
void sandfly_update_us2(Moby *actor) {
    SandflyVars *p;
    int ready;
    int condition;
    float local[4];
    float z;
    int mode = g_init_context.mode;
    if (mode != 0) {
        float height = actor->position[2];
        if (height < g_init_context.height && g_init_context.state == 1) return;
        if (g_init_context.height < height && g_init_context.state == 0) return;
        if (mode == 2) {
            if (g_init_context.second_height < height && g_init_context.state == 1) return;
            if (height < g_init_context.second_height && g_init_context.state == mode) return;
        }
    }
    p = actor->pvars;
    if (g_hero.state == 0x6F) {
        actor->in_view = 0;
        actor->flags |= 1;
        return;
    }
    if ((actor->flags & 1) && actor->state >= 4) {
        actor->flags &= 0xFFFE;
        actor->in_view = 1;
    }
    sandfly_check_hit(actor);
    switch (actor->state) {
    case 0: {
        int id = p->moby_index_184;
        if (id != -1) {
            Moby *other = (char *)g_moby_array + (id << 8);
            if (other->mission != MISSION_NONE) {
                unsigned short tag = (u16)other->uid;
                if (g_moby_spawn_state_flags_b.flags[(short)tag] ||
                    ((g_moby_nibble_table[((short)tag >> 1) + (g_current_map_index << 10)] >> ((tag & 1) ? 4 : 0)) & 7)) {
                    unsigned short own_tag = (unsigned short)actor->uid;
                    if ((g_moby_nibble_table[((short)own_tag >> 1) + (g_current_map_index << 10)] >> ((own_tag & 1) ? 4 : 0)) & 7) goto destroy;
                }
            }
        }
        sandfly_init(actor);
        break;
    }
    case 1:
        ready = 0;
        switch (p->attack_step) {
        case 0:
            if (!math_random_int_below(7)) {
                /* Result 2 is false; normalize this with the other nonzero triggers. */
                condition = SelectNearestListedMoby(actor, (char *)p + 0x100,
                    (float)p->plane_list_index, 0.0f,
                    p->face_box_index_190, p->edge_box_index_198,
                    p->zone, -1) ^ 2;
                goto normalize;
            }
            break;
        case 1:
            if (p->moby_index_180 != -1) ready = moby_l08_is_linked_running_2(p->moby_index_180) != 0;
            else {
                STUB_printf(g_str_sandfly_debug, actor->oclass, actor->uid);
                p->attack_step = 0;
            }
            break;
        case 2: condition = actor->command; goto normalize;
        case 3: ready = moby_l08_is_linked_gone_4(p->moby_index_1AC) != 0; break;
        case 4: ready = moby_l08_is_linked_gone_3(p->moby_index_180) != 0; break;
        case 5:
            condition = moby_l08_is_linked_running_or_gone_2(p->moby_index_184);
normalize:
            ready = condition != 0;
            break;
        }
        if (actor->command & 2) ready = 1;
        if (ready) {
            actor->update_dist = p->update_distance;
            qzero(p->movement);
            p->timer = math_random_int_range(0, 180);
            moby_set_state(actor, 3, -1);
        }
        break;
    case 3:
        if (FastDecTimer((short *)&p->timer)) {
            if (actor->next_seq) anim_start_blended(actor, 0, 0, 10);
            actor->in_view = 1;
            actor->flags &= 0xFFFE;
            moby_set_state(actor, 2, 0);
        }
        break;
    case 2:
        z = (actor->position[2]);
        switch ((actor->behavior)) {
        case 0: z = (p->ground_z); break;
        case 1: z = (p->lowest_z) - 1.7f; break;
        }
        if (flag_set_first_pending(actor)) PlayMobySound(4, 0, actor);
        math_step_value_toward_target(&actor->position[2], z, &p->movement[2],
                       0.0069444444961845875f, 0.004166666883975267f, 0.5f);
        if (moby_get_anim_value(actor) < 12.0f) {
            qcopy(local, actor->position);
            local[2] = (p->lowest_z);
            part_spawn_dust_burst(actor, local, 3, 1.0f, 1.5f, 0.5f, 0.0f, 0.1f, 0.8f);
        }
        if (math_fabs((actor->position[2]) - z) < 0.2f) {
            switch ((actor->behavior)) {
            case 0:
                (actor->flags) |= 0x1000;
                if ((actor->next_seq) != 3) anim_start_blended(actor, 3, 0, 3);
                (p->timer) = math_random_int_range(180, 360);
                moby_set_state(actor, 5, -1);
                break;
            case 1:
                (actor->flags) &= 0xEFFF;
                if ((actor->next_seq) != 1) anim_start_blended(actor, 1, 0, 3);
                (p->timer) = 0;
                (actor->in_view) = 0;
                (actor->flags) |= 1;
                moby_set_state(actor, 1, -1);
                break;
            }
        }
        break;
    case 4:
        FastVecAdd(actor->position, actor->position, p->movement);
        (p->movement[2]) -= 0.0027222223579883575f;
        (actor->position[2]) += 0.75f;
        if (coll_test_point(actor->position, 0.75f, 0, actor)) {
            if (g_hero_moby_target == 0 || (*(s16 *)(g_hero_moby_target + 0xAA)) != 0x945) {
                if ((actor->next_seq) != 3) anim_start_blended(actor, 3, 0, 3);
                (p->timer) = math_random_int_range(180, 360);
                moby_set_state(actor, 5, -1);
            }
        }
        if ((p->movement[2]) < 0 || (actor->state_time) > 240) {
            if ((actor->next_seq) != 3) anim_start_blended(actor, 3, 0, 3);
            (p->timer) = math_random_int_range(180, 360);
            moby_set_state(actor, 5, -1);
        }
        (actor->position[2]) -= 0.75f;
        (p->movement[2]) -= 0.0027222223579883575f;
        if ((actor->position[2]) < (p->lowest_z))
            (actor->position[2]) = (p->lowest_z);
        break;
    case 5: {
        float angle = (p->angle);
        float phase;
        if ((actor->state_time) == 0 || g_frame_l08_counter % 50 == (actor->uid) % 50) {
            if (angle > 0.0f) angle = math_random_float_range(0.2f, 0.5f) * -1.5707963705062866f;
            else angle = math_random_float_range(0.2f, 0.5f) * 1.5707963705062866f;
        }
        (p->offset_x) = FastCos(FastAddRotations((actor->rot[2]), angle)) * 2.0f;
        (p->offset_y) = FastSin(FastAddRotations((actor->rot[2]), angle)) * 2.0f;
        (p->unk_168) = 0;
        FastVecAdd(&p->offset_x, &p->offset_x, actor->position);
        phase = math_wrap_angle_to_pi(IntToFloat(g_frame_l08_counter) * 0.025f);
        sandfly_pick_flight_target(actor);
        if (sandfly_move_toward_target(actor, 360.0f, 180.0f, 560.0f, 20.0f, 0.0f, 16.0f,
                              (p->goal[3]) + 1.7f + 1.0f + FastSin(phase), -2.0f))
            angle *= 1.025f;
        (p->angle) = angle;
        if ((p->timer) == 0) {
            if ((actor->next_seq) != 1) anim_start_blended(actor, 1, 0, 3);
            moby_set_state(actor, 6, 0);
        }
        break;
    }
    case 6:
        switch ((actor->behavior)) {
        case 0:
            if ((p->timer) == 0) {
                (p->timer) = math_random_int_range(30, 90);
                if ((p->timer) >= 7 && (actor->next_seq) != 3)
                    anim_start_blended(actor, 3, 0, 3);
                moby_set_state(actor, 6, 1);
            }
            break;
        case 1:
            sandfly_move_toward_target(actor, 120.0f, 360.0f, 120.0f, 30.0f, 0.0f, 8.0f,
                              (p->goal[3]) + 1.7f, 1.0f);
            if ((p->timer) == 0) {
                sandfly_pick_random_target(actor);
                (p->timer) = math_random_int_range(0, 0);
                if ((p->timer) >= 7 && (actor->next_seq) != 1)
                    anim_start_blended(actor, 1, 0, 3);
                moby_set_state(actor, 6, 0);
            }
            break;
        case 2:
            qcopy(&p->offset_x, p->goal);
            if (sandfly_move_toward_target(actor, 120.0f, 360.0f, 120.0f, 30.0f, 0.0f, 8.0f,
                                  (p->goal[3]) + 1.7f, 1.0f) & 8) {
                if ((actor->next_seq) != 2) anim_start_blended(actor, 2, 0, 10);
                moby_set_state(actor, 2, 1);
            }
            break;
        }
        if (SelectNearestListedMoby(actor, (char *)p + 0x100, (float)(actor->draw_dist), 0.0f,
                             (p->face_box_index_19C), (p->edge_box_index_1A4), (p->fly_zone), -1) != 2) {
            if (!math_random_int_below(9)) {
                (p->life) = math_random_int_range(300, 360);
                moby_set_state(actor, 7, 0);
            }
        } else if ((actor->state) == 6 && (p->has_landed) == 0) {
            moby_set_state(actor, 6, 2);
        }
        break;
    case 7:
        switch ((actor->behavior)) {
        case 0:
            if ((p->timer) == 0) {
                (p->timer) = math_random_int_range(30, 90);
                if ((p->timer) >= 7 && (actor->next_seq) != 3)
                    anim_start_blended(actor, 3, 0, 3);
                moby_set_state(actor, 7, 1);
            }
            break;
        case 1:
            if (sandfly_move_toward_target(actor, 250.0f, 180.0f, 250.0f, 32.0f, 0.1f, 13.0f,
                                  (p->goal[3]) + 1.7f, 1.0f) & 8)
                (p->timer) = 0;
            if ((p->timer) == 0) {
                sandfly_pick_random_target(actor);
                (p->timer) = math_random_int_range(0, 0);
                if ((p->timer) >= 7 && (actor->next_seq) != 1)
                    anim_start_blended(actor, 1, 0, 3);
                moby_set_state(actor, 7, 0);
            }
            break;
        }
        if (SelectNearestListedMoby(actor, (char *)p + 0x100, (float)(actor->draw_dist), (float)(p->plane_list_index),
                             (p->face_box_index_19C), (p->edge_box_index_1A4), (p->fly_zone), -1) == 2 ||
            g_hero.state == 0x31 || g_hero.secondaryState == 0x11 ||
            g_hero.secondaryState == 0x12) {
            (p->attack_kind) = 2;
            if ((p->life) == 0) moby_set_state(actor, 6, 0);
        } else if (*(int *)p->group_count < 3 && (p->attack_delay) == 0 &&
                    vec_distance_xy(actor->position, p->home) < 12.0f) {
            (p->unk_18C) = 1;
            qcopy(&p->offset_x, p->home);
            moby_set_state(actor, 8, 0);
            ++*(int *)p->group_count;
        }
        break;
    case 8: {
        qcopy(&p->offset_x, p->home);
        switch ((actor->behavior)) {
        case 0:
            sandfly_move_toward_target(actor, 260.0f, 180.0f, 270.0f, 32.0f, 0.15f, 8.0f, 0.4f, 0.5f);
            if (vec_distance_xy(actor->position, p->home) < 1.5f &&
                math_fabs((actor->position[2]) - (p->home[2])) < 1.1f) {
                if ((actor->next_seq) != 4) anim_start_blended(actor, 4, 0, 3);
                moby_set_state(actor, 8, 1);
            }
            break;
        case 1:
            sandfly_move_toward_target(actor, 260.0f, 180.0f, 270.0f, 32.0f, 0.15f, 8.0f, 0.3f, 0.5f);
            moby_set_state(actor, 8, 2);
            break;
        case 2:
            if ((actor->seq) == 4) {
                if (moby_get_anim_value(actor) > 19.5f && moby_get_anim_value(actor) < 29.0f) {
                    moby_transform_joint_to_world(actor, 1, local);
                    coll_sweep_from_object(actor, local, 0.5f, (float)(p->info.damage), 1.0f, 1, 0, 1, 0);
                }
                if ((actor->anim_flags) & 2) {
                    (p->timer) = 120;
                    (p->attack_delay) = math_random_int_range(180, 260);
                    if ((actor->next_seq) != 1) anim_start_blended(actor, 1, 0, 3);
                    moby_set_state(actor, 8, 3);
                }
            }
            break;
        case 3:
            sandfly_move_toward_target(actor, 260.0f, 180.0f, 270.0f, 32.0f, 0.15f, 8.0f, 0.3f, 0.5f);
            if (FastDecTimer((s16 *)&p->timer)) {
                if (vec_distance_xy(actor->position, p->home) < 1.5f &&
                    math_fabs((actor->position[2]) - (p->home[2])) < 1.1f) {
                    if ((actor->next_seq) != 4) anim_start_blended(actor, 4, 0, 3);
                    moby_set_state(actor, 8, 1);
                } else {
                    qcopy(&p->offset_x, p->home);
                    moby_set_state(actor, 8, 0);
                }
            }
            break;
        }
        if (SelectNearestListedMoby(actor, (char *)p + 0x100, (float)(actor->draw_dist), (float)(p->plane_list_index),
                             (p->face_box_index_19C), (p->edge_box_index_1A4), (p->fly_zone), -1) == 2 ||
            g_hero.state == 0x31 || g_hero.secondaryState == 0x11 ||
            g_hero.secondaryState == 0x12) {
            snd_stop_queued(actor);
            if ((p->life) != 0) {
                (p->timer) = 0;
                if ((actor->next_seq) != 3) anim_start_blended(actor, 3, 0, 3);
                moby_set_state(actor, 6, 0);
            } else {
                FastVecSub(&p->offset_x, actor->position, &p->offset_x);
                FastVecAdd(&p->offset_x, &p->offset_x, actor->position);
                vec_scale_to_length(&p->offset_x, &p->offset_x, 5.0f);
                sandfly_pick_flight_target(actor);
                sandfly_move_toward_target(actor, 260.0f, 180.0f, 270.0f, 32.0f, 0.15f, 8.0f, 0.3f, 0.5f);
                (p->timer) = 0;
                if ((actor->next_seq) != 3) anim_start_blended(actor, 3, 0, 3);
                (p->attack_delay) = math_random_int_range(180, 260);
                moby_set_state(actor, 7, 0);
            }
        }
        break;
    }
    case 9: {
        int result;
        ++(*(u16 *)&p->stuck_frames);
        if (flag_set_first_pending(actor)) PlayMobySound(0, 0, actor);
        result = moby_dispatch_action_by_kind(actor, &p->reaction.fade.timer);
        if (result & 1) {
            moby_set_state(actor, 10, -1);
        } else if ((result & 2) || (p->stuck_frames) > 360) {
            (p->reaction.phase) = 2;
            if ((actor->next_seq) != 1) anim_start_blended(actor, 1, 0, 3);
            (p->stuck_frames) = 0;
            qzero(p->movement);
            if ((p->info.health) <= 0.0f) moby_set_state(actor, 10, -1);
            else moby_set_state(actor, 7, 0);
        }
        break;
    }
    case 10: {
        u16 tag;
        int kind;
        u32 bits;
        if (flag_set_first_pending(actor)) PlayMobySound(1, 0, actor);
        part_spawn_ground_sparkles(actor);
        part_l08_spawn_spark_shower(actor, g_str_effect_name);
        SpawnExplosionEffects(actor, p->movement, 0, 0.0f, 0.0f, 4, 0, 0,
                      2.0f, 1.0f, 9.0f, 1.0f, -1, 0.0f, 0, 0, -1, 1, 0x810001);
        snd_stop_queued(actor);
        SetDeathBits_us2(actor, (p->has_landed) == 2 ? 0x1000 : 0, 3);
        g_moby_spawn_state_flags_a.flags[(actor->uid)] = (actor->mission) + 2;
        kind = (actor->mission);
        if (kind == 255 || (!(g_moby_state_flags[(u8)kind] & 0x80) &&
                            (g_moby_group_flags[(u8)kind + (g_current_map_index << 4)] & 0x80))) {
            g_moby_spawn_state_flags_b.flags[(actor->uid)] = kind + 2;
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
