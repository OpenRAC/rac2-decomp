
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct OozlaPathFerryVars {
    /* 0x00 */ u8 pad_00[0x8C];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 pad_90[0x60];
    /* 0xF0 */ f32 yaw;
    /* 0xF4 */ f32 rate_F4;
    /* 0xF8 */ f32 unk_F8;
    /* 0xFC */ u8 pad_FC[0x78];
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 pad_178[0x7C];
    /* 0x1F4 */ f32 unk_1F4;
    /* 0x1F8 */ u8 pad_1F8[0x98];
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ f32 unk_29C;
    /* 0x2A0 */ u8 pad_2A0[0x8];
    /* 0x2A8 */ f32 unk_2A8;
    /* 0x2AC */ void *child;
    /* 0x2B0 */ f32 lookahead;
    /* 0x2B4 */ f32 rate_2B4;
    /* 0x2B8 */ f32 rate_2B8;
    /* 0x2BC */ u8 pad_2BC[0x4];
    /* 0x2C0 */ s32 unk_2C0;
    /* 0x2C4 */ f32 max_length;
    /* 0x2C8 */ u8 pad_2C8[0x4];
    /* 0x2CC */ f32 unk_2CC;
    /* 0x2D0 */ f32 unk_2D0;
    /* 0x2D4 */ f32 unk_2D4;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ u8 pad_2DC[0x14];
    /* 0x2F0 */ s32 unk_2F0;
} OozlaPathFerryVars;

typedef unsigned int Quadword __attribute__((mode(TI)));
typedef union { Quadword q; float v[4]; } Vector;
struct RumbleWave;
typedef struct {
    float f0;
    float f4;
    float f8;
    float f12;
    float f16;
    float f20;
    unsigned char f24;
    unsigned char f25;
    short f26;
    unsigned char f28;
    unsigned char f29;
    unsigned char f30;
    unsigned char f31;
    unsigned char pad32[16];
    short f48;
    short f50;
    int f52;
    int f56;
    int f60;
} PoolRecord64;
extern unsigned char g_moby_group_flags[];
extern int g_current_map_index MACRO_ADDR;
extern char *g_path_l01_table[];
extern char *g_moby_l01_table __attribute__((sda));
extern float g_water_l01_height[] __attribute__((sda));
extern float g_ferry_height_offsets_alt[], g_ferry_height_offsets[];
extern struct RumbleWave g_ferry_rumble_waves_a;
extern struct RumbleWave g_ferry_rumble_waves_b;
extern struct RumbleWave g_ferry_rumble_waves_c;
extern float level_get_water_height(void);
extern int func_001163B0(void);
extern void anim_start_blended(unsigned char *, int, int, int);
extern void moby_set_state(unsigned char *, int, int);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern float math_random_float_range(float, float);
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);
extern float vec_length_xy(void *);
extern float FastVecLength(void *);
extern float fast_arc_tan(float, float);
extern float FastCos(float), FastSin(float);
extern float fast_subtract_rotations(float, float), FastDiffRots(float, float);
extern int FloatToInt(float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void *moby_get_hit(void *, unsigned int, int);
extern float math_move_angle_toward_target(float, float, float);
extern float ApproachValue(float *, float, float);
extern float math_step_value_toward_target(float *, float *, float, float, float, float);
extern float math_approach_target_with_direction_mode(float *, float, float *, int, float, float, float);
extern void math_approach_target_with_braking(void *, float, float, float, float);
extern void vec_clamp_length(float *, float), vec_add_random_offset(float *, float);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern void moby_scale_owner_words_by_angles(float *, float *, float *, float, float, float);
extern void value_set_and_smooth(void *, float *, float, int, int);
extern char *part_spawn_ripple(void *, float, float, void *, int);
extern void path_sample_position(void *, int, void *, void *, int, float);
extern int actuator_play_waves(struct RumbleWave *);
extern void actuator_end_looping_waves(int);
extern PoolRecord64 *cam_alloc_override_slot(int);
extern void cam_end_override(unsigned char *);

/* Real field accesses: the stores to these two fields must not order against the
 * scalar read of D_001A79F0 in state 1 (a fixed scalar cannot alias a member of a
 * structure at a varying address). */
typedef struct {
    unsigned char pad00[0x34];
    unsigned short f34;
    unsigned char pad36[0x62];
    int f98;
} ObjectView;

/* Runs a boat-like creature that carries the player along an outward path and a return path. It waits to be used, goes along the path with bubbles trailing, turns around and comes back. */
void path_ferry_update(Moby *object)
{
    Vector old_position, old_rotation, direction, target, velocity;
    OozlaPathFerryVars *context = object->pvars;
    char *outbound = g_path_l01_table[context->unk_290];
    char *inbound = g_path_l01_table[context->unk_294];
    char *hit, *child, *other;
    float surface;
    int i, index;
    unsigned char animation;
    qcopy(&old_position, object->position);
    qcopy(&old_rotation, object->rot);
    surface = level_get_water_height();
    if (object->state > 1) object->position[2] = context->unk_2A8;
    switch (object->state) {
    case 0:
        if (surface > 0.0f) {
            context->rate_2B4 = 1.0f / fast_vec_dist(outbound + 0x10, outbound + 0x20);
            context->rate_2B8 = 1.0f / fast_vec_dist(inbound + 0x10, inbound + 0x20);
            context->unk_2F0 = -1;
            qcopy(object->position, outbound+0x10);
            object->rot[2] = fast_arc_tan(*(float *)((u8 *)outbound + 0x20) - object->position[0], *(float *)((u8 *)outbound + 0x24) - object->position[1]);
            context->unk_2D4 = object->position[2];
            *(int *)&context->child = 0;
            animation = object->next_seq;
            if (animation != (func_001163B0() & 1)) {
                index = func_001163B0() & 1;
                anim_start_blended(object, index, 0, math_random_int_range(10, 20));
            }
            context->unk_8C |= 0x10;
            if (context->unk_2D8 != 0) {
                object->in_view = 0;
                ((ObjectView *)object)->f98 = 0;
                ((ObjectView *)object)->f34 |= 1;
                moby_set_state(object, 1, -1);
            } else {
                moby_set_state(object, 2, -1);
            }
        }
        break;
    case 1: {
        int i, index, ready, bank;
        object->in_view = 0;
        ((ObjectView *)object)->f98 = 0;
        ((ObjectView *)object)->f34 |= 1;
        bank = g_current_map_index*16;
        ready = 1;
        for (i = 0; i < 5; ++i) {
            index = *(int *)((char *)context + (0x2DC + 4*i));
            if (index != -1 && !(g_moby_group_flags[index + bank] & 0x80)) ready = 0;
        }
        if (ready) {
            object->in_view = 1;
            ((ObjectView *)object)->f34 &= ~1;
            ((ObjectView *)object)->f98 = object->pclass->collision;
            moby_set_state(object, 2, -1);
        }
        break;
    }
    case 2: {
        float rate, yaw;
        int i;
        hit = moby_get_hit(object, 0x10000, 0);
        if (hit && (!*(char **)((u8 *)hit + 0x20) || *(short *)((u8 *)*(char **)((u8 *)hit + 0x20) + 0xAA) != 0xCE7 /* moby class 3303 */)) {
            if (g_hero.ground_moby == (char *)object && g_hero.grounded_frames) actuator_play_waves(&g_ferry_rumble_waves_a);
            if (object->next_seq != 2) anim_start_blended(object, 2, 5, 3);
            moby_set_state(object, 3, -1);
        } else {
            rate = vec_distance_xy(object->position, g_hero.motion.pos);
            if (rate < 10.0f) {
                if (object->next_seq) anim_start_blended(object, 0, 0, math_random_int_range(10, 20));
                moby_transform_joint_to_world(object, 0, (char *)&direction);
                FastVecSub(&direction, g_hero.motion.body_center, &direction);
                yaw = fast_arc_tan(direction.v[0], direction.v[1]);
                yaw = fast_subtract_rotations(yaw, object->rot[2]);
                rate = -fast_arc_tan(vec_length_xy(&direction), direction.v[2]);
                if (yaw > 2.2689283f) yaw = 2.2689283f;
                else if (yaw < -2.2689283f) yaw = -2.2689283f;
                if (rate > 0.52359885f) rate = 0.52359885f;
                else if (rate < -0.52359885f) rate = -0.52359885f;
                context->rate_F4 = rate;
                for (i = 0; i < 3; ++i) *(float *)((char *)context + (0xF0 + i*0x80)) = yaw * 0.33333334f;
            } else if ((object->anim_flags & MOBY_ANIM_ENDED) && !math_random_int_below(1)) {
                if (object->seq == 0 && !math_random_int_below(2)) {
                    if (object->next_seq != 1) anim_start_blended(object, 1, 0, 10);
                } else if (object->seq == 1 && object->next_seq != 0) {
                    anim_start_blended(object, 0, 0, 10);
                }
                object->anim_speed = math_random_float_range(0.8f, 1.2f);
            }
            if (g_hero.ground_moby == (char *)object && g_hero.grounded_frames) {
                actuator_play_waves(&g_ferry_rumble_waves_a);
                if (object->next_seq != 2) anim_start_blended(object, 2, 5, 3);
                moby_set_state(object, 3, -1);
            }
        }
        object->hit_slot = MOBY_NO_HIT;
        break;
    }
    case 3:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            if (g_hero.ground_moby == (char *)object && g_hero.grounded_frames) context->unk_2F0 = actuator_play_waves(&g_ferry_rumble_waves_b);
            if (object->next_seq != 3) anim_start_blended(object, 3, 0, 6);
            context->unk_2CC = context->unk_2D0 = 10.0f;
            moby_set_state(object, 4, -1);
            object->hit_slot = MOBY_NO_HIT;
        }
        break;
    case 4: {
        float rate, lookahead;
        float *point;
        int i, index;
        i = FloatToInt(context->lookahead);
        point = (float *)outbound;
        point += i*4;
        if (point[7] > 0.0f) {
            i = FloatToInt(context->lookahead);
            point = (float *)outbound;
            point += i*4;
            context->unk_2CC = point[7];
        }
        ApproachValue(&context->unk_2D0, context->unk_2CC, 0.33333334f);
        {
            float rate = context->rate_2B4;
            math_step_value_toward_target(&context->lookahead, (float *)((char *)context+0x2BC), (float)(*(int *)((u8 *)outbound + 0)-1), rate*0.005f, rate*0.0016666667f, context->unk_2D0*(rate*0.016666668f));
        }
        path_sample_position(outbound, 0, object->position, &direction, 0, context->lookahead);
        object->rot[2] = math_move_angle_toward_target(object->rot[2], direction.v[2], 0.5f);
        lookahead = context->lookahead+6.0f;
        qzero_nc(&target);
        if (lookahead < (float)(*(int *)((u8 *)outbound + 0)-1)) {
            float yaw;
            qcopy(&target, object->position);
            qcopy(&velocity, object->rot);
            path_sample_position(outbound, 0, &target, &velocity, 0, lookahead);
            FastVecSub(&target, &target, object->position);
            yaw = fast_arc_tan(target.v[0], target.v[1]);
            yaw = fast_subtract_rotations(yaw, object->rot[2]);
            context->yaw = yaw; context->unk_F8 = yaw*0.5f;
            context->unk_174 = yaw*0.33333334f; context->unk_1F4 = -yaw*0.5f;
        }
        target.v[0] = FastCos(object->rot[2])*10.0f;
        target.v[1] = FastSin(object->rot[2])*10.0f;
        target.v[2] = 0.0f;
        FastVecAdd(&target, &target, object->position);
        target.v[3] = 12345.0f;
        if (!math_random_int_below(4)) {
            qcopy(&velocity, object->position);
            vec_add_random_offset(velocity.v, 0.05f);
            velocity.v[2] = surface;
            rate = math_random_float_range(2.0f, 3.0f);
            i = math_random_int_below(6);
            child = part_spawn_ripple(&velocity, rate, 13000.0f, g_water_l01_height, ((u32)(i+20)<<24)|0x5060U);
            if (child) child[9] = FloatToInt(16.0f)+32;
        }
        if ((float)(*(int *)((u8 *)outbound + 0)-1) <= context->lookahead) {
            actuator_end_looping_waves(context->unk_2F0);
            context->unk_2F0 = -1;
            if (g_hero.ground_moby == (char *)object && g_hero.grounded_frames) actuator_play_waves(&g_ferry_rumble_waves_c);
            if (object->next_seq != 6) anim_start_blended(object, 6, 0, 10);
            object->state_time = 0;
            object->state = 5;
            context->unk_2C0 = 20;
            context->lookahead = 0.0f;
        }
        if ((context->unk_298 == -1 && target.v[3] != 12345.0f) ||
            g_hero.ground_moby != (char *)object || !g_hero.grounded_frames) {
            if (context->child) { cam_end_override(context->child); context->child = 0; }
            break;
        }
        index = context->unk_298;
        if (index != -1) {
            other = g_moby_l01_table + index*0x100;
            if (vec_distance_xy(object->position, other+0x10) < context->unk_29C) {
                qcopy(&target, other+0x10);
                target.v[3] = 12345.0f;
            }
        }
        if (target.v[3] == 12345.0f) {
            if (!context->child) {
                context->child = (char *)cam_alloc_override_slot(5);
                if (!context->child) break;
            }
            child = context->child;
            FastVecSub(child+0x20, &target, g_hero.motion.pos);
            ((PoolRecord64 *)child)->f31 = 1;
            ((PoolRecord64 *)child)->f52 = 3;
        }
        break;
    }
    case 5:
    case 7: {
        float rate, yaw;
        moby_transform_joint_to_world(object, 0, (char *)&target);
        if (object->state == 5) {
            qcopy(&direction, inbound+0x10);
            direction.v[2] -= 1.5f;
        } else {
            qcopy(&direction, outbound+0x10);
        }
        if (object->state == 5)
            yaw = fast_arc_tan(*(float *)((u8 *)inbound + 0x20)-direction.v[0], *(float *)((u8 *)inbound + 0x24)-direction.v[1]);
        else
            yaw = fast_arc_tan(*(float *)((u8 *)outbound + 0x20)-direction.v[0], *(float *)((u8 *)outbound + 0x24)-direction.v[1]);
        FastVecSub(&velocity, &direction, object->position);
        rate = FastVecLength(&velocity);
        math_approach_target_with_braking(&context->max_length, rate, 0.0016666667f, 0.0016666667f, 0.10000001f);
        vec_clamp_length(velocity.v, context->max_length);
        FastVecAdd(object->position, object->position, &velocity);
        if (object->state == 5) object->position[2] = *(float *)((u8 *)outbound + 0x18) + g_ferry_height_offsets_alt[object->state_time];
        else object->position[2] = *(float *)((u8 *)outbound + 0x18) + g_ferry_height_offsets[object->state_time];
        if (object->state_time < 180) {
            object->state_time++;
            if (!math_random_int_below(8)) {
                vec_add_random_offset(target.v, 0.01f);
                target.v[2] = surface;
                rate = math_random_float_range(0.02f, 0.1f); i = math_random_int_below(6);
                part_spawn_ripple(&target, rate, 8000.0f, g_water_l01_height, ((u32)(i+20)<<24)|0x5060U);
            }
        } else {
            if (object->next_seq) anim_start_blended(object, 0, 0, 10);
            math_approach_target_with_direction_mode(&object->rot[2], yaw, (float *)((char *)context+0x2C8), 0, 0.000387851f, 0.0003393696097191423f, 0.02617994323372841f);
            if (FastDiffRots(object->rot[2], yaw) < 0.001f) {
                object->hit_slot = MOBY_NO_HIT; object->state = object->state == 5 ? 6 : 2;
                context->lookahead = 0.0f;
            }
        }
        if (surface < target.v[2] && !math_random_int_below(6)) {
            qcopy(&target, object->position);
            vec_add_random_offset(target.v, 0.5f); target.v[2] = surface;
            rate = math_random_float_range(2.0f, 3.0f); i = math_random_int_below(6);
            child = part_spawn_ripple(&target, rate, 13000.0f, g_water_l01_height, ((u32)(i+20)<<24)|0x5060U);
            if (child) child[9] = FloatToInt(16.0f)+32;
        }
        if (context->child) { cam_end_override(context->child); context->child = 0; }
        break;
    }
    case 6: {
        float rate;
        rate = context->rate_2B8*0.0022222223f;
        math_step_value_toward_target(&context->lookahead, (float *)((char *)context+0x2BC), (float)(*(int *)((u8 *)inbound + 0)-1), rate, rate, context->rate_2B8*0.16666667f);
        path_sample_position(inbound, 0, object->position, object->rot, 0, context->lookahead);
        object->position[2] -= 1.5f;
        if ((float)(*(int *)((u8 *)inbound + 0)-1) <= context->lookahead) {
            object->state_time = 0;
            if (object->next_seq != 7) anim_start_blended(object, 7, 0, 10);
            object->state = 7; context->lookahead = 0.0f;
        }
        break;
    }
    }
    if (object->state > 1) {
        float rate;
        context->unk_2A8 = object->position[2];
        object->position[2] = object->position[2] - context->unk_2D4 + surface;
        moby_scale_owner_words_by_angles((float *)object, (float *)((char *)context+0x2A0), (float *)((char *)context+0x2A4), 0.03490659f, 0.05f, 0.01f);
        for (i = 0; i < 3; ++i) moby_update_eased_node(object, (char *)context+0x90+i*0x80, i, 0.02f, 0.3f);
        if (object->state != 6 && object->state != 0 && !math_random_int_below(49)) {
            rate = math_random_float_range(3.0f, 5.0f); i = math_random_int_below(6);
            child = part_spawn_ripple(object->position, rate, 13000.0f, g_water_l01_height, ((u32)(i+20)<<24)|0x5060U);
            if (child) child[9] = FloatToInt(16.0f)+32;
        }
        FastVecSub(&direction, object->position, &old_position);
        if (surface-0.2f < object->position[2]) mat_combine_and_store((char *)context+0x50, &direction, object->rot, object->rot);
    }
    value_set_and_smooth(object, (float *)((char *)context+0x300), 2.5f, 4, 1);
}
