#include "names.h"
/* func_L04_0044DB18: the Barlow beast state machine (10,064 bytes, US and US2;
 * absent from PAL). Both switches are written in retail case-body order. Callee
 * prototypes follow their matched callers: argument registers are loaded in
 * parameter order, so func_002A7EA0 takes its int after the four floats and
 * func_002A8C28 its three floats before the three ints, and func_002B60B0
 * returns nothing (an unused return value moves local-alloc choices).
 */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowTribesmanVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x2];
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u8 pad_28[0xE8];
    /* 0x110 */ f32 wander[4];
    /* 0x120 */ u8 pad_120[0xC];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ u8 pad_130[0x34];
    /* 0x164 */ f32 unk_164;
    /* 0x168 */ u8 pad_168[0xC];
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ s32 unk_178;
    /* 0x17C */ u8 pad_17C[0xB4];
    /* 0x230 */ f32 unk_230;
    /* 0x234 */ f32 unk_234;
    /* 0x238 */ u8 pad_238[0x8];
    /* 0x240 */ void *unk_240;
    /* 0x244 */ u8 pad_244[0x14];
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 unk_25C;
    /* 0x260 */ u8 pad_260[0x10];
    /* 0x270 */ s16 unk_270;
    /* 0x272 */ u8 pad_272[0x2];
    /* 0x274 */ s16 unk_274;
    /* 0x276 */ s16 unk_276;
    /* 0x278 */ u8 pad_278[0x4];
    /* 0x27C */ s32 unk_27C;
    /* 0x280 */ u8 pad_280[0x4];
    /* 0x284 */ void *linked;
    /* 0x288 */ void *unk_288;
    /* 0x28C */ u8 pad_28C[0x4];
    /* 0x290 */ void *unk_290;
    /* 0x294 */ s32 timer;
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ s32 unk_29C;
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ f32 margin;
    /* 0x2AC */ void *child;
    /* 0x2B0 */ u8 pad_2B0[0xC];
    /* 0x2BC */ f32 unk_2BC;
    /* 0x2C0 */ u8 pad_2C0[0x68];
    /* 0x328 */ f32 turn;
    /* 0x32C */ u8 pad_32C[0x21C];
    /* 0x548 */ s32 unk_548;
    /* 0x54C */ u8 pad_54C[0x14];
    /* 0x560 */ s32 unk_560;
    /* 0x564 */ s32 unk_564;
    /* 0x568 */ u8 pad_568[0x4];
    /* 0x56C */ void *unk_56C;
    /* 0x570 */ s32 unk_570;
    /* 0x574 */ s32 unk_574;
    /* 0x578 */ s32 unk_578;
} BarlowTribesmanVars;

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } BeastVector;
typedef struct {
    u8 reserved00[0x18]; u8 enabled, count, kind; u8 reserved1B[0x65]; u8 payload[1];
} DispatchContext;
extern u8 g_tribesman_flag[];
extern u8 *g_route_path_table[];
extern u16 *g_moby_l04_group_lists[];
extern u8 *g_moby_l04_pool __attribute__((sda));
extern int g_tribesman_group_limit __attribute__((sda));
extern int tribesman_update_common(u8 *);
extern int flag_set_second_pending(u8 *);
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern float math_fabs(float);
extern int fast_dec_word_timer(void *);
extern void anim_start_blended(u8 *, int, int, int);
extern int math_random_int_range(int, int), math_random_int_below(int);
extern void moby_set_state(u8 *, u8, int);
extern float vec_distance_xy(void *, void *), fast_arc_tan(float, float);
extern int path_set_follower_nodes(void *, void *, int, int);
extern int moby_step_controller(void *, void *, float);
extern u32 moby_dispatch_action_by_kind(void *, DispatchContext *);
extern void moby_copy_joint_transform_to_object(void *, void *, int, int);
extern void part_spawn_explosion_with_sparks(void *, void *, int, float, float);
extern void DeleteMoby(void *);
extern int linked_part_consume_timer(char *);
extern void func_002A0F48(void *), euler_rotation_basis(void *, void *);
extern float moby_get_anim_value(char *), coll_probe_ground_height_below(void *, int, float);
extern float FastCos(float), FastSin(float);
extern void FastVecAdd(void *, void *, void *);
extern void SetDeathBits(void *, int, int);
extern void part_queue_moby_for_glow(void *, unsigned int, void (*)(void *));
extern int moby_move_over_ground(void *, void *, void *, float, float, float, float, int);
extern float ApproachValue(float *, float, float);
extern void enemy_update_wander_heading(void *, void *, void *);
extern float fast_subtract_rotations(float, float), FastDiffRots(float, float);
extern int flag_is_third_pending_set(u8 *), path_follow_nodes(char *, char *), moby_count_group_not_in_state(int, int);
extern u8 *moby_find_linked_object(u8 *);
struct family_27f9_object;
extern float moby_turn_toward_position(struct family_27f9_object *, float *, float *, float, float, float);
extern int moby_l01_turn_toward_target(char *, char *);
extern int enemy_walk_toward_target(u8 *, void *, float, float, float, float);
extern int moby_turn_toward_target_and_step(char *, float *, float);
extern int coll_sweep_from_object(void *, void *, int, float, float, float, int, int, int);
extern void enemy_tick_timers_blend(char *);

/* Updates the beast's rider mode, route following and close-range action states. */
/* Per-frame update for the Tribesman (moby class 4088). */
void tribesman_l04_update(Moby *object)
{
    BeastVector offset, target, lateral;
    BarlowTribesmanVars *state;
    u8 *other, *route;
    Moby *entity;
    u8 *linked;
    u16 *ids;
    float oldHeight = object->position[2];
    float distance, angle, turn, nearest, firstDistance, lastDistance;
    int i, selected, random, animation;
    u32 dispatch;
    state = object->pvars;
    if (tribesman_update_common(object)) { DeleteMoby(object); return; }
    switch (object->behavior) {
    case 0:
        if (flag_set_second_pending(object))
            moby_set_controller_speed_limits(object, 0.0016666667f, 0.05000000447034836f, 0.0011635529808700085f, 0.10471977f);
        if ((state->unk_258 == 1 || (state->unk_560 != 0 && state->unk_274 == 2)) &&
            math_fabs(*(float *)(((u8 *)state->unk_240) + 0x18) - object->position[2]) < 2.0f) {
            if (fast_dec_word_timer((u8 *)state + 0x2B0)) {
                g_tribesman_flag[0] = 1;
                if (state->unk_29C != -1) {
                    if (object->next_seq != 12) anim_start_blended(object, 12, 0, 10);
                    moby_set_state(object, 22, 2);
                } else if (state->unk_2A4 == 1) {
                    if (object->next_seq != 31) anim_start_blended(object, 31, 0, math_random_int_range(10, 20));
                    moby_set_state(object, 17, 2);
                } else {
                    state->unk_2A0 = 1;
                    if (math_random_int_below(3) == 1) {
                        if (object->next_seq != 11) anim_start_blended(object, 11, 0, 10);
                        moby_set_state(object, 17, 3);
                    } else {
                        if (object->next_seq != 12) anim_start_blended(object, 12, 0, 10);
                        moby_set_state(object, 19, 3);
                    }
                }
                goto mode_complete;
            }
        }
        if (state->unk_276 != 0) {
            if (state->unk_570 != -1 && state->unk_574 == 1) {
                if (object->next_seq != 24) anim_start_blended(object, 24, 0, math_random_int_range(5, 15));
                moby_set_state(object, 6, -1);
            } else if (state->unk_570 != -1 && state->unk_574 > 1) {
                if (object->next_seq != 12) anim_start_blended(object, 12, 0, math_random_int_range(5, 15));
                moby_set_state(object, 7, -1);
                moby_set_controller_speed_limits(object, 0.003888888983055949f, 0.11666667461395264f, 0.003393696155399084f, 0.2617994248867035f);
            } else {
                object->behavior = 1;
                if (object->next_seq != 24) anim_start_blended(object, 24, 0, 20);
            }
            if ((u32)((u16)state->unk_274 - 1) < 2 && math_fabs(*(float *)(((u8 *)state->unk_240) + 0x18) - object->position[2]) < 2.0f) {
                if (state->unk_29C != -1) {
                    if (object->next_seq != 12) anim_start_blended(object, 12, 0, 10);
                    moby_set_state(object, 22, 2);
                } else if (state->unk_2A4 == 1) {
                    if (object->next_seq != 31) anim_start_blended(object, 31, 0, math_random_int_range(10, 20));
                    moby_set_state(object, 17, 2);
                } else {
                    state->unk_2A0 = 1;
                    if (object->next_seq != 11) anim_start_blended(object, 11, 0, 10);
                    moby_set_state(object, 17, 3);
                }
            }
            state->unk_276 = 0;
        }
        break;
    case 1:
        if (flag_set_second_pending(object)) {
            moby_set_controller_speed_limits(object, 0.003888888983055949f, 0.11666667461395264f, 0.0011635529808700085f, 0.10471977f);
            state->unk_12C = 6.0f; state->unk_298 = 6.0f;
        }
        if (state->unk_258 != 1 && state->unk_25C != 1) break;
        state->unk_178 &= ~0x10;
        if (state->unk_29C != -1) {
            if (object->next_seq != 12) anim_start_blended(object, 12, 0, 10);
            moby_set_state(object, 22, 2);
            selected = 0; nearest = 100.0f;
            for (i = 0; i < *(int *)g_route_path_table[state->unk_29C]; i++) {
                float d = vec_distance_xy(object->position, g_route_path_table[state->unk_29C] + 0x10 + i * 16);
                if (d < nearest) { nearest = d; selected = i; }
            }
            path_set_follower_nodes(object, g_route_path_table[state->unk_29C], -1, selected);
        } else if (state->unk_2A4 == 1) {
            if (object->next_seq != 12) anim_start_blended(object, 12, 0, 10);
            moby_set_state(object, 21, 2);
        } else {
            state->unk_2A0 = 1;
            if (object->next_seq != 11) anim_start_blended(object, 11, 0, 10);
            moby_set_state(object, 17, 3);
        }
        break;
    case 2:
        if (flag_set_second_pending(object))
            moby_set_controller_speed_limits(object, 0.003888888983055949f, 0.11666667461395264f, 0.0011635529808700085f, 0.10471977293491364f);
        if (state->unk_258 == 1 || state->unk_25C == 1 || state->unk_560 != 0) break;
        random = math_random_int_below(4);
        if (random == 0) {
            if (object->next_seq != 25) anim_start_blended(object, 25, 0, math_random_int_range(10, 20));
        } else if (random == 1) {
            if (object->next_seq != 17) anim_start_blended(object, 17, 0, math_random_int_range(20, 30));
        } else if (random == 2) {
            if (object->next_seq != 30) anim_start_blended(object, 30, 0, math_random_int_range(20, 30));
        } else if (object->next_seq != 24) anim_start_blended(object, 24, 0, math_random_int_range(20, 30));
        moby_set_state(object, 12, 1);
        break;
    case 4:
        if (state->unk_20 > 0.0f) {
            u8 *position = object->position;
            angle = fast_arc_tan(*(float *)(((u8 *)state->unk_240) + 0x10) - object->position[0], *(float *)(((u8 *)state->unk_240) + 0x14) - object->position[1]);
            moby_step_controller(object, position, angle);
        }
        dispatch = moby_dispatch_action_by_kind(object, (DispatchContext *)((u8 *)state + 0x60));
        if (dispatch & 1) { SetDeathBits(object, 0, 3); part_queue_moby_for_glow(object, 0, 0); return; }
        if (dispatch & 2) {
            state->unk_26 = 0;
            if ((state->unk_258 == 1 || state->unk_25C == 1) && math_fabs(*(float *)(((u8 *)state->unk_240) + 0x18) - object->position[2]) < 2.0f) {
                if (object->next_seq != 12) anim_start_blended(object, 12, 0, 10);
                moby_set_state(object, 21, 2);
                if (((u8 *)state)[0x37] != 10) break;
                if (object->next_seq != 14) anim_start_blended(object, 14, 9, 4);
                moby_set_controller_speed_limits(object, 0.003888888983055949f, 0.11666667461395264f, 0.0011635529808700085f, 0.10471977f);
                moby_set_state(object, 23, 2);
            } else if (state->unk_570 != -1) {
                if (object->next_seq != 12) anim_start_blended(object, 12, 0, math_random_int_range(5, 15));
                moby_set_state(object, 7, 0);
                moby_set_controller_speed_limits(object, 0.003888888983055949f, 0.11666667461395264f, 0.003393696155399084f, 0.2617994248867035f);
            } else {
                if (object->next_seq != 10) anim_start_blended(object, 10, 0, 10);
                moby_set_state(object, 12, 1);
                state->unk_270 = math_random_int_range(580, 600);
            }
        }
        break;
    case 3:
        if (flag_set_second_pending(object))
            moby_set_controller_speed_limits(object, 0.003888888983055949f, 0.11666667461395264f, 0.0011635529808700085f, 0.10471977293491364f);
        if (state->unk_2A4 == 1) {
            if (object->next_seq != 12) anim_start_blended(object, 12, 0, 10);
            moby_set_state(object, 21, 2);
        }
        if (state->unk_258 == 1 || state->unk_25C == 1) break;
        random = math_random_int_below(4);
        if (random == 0) {
            if (object->next_seq != 11) anim_start_blended(object, 11, 0, 10);
        } else if (random == 1) {
            if (object->next_seq != 17) anim_start_blended(object, 17, 0, 20);
        } else if (random == 2) {
            if (object->next_seq != 30) anim_start_blended(object, 30, 0, 20);
        } else if (object->next_seq != 24) anim_start_blended(object, 24, 0, 20);
        moby_set_state(object, 12, 1);
        break;
    case 5:
        if (state->unk_288) moby_copy_joint_transform_to_object(object, state->unk_288, 1, 0);
        linked = state->linked;
        *(Quad *)object->position = *(Quad *)(linked + 0x10);
        *(Quad *)object->rot = *(Quad *)(linked + 0xF0);
        {
            u8 *rider = state->unk_290;
            *(Quad *)(rider + 0x10) = *(Quad *)object->position;
            *(Quad *)(rider + 0xF0) = *(Quad *)object->rot;
            *(Quad *)(rider + 0x10) = *(Quad *)object->position;
            *(float *)(rider + 0x18) += 0.65f;
        }
        if (state->unk_27C == 0) {
            part_spawn_explosion_with_sparks(object, ((u8 *)state->unk_288) + 0x10, -1, 0.5f, 3.0f);
            if (state->unk_288) { DeleteMoby(state->unk_288); state->unk_288 = 0; }
            DeleteMoby(state->unk_290);
            *(u8 **)(*(u8 **)(((u8 *)state->linked) + 0x68) + 0x2AC) = 0;
            moby_set_state(object, 2, 6);
        } else if (linked_part_consume_timer((char *)object)) {
            part_spawn_explosion_with_sparks(object, ((u8 *)state->unk_288) + 0x10, -1, 0.5f, 3.0f);
            if (state->unk_288) { DeleteMoby(state->unk_288); state->unk_288 = 0; }
            DeleteMoby(state->unk_290);
            *(u8 **)(*(u8 **)(((u8 *)state->linked) + 0x68) + 0x2AC) = 0;
            if (object->next_seq != 9) anim_start_blended(object, 9, 0, 0);
            moby_set_state(object, 3, 6);
        }
        break;
    case 6:
        if (flag_set_second_pending(object)) {
            state->child = CreateMoby(0x9AC /* moby class 2476 */);
            if (!state->child) { DeleteMoby(object); return; }
            (((u8 *)state->child))[0x30] = object->update_dist; *(u16 *)(((u8 *)state->child) + 0x32) = (u16)object->draw_dist;
            (((u8 *)state->child))[0x31] = 1; *(unsigned long *)(((u8 *)state->child) + 0x38) = object->light;
            func_002A0F48(state->child); *(int *)(((u8 *)state->child) + 0x98) = 0;
            moby_copy_joint_transform_to_object(object, state->child, 3, 0);
            state->unk_2A0 = 1; object->rot[0] = 0; object->rot[1] = 0;
            euler_rotation_basis(object->rot_rows, object->rot);
        }
        break;
    }
    mode_complete:
    switch (object->state) {
    case 1:
        break;
    case 2:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            if (state->unk_20 > 0.0f) {
                state->unk_178 &= ~0x10; object->flags |= MOBY_IS_TARGET | MOBY_TAKES_HITS;
                object->collision = object->pclass->collision;
                moby_set_state(object, 12, 1);
                if (state->unk_270 < 300) state->unk_270 = math_random_int_range(480, 600);
                if (object->next_seq != 11) anim_start_blended(object, 11, 0, 10);
            } else {
                SetDeathBits(object, 0, 3); part_queue_moby_for_glow(object, 0, 0); return;
            }
        }
        {
            float dist = moby_get_anim_value((char *)object);
            if (dist >= 10.0f) object->position[2] = coll_probe_ground_height_below(object->position, 0, 0.5f);
            if (dist >= 1.5f && dist <= 17.0f) {
                u8 *pos = object->position;
                state->unk_178 |= 0x10;
                offset.f[0] = FastCos(object->rot[2] + 3.1415929794311523f) * 0.15f;
                offset.f[1] = FastSin(object->rot[2] + 3.1415929794311523f) * 0.15f;
                offset.f[2] = 0;
                FastVecAdd(&target, pos, &offset);
                lateral.f[0] = FastCos(object->rot[2] + 1.5707964897155762f) * 0.05f;
                lateral.f[1] = FastSin(object->rot[2] + 1.5707964897155762f) * 0.05f;
                lateral.f[2] = 0;
                FastVecAdd(&target, pos, &lateral);
                moby_move_over_ground(object, pos, &target, 0.5f, 0.55f, 0.5f, 0.523598849773407f, 0);
            }
        }
        break;
    case 3:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            if (state->unk_20 > 0.0f) {
                state->unk_178 &= ~0x10; object->flags |= MOBY_IS_TARGET | MOBY_TAKES_HITS;
                object->collision = object->pclass->collision;
                moby_set_state(object, 12, 1);
                if (state->unk_270 < 300) state->unk_270 = math_random_int_range(480, 600);
                if (object->next_seq != 11) anim_start_blended(object, 11, 0, 10);
            } else {
                SetDeathBits(object, 0, 3); part_queue_moby_for_glow(object, 0, 0); return;
            }
        }
        {
            float dist = moby_get_anim_value((char *)object);
            if (dist >= 10.0f) object->position[2] = coll_probe_ground_height_below(object->position, 0, 0.5f);
            if (dist >= 1.5f && dist <= 17.0f) {
                u8 *pos = object->position;
                state->unk_178 |= 0x10;
                offset.f[0] = FastCos(object->rot[2] + 3.1415929794311523f) * 0.15f;
                offset.f[1] = FastSin(object->rot[2] + 3.1415929794311523f) * 0.15f;
                offset.f[2] = 0;
                target.f[0] = FastCos(object->rot[2] + 1.5707964897155762f) * 0.05f;
                target.f[1] = FastSin(object->rot[2] + 1.5707964897155762f) * 0.05f;
                target.f[2] = 0; lateral.q = *(Quad *)(pos);
                FastVecAdd(&lateral, pos, &target);
                FastVecAdd(&lateral, pos, &offset);
                moby_move_over_ground(object, pos, &lateral, 0.5f, 0.55f, 0.5f, 0.523598849773407f, 0);
            }
        }
        break;
    case 4:
        if (state->unk_298 > 0.2f) {
            fast_dec_word_timer(&state->timer);
            animation = object->next_seq;
            if ((animation != 13 && animation != 10) || (animation == 10 && state->timer != 0)) {
                if (object->next_seq != 13) anim_start_blended(object, 13, 0, 14);
            }
            if (state->timer > 20)
                ApproachValue((float *)((u8 *)state + 0x124), 0.05000000447034836f, 0.0008333333535119891f);
            else
                ApproachValue((float *)((u8 *)state + 0x124), 0.0f, 0.0008333333535119891f);
            if (object->next_seq == 13) {
                if (state->timer == 0) anim_start_blended(object, 10, 0, 12);
                enemy_update_wander_heading(object, state->wander, (u8 *)state + 0x140);
            } else if (object->next_seq == 10 && (object->anim_flags & MOBY_ANIM_ENDED)) {
                state->timer = math_random_int_range(120, 700);
                if (object->next_seq != 13) anim_start_blended(object, 13, 0, 12);
            }
        }
        break;
    case 5:
        if (state->unk_564 == 3) {
            float limit = 1.5707964897155762f;
            angle = fast_arc_tan(*(float *)(((u8 *)state->unk_56C) + 0x10) - object->position[0], *(float *)(((u8 *)state->unk_56C) + 0x14) - object->position[1]);
            turn = fast_subtract_rotations(angle, object->rot[2]);
            if (flag_is_third_pending_set(object)) turn = -turn;
            if (turn > limit) turn = limit;
            else if (turn < -limit) turn = -limit;
            state->turn = turn;
        }
        if (state->unk_564 == 1 && object->seq == 28 && math_random_int_below(200) == 1) {
            if (object->next_seq != 27) anim_start_blended(object, 27, 0, 30);
            if (math_random_int_below(3) == 1 && object->next_seq != 26) anim_start_blended(object, 26, 0, 30);
        }
        if ((u32)(object->seq - 26) < 2 && (object->anim_flags & MOBY_ANIM_ENDED)) {
            if (object->next_seq != 29) anim_start_blended(object, 29, 0, 30);
            if (*(s16 *)(((u8 *)state->unk_56C) + 0xAA) == MOBY_CLASS_TRIBESMAN) {
                *(int *)(*(u8 **)(((u8 *)state->unk_56C) + 0x68) + 0x564) = 1; state->unk_564 = 2;
            }
        }
        if (object->seq == 29 && (object->anim_flags & MOBY_ANIM_ENDED)) {
            if (object->next_seq != 30) anim_start_blended(object, 30, 0, 30);
            if (state->unk_564 == 1 && object->next_seq != 28) anim_start_blended(object, 28, 0, 30);
            if (state->unk_564 == 3) {
                ids = g_moby_l04_group_lists[object->group];
                for (;;) {
                    entity = g_moby_l04_pool + ((*ids & 0x7FFF) << 8);
                    if ((s8)entity->state >= 0 && entity->oclass == MOBY_CLASS_TRIBESMAN &&
                        *(int *)(*(u8 **)((g_moby_l04_pool + ((*ids & 0x7FFF) << 8)) + 0x68) + 0x564) == 1) {
                        state->unk_56C = g_moby_l04_pool + ((*ids & 0x7FFF) << 8);
                        break;
                    }
                    if ((s16)*ids++ < 0) break;
                }
            }
        }
        if (state->unk_564 == 1 && object->seq == 30 && object->next_seq != 29) anim_start_blended(object, 29, 0, 20);
        if (state->unk_564 == 3 && (((u8 *)state->unk_56C))[0x42] == 29 && object->next_seq != 29) anim_start_blended(object, 29, 0, 35);
        break;
    case 6:
        state->unk_2A0 = 1;
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(object, 7, -1);
            if (object->next_seq != 13) anim_start_blended(object, 13, 0, 30);
            state->unk_2A0 = 0;
        }
        break;
    case 7:
        if (path_follow_nodes((char *)object, (char *)g_route_path_table[state->unk_570])) {
            moby_set_state(object, 9, -1);
            if (object->next_seq != 24) anim_start_blended(object, 24, 0, 20);
        }
        break;
    case 9:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(object, 0.0016666667f, 0.05000000447034836f, 0.0011635529808700085f, 0.10471977f);
            if (moby_count_group_not_in_state(object->group, -1) > 1) {
                state->unk_56C = (u8 *)moby_find_linked_object(object);
                moby_set_state(object, 11, -1);
                if (object->next_seq != 28) anim_start_blended(object, 28, 0, 30);
                state->unk_564 = 1;
                if ((((u8 *)state->unk_56C))[0x42] == 28) {
                    if (object->next_seq != 30) anim_start_blended(object, 30, 0, 30);
                    state->unk_564 = 2;
                }
            }
        }
        break;
    case 11: {
        u8 *position = object->position;
        angle = fast_arc_tan(*(float *)(((u8 *)state->unk_56C) + 0x10) - object->position[0], *(float *)(((u8 *)state->unk_56C) + 0x14) - object->position[1]);
        moby_step_controller(object, position, angle);
        angle = fast_arc_tan(*(float *)(((u8 *)state->unk_56C) + 0x10) - object->position[0], *(float *)(((u8 *)state->unk_56C) + 0x14) - object->position[1]);
        if (FastDiffRots(object->rot[2], angle) < 0.087266475f) moby_set_state(object, 5, -1);
        break;
    }
    case 12:
        if (state->unk_298 > 0.2f) {
            moby_turn_toward_position((struct family_27f9_object *)object, (float *)state->unk_240, (float *)((u8 *)state + 0x28C), 0.001f, 0.01f, 0.1f);
            if (object->anim_flags & MOBY_ANIM_ENDED) {
                if (object->next_seq != 22) anim_start_blended(object, 22, 0, 20);
                moby_set_state(object, 13, -1); state->unk_178 |= 0x10;
                if (state->unk_578 != -1) *(Quad *)state->wander = *(Quad *)(g_route_path_table[state->unk_578] + 0x10);
            }
        }
        break;
    case 13:
        moby_turn_toward_position((struct family_27f9_object *)object, (float *)state->unk_240, (float *)((u8 *)state + 0x28C), 0.001f, 0.01f, 0.1f);
        moby_set_controller_speed_limits(object, 0.0005555555690079927f, 0.016666668f, 0.0011635529808700085f, 0.10471977f);
        moby_l01_turn_toward_target((char *)object, state->wander);
        if (vec_distance_xy(object->position, state->wander) < 2.0f) {
            state->unk_178 &= ~0x10; moby_set_state(object, 14, -1);
            if (object->next_seq != 24) anim_start_blended(object, 24, 0, 20);
            if (state->unk_578 != -1) moby_set_state(object, 16, -1);
        }
        break;
    case 15:
        moby_set_controller_speed_limits(object, 0.0016666667f, 0.05000000447034836f, 0.0037815470714122057f, 0.29670602083206177f);
        if (path_follow_nodes((char *)object, (char *)g_route_path_table[state->unk_578])) {
            moby_set_state(object, 16, -1);
            if (object->next_seq != 24) anim_start_blended(object, 24, 0, 20);
        }
        break;
    case 16:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            route = g_route_path_table[state->unk_578];
            firstDistance = vec_distance_xy(object->position, route + 0x10);
            lastDistance = vec_distance_xy(object->position, route + *(int *)route * 16);
            if (lastDistance < firstDistance) path_set_follower_nodes(object, g_route_path_table[state->unk_578], 0, *(int *)route - 1);
            else path_set_follower_nodes(object, g_route_path_table[state->unk_578], *(int *)route - 1, 0);
            moby_set_state(object, 15, -1);
            if (object->next_seq != 13) anim_start_blended(object, 13, 0, 20);
        }
        break;
    case 21:
        if (vec_distance_xy(object->position, ((u8 *)state->unk_240) + 0x10) < 5.0f && state->unk_20 > 1.0f) {
            state->unk_2A0 = 1;
            moby_set_controller_speed_limits(object, 0.0005555555690079927f, 0.016666668f, 0.0011635529808700085f, 0.10471977f);
            moby_set_state(object, 20, -1);
            if (object->next_seq != 22) anim_start_blended(object, 22, 0, 10);
            break;
        }
        if (vec_distance_xy(object->position, ((u8 *)state->unk_240) + 0x10) < 2.5f) {
            angle = fast_arc_tan(state->unk_230 - object->position[0], state->unk_234 - object->position[1]);
            if (FastDiffRots(object->rot[2], angle) < 0.3490659f) {
                if (object->next_seq != 14) anim_start_blended(object, 14, 0, 10);
                moby_set_controller_speed_limits(object, 0.003888888983055949f, 0.11666667461395264f, 0.0011635529808700085f, 0.10471977f);
                moby_set_state(object, 23, 2);
                break;
            }
        }
        if (vec_distance_xy(object->position, ((u8 *)state->unk_240) + 0x10) < 2.5f) {
            angle = fast_arc_tan(*(float *)(((u8 *)state->unk_240) + 0x10) - object->position[0], *(float *)(((u8 *)state->unk_240) + 0x14) - object->position[1]);
            moby_step_controller(object, object->position, angle);
            break;
        }
        if (state->unk_548 != 0) {
            if (enemy_walk_toward_target(object, &state->unk_230, object->rot[2], 7.0f, 0.25f, state->margin) &&
                object->group <= g_tribesman_group_limit && moby_count_group_not_in_state(object->group, -1) > 1) {
                u16 *list = g_moby_l04_group_lists[object->group];
                do {
                    other = *(u8 **)(g_moby_l04_pool + ((*list & 0x7FFF) << 8) + 0x68);
                    if (*(int *)(other + 0x2A4) == 0) {
                        firstDistance = vec_distance_xy(object->position, ((u8 *)state->unk_240) + 0x10);
                        lastDistance = vec_distance_xy(object->position, ((u8 *)state->unk_240) + 0x10);
                        if (firstDistance < lastDistance && *(float *)(other + 0x20) > 0.0f) {
                            *(int *)(other + 0x2A4) = 1; state->unk_2A4 = 0;
                            if (object->next_seq != 11) anim_start_blended(object, 11, 0, 10);
                            moby_set_state(object, 17, 3);
                        }
                        break;
                    }
                } while ((s16)*list++ >= 0);
            }
        } else moby_turn_toward_target_and_step((char *)object, &state->unk_230, state->margin);
        break;
    case 17:
        state->unk_2A0 = 0;
        angle = fast_arc_tan(*(float *)(((u8 *)state->unk_240) + 0x10) - object->position[0], *(float *)(((u8 *)state->unk_240) + 0x14) - object->position[1]);
        moby_step_controller(object, object->position, angle);
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            distance = vec_distance_xy(object->position, ((u8 *)state->unk_240) + 0x10);
            if (distance < 12.0f) {
                state->unk_2A0 = 1;
                if (object->next_seq != 20) anim_start_blended(object, 20, 0, 10);
                moby_set_state(object, 18, -1);
            } else {
                state->unk_2A0 = 1;
                if (object->next_seq != 12) anim_start_blended(object, 12, 0, 10);
                moby_set_state(object, 19, 3);
            }
            if (state->unk_2A4 != 0) {
                if (object->next_seq != 12) anim_start_blended(object, 12, 0, 10);
                moby_set_state(object, 21, 2);
            }
        }
        break;
    case 18:
        moby_turn_toward_position((struct family_27f9_object *)object, (float *)state->unk_240, (float *)((u8 *)state + 0x28C), 0.001f, 0.01f, 0.1f);
        if (vec_distance_xy(object->position, ((u8 *)state->unk_240) + 0x10) > 12.0f && math_random_int_below(10) == 1) {
            if (object->next_seq != 12) anim_start_blended(object, 12, 0, 10);
            moby_set_state(object, 19, -1);
        }
        if (vec_distance_xy(object->position, ((u8 *)state->unk_240) + 0x10) < 2.5f) {
            if (object->next_seq != 14) anim_start_blended(object, 14, 0, 10);
            moby_set_state(object, 23, -1);
        }
        if (math_random_int_below(3) == 1 && (object->anim_flags & MOBY_ANIM_ENDED)) {
            if (object->next_seq != 25) anim_start_blended(object, 25, 0, 10);
            if (math_random_int_below(3) == 1 && object->next_seq != 24) anim_start_blended(object, 24, 0, 10);
            moby_set_state(object, 17, 3);
        }
        break;
    case 19:
        if (state->unk_548 != 0) {
            if (enemy_walk_toward_target(object, &state->unk_230, object->rot[2], 7.0f, 0.25f, state->margin)) {
                if (object->next_seq != 20) anim_start_blended(object, 20, 0, 10);
                moby_set_state(object, 18, -1);
            }
        } else {
            moby_turn_toward_target_and_step((char *)object, &state->unk_230, state->margin);
        }
        if (vec_distance_xy(object->position, ((u8 *)state->unk_240) + 0x10) < 8.0f) {
            if (object->next_seq != 20) anim_start_blended(object, 20, 0, 10);
            moby_set_state(object, 18, -1);
        }
        break;
    case 20:
        distance = vec_distance_xy(object->position, ((u8 *)state->unk_240) + 0x10);
        if (distance < 2.5f) {
            angle = fast_arc_tan(state->unk_230 - object->position[0], state->unk_234 - object->position[1]);
            if (FastDiffRots(object->rot[2], angle) < 0.3490659f) {
                if (object->next_seq != 14) anim_start_blended(object, 14, 0, 6);
                moby_set_controller_speed_limits(object, 0.003888888983055949f, 0.11666667461395264f, 0.0011635529808700085f, 0.10471977f);
                moby_set_state(object, 23, 2);
                break;
            }
        }
        if (vec_distance_xy(object->position, ((u8 *)state->unk_240) + 0x10) < 2.5f) {
            angle = fast_arc_tan(*(float *)(((u8 *)state->unk_240) + 0x10) - object->position[0], *(float *)(((u8 *)state->unk_240) + 0x14) - object->position[1]);
            moby_step_controller(object, object->position, angle);
            break;
        }
        if (vec_distance_xy(object->position, ((u8 *)state->unk_240) + 0x10) > 9.0f && math_random_int_below(4) == 1) {
            moby_set_controller_speed_limits(object, 0.003888888983055949f, 0.11666667461395264f, 0.0011635529808700085f, 0.10471977f);
            goto return_to_follow;
        } else {
            moby_set_controller_speed_limits(object, 0.0005555555690079927f, 0.016666668f, 0.0011635529808700085f, 0.10471977f);
            moby_turn_toward_target_and_step((char *)object, &state->unk_230, state->margin);
        }
        break;
    case 22:
        state->unk_174 = 1.5f;
        if (vec_distance_xy(object->position, ((u8 *)state->unk_240) + 0x10) < 2.5f) {
            if (object->next_seq != 14) anim_start_blended(object, 14, 0, 2);
            moby_set_state(object, 23, -1); state->unk_29C = -1; state->unk_164 = 0.0008333333535119891f;
        } else {
            state->unk_164 = 0.004166666883975267f;
            if (path_follow_nodes((char *)object, (char *)g_route_path_table[state->unk_29C])) {
                if (state->unk_2A4 == 1) {
                    if (object->next_seq != 12) anim_start_blended(object, 12, 0, 10);
                    moby_set_state(object, 21, 2);
                } else {
                    state->unk_2A0 = 1;
                    if (math_random_int_below(3) == 1) {
                        if (object->next_seq != 11) anim_start_blended(object, 11, 0, 10);
                        moby_set_state(object, 17, 3);
                    } else {
                        if (object->next_seq != 12) anim_start_blended(object, 12, 0, 10);
                        moby_set_state(object, 19, 3);
                    }
                }
                state->unk_29C = -1;
            }
        }
        break;
    case 23:
        state->unk_2A0 = 0;
        distance = moby_get_anim_value((char *)object);
        if (object->seq == 14) {
            if (distance >= 10.0f && distance <= 15.0f) {
                moby_transform_joint_to_world((char *)object, 2, (char *)&offset);
                target.f[0] = FastCos(object->rot[2]) * 0.5f;
                target.f[1] = FastSin(object->rot[2]) * 0.5f; target.f[2] = 0;
                FastVecAdd(&offset, &offset, &target);
                coll_sweep_from_object(object, &offset, 0x04000001, 0.4f, state->unk_2BC, 1.0f, 0, 1, 0);
                target.f[0] = FastCos(object->rot[2]); target.f[1] = FastSin(object->rot[2]); target.f[2] = 0;
                FastVecAdd(&offset, &offset, &target);
                coll_sweep_from_object(object, &offset, 0x04000001, 0.4f, state->unk_2BC, 1.0f, 0, 1, 0);
            }
            if (object->seq == 14 && distance < 10.0f) object->anim_speed = 0.65f;
            else object->anim_speed = 1.0f;
        } else object->anim_speed = 1.0f;
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            if (state->unk_20 > 1.0f) {
                if (object->next_seq != 31) anim_start_blended(object, 31, 0, 10);
                moby_set_state(object, 24, -1);
            } else {
                if (object->next_seq != 31) anim_start_blended(object, 31, 0, 10);
                moby_set_state(object, 24, -1);
            }
            if (object->behavior != 2) {
                moby_set_state(object, 18, -1);
                if (object->next_seq != 20) anim_start_blended(object, 20, 0, 10);
            }
        }
        break;
    case 24:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(object->position, ((u8 *)state->unk_240) + 0x10) < 2.5f) {
            return_to_follow:
                if (object->next_seq != 12) anim_start_blended(object, 12, 0, 10);
                moby_set_state(object, 21, -1);
            } else {
                if (object->next_seq != 12) anim_start_blended(object, 12, 0, 10);
                moby_set_state(object, 21, -1);
            }
        }
        break;
    }
    enemy_tick_timers_blend((char *)object);
    if (math_fabs(object->position[2] - oldHeight) < 0.005f) object->position[2] = oldHeight;
    return;
}
