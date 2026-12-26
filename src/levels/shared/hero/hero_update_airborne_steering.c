#include "common.h"
#include "structs/hero.h"

extern void FastVecScale(void *, void *, float);
extern float g_water_tile_half_x MACRO_ADDR, g_water_tile_half_y MACRO_ADDR;
extern char g_camera_l04_position[];
extern void transform_vector(void *, void *, void *);

extern void FastVecSub(f32 *,f32 *,f32 *);
#define AB(p,o) (*(unsigned char *)((char *)(p)+(o)))
#define AH(p,o) (*(short *)((char *)(p)+(o)))
#define AI(p,o) (*(int *)((char *)(p)+(o)))
#define AF(p,o) (*(float *)((char *)(p)+(o)))
#define AP(p,o) (*(char **)((char *)(p)+(o)))

extern float math_random_float_range(float, float);
extern int math_random_int_below(int);
#define WBYTE(p,o) (*(unsigned char *)((char *)(p)+(o)))
#define WSHORT(p,o) (*(short *)((char *)(p)+(o)))
#define WINT(p,o) (*(int *)((char *)(p)+(o)))
#define WFLOAT(p,o) (*(float *)((char *)(p)+(o)))
#define WPTR(p,o) (*(char **)((char *)(p)+(o)))

extern u32 FastDecTimer(u8 *);
extern void part_kill(void *);
extern void FastVecAdd(void *, void *, void *);
extern float FastVecLength(void *);
extern float IntToFloat(int);
extern int FloatToInt(float);

extern void vec_scale_to_length(float *, float *, float);
extern float FastVecDot(void *, void *);
extern int CollLine(void *, void *, int, void *, void *);
extern float cam_get_view_space_vector_length(void *);
extern void cam_set_view_space_vector_length(void *, void *, float);
extern void cam_set_view_space_height(void *, void *, float);
extern void hero_build_move_impulse(float, float);
extern float ApproachValue(float *, float, float);
extern void hero_approach_speed(float, float);
extern void cam_offset_point_by_side_direction(void *, void *, float);
extern void hero_steer_heading(int, float, float, float);
extern void ApproachHeroVelocity(float);
extern void matrix_mul_vec3(void *, void *, void *);
extern float FastCos(float);
extern float FastSin(float);
extern float FastDiffRots(float, float);
extern float fast_subtract_rotations(float, float);
extern void hero_start_pose_offset(float, float, float);
extern void BuildOffsetVectorPair(void *, void *, int, float, float);
extern int GetCollHitMaterial(void);
extern void hero_resolve_stick_direction(int, float);
extern int g_hero_height_zone_active MACRO_ADDR;
extern float g_hero_airborne_speed_limit MACRO_ADDR;
extern unsigned char g_camera_l00_state[];
typedef union {
    int q __attribute__((mode(TI)));
    float f[4];
} HopVector;
typedef struct {
    unsigned char pad0[0x20];
    HopVector field20;
    unsigned char pad30[0x68];
    float yaw;
    unsigned char pad9C[0x54];
    HopVector velocity;
    unsigned char pad100[0x60];
    HopVector momentum;
    unsigned char pad170[0x4];
    float flat_speed;
    unsigned char pad178[0x18];
    HopVector move_dir;
    float move_yaw;
    float yaw_rate;
    float yaw_error;
    unsigned char pad1AC[0x4];
    float target_speed;
    float ground_speed;
    int state_timer;
    unsigned char pad1BC[0x164];
    float field320;
    unsigned char pad324[0x24];
    short field348;
    short field34A;
    unsigned char pad34C[0x108];
    float field454;
    unsigned char pad458[0x18];
    HopVector field470;
    HopVector field480;
    unsigned char pad490[0x4];
    float field494;
    unsigned char pad498[0x6];
    unsigned char field49E;
    unsigned char pad49F[0xF];
    short field4AE;
    unsigned char pad4B0[0xC];
    float ledge_jump_speed;
    float high_jump_drift_yaw;
    float takeoff_yaw;
    unsigned char pad4C8[0xC];
    int field4D4;
    float air_target_speed;
    float high_jump_drift_speed;
    unsigned char pad4E0[0x10];
    HopVector field4F0;
    unsigned char pad500[0x20];
    float jump_gravity;
    short field524;
    unsigned char pad526[0x2];
    short field528;
    unsigned char pad52A[0x3];
    unsigned char field52D;
    unsigned char pad52E[0x532];
    HopVector move_impulse;
    unsigned char padA70[0x14];
    float fieldA84;
    unsigned char padA88[0x1B0];
    float anim_frame;
    unsigned char padC3C[0x804];
    HopVector field1440;
    unsigned char pad1450[0x4];
    short field1454;
    unsigned char pad1456[0x2];
    float field1458;
    unsigned char pad145C[0x36];
    unsigned char field1492;
    unsigned char pad1493[0xE01];
    int state;
    unsigned char pad2298[0x4];
    int control_mode;
    unsigned char pad22A0[0x23];
    unsigned char field22C3;
    unsigned char pad22C4[0x1F4];
    float stick_magnitude;
} HopPlayer;
typedef struct {
    unsigned char pad0[0x158];
    float yaw;
    unsigned char pad15C[0x370 - 0x15C];
    HopVector direction;
} HopSavedState;
#define HOP_SAVED (*(HopSavedState *)D_L00_001B8C80)

extern f32 math_approach_with_velocity(f32 *position, f32 target, f32 *velocity,
                         f32 acceleration, f32 damping, f32 limit, s32 direction);


typedef struct {
    u8 pad00[0x7A8];
    f32 field7A8;
    f32 field7AC;
    f32 field7B0;
    f32 field7B4;
    u8 pad7B8[0x2290 - 0x7B8];
    u32 field2290;
    u32 field2294;
} HeroStateView;

/* Check the hero's surface contact and optionally apply its movement impulse. */

/* func_L04_002DB970 is defined in L04_002CC748-collision-g8.c. */

/* func_L04_002DBE70 is defined in L04_002CC748-movement.c. */

/* Per-state airborne steering; shares the hop-velocity state cases with
   rac1-decomp's hero_update_hop_velocity. */
void hero_update_airborne_steering(void) {
    float probe_start[4], probe_end[4], yaw, speed, rate;

    if ((*(HopPlayer *)((HeroStateView *)&g_hero)).state == 10) {
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((*(HopPlayer *)((HeroStateView *)&g_hero)).momentum.f, (*(HopPlayer *)((HeroStateView *)&g_hero)).move_impulse.f);
        (*(HopPlayer *)((HeroStateView *)&g_hero)).ground_speed = (*(HopPlayer *)((HeroStateView *)&g_hero)).flat_speed;
    } else if ((*(HopPlayer *)((HeroStateView *)&g_hero)).state == 16) {
        if ((*(HopPlayer *)((HeroStateView *)&g_hero)).state_timer >= 55) {
            ApproachValue(&(*(HopPlayer *)((HeroStateView *)&g_hero)).jump_gravity, 0.0069444444961845875f, 0.0019444444915279746f);
        }
        if ((*(HopPlayer *)((HeroStateView *)&g_hero)).state_timer < 55) {
            (*(HopPlayer *)((HeroStateView *)&g_hero)).target_speed = (*(HopPlayer *)((HeroStateView *)&g_hero)).field454;
        } else {
            (*(HopPlayer *)((HeroStateView *)&g_hero)).target_speed = 0.05833333730697632f;
        }
        hero_approach_speed(0.012222222983837128f, 0.0125f);
        cam_set_view_space_vector_length((*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f, (*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f, 0.0f);
        cam_offset_point_by_side_direction((*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f, (*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f, (*(HopPlayer *)((HeroStateView *)&g_hero)).ground_speed);
    } else if ((*(HopPlayer *)((HeroStateView *)&g_hero)).state == 27) {
        if ((*(HopPlayer *)((HeroStateView *)&g_hero)).state_timer >= 41) {
            hero_steer_heading(0, 0.04f, 0.2f, 0.2501639127731323f);
            ApproachHeroVelocity(0.0055555556900799274f);
        }
        if ((*(HopPlayer *)((HeroStateView *)&g_hero)).anim_frame >= 13.0f && (*(HopPlayer *)((HeroStateView *)&g_hero)).anim_frame <= 30.0f) {
            if ((*(HopPlayer *)((HeroStateView *)&g_hero)).anim_frame > 27.0f) {
                ApproachValue(&(*(HopPlayer *)((HeroStateView *)&g_hero)).ledge_jump_speed, 0.0f, 0.002222222276031971f);
            } else {
                ApproachValue(&(*(HopPlayer *)((HeroStateView *)&g_hero)).ledge_jump_speed, 0.03333333507180214f, 0.002222222276031971f);
            }
        }
        probe_start[1] = 0.0f;
        probe_start[0] = (*(HopPlayer *)((HeroStateView *)&g_hero)).ledge_jump_speed;
        probe_start[2] = FastVecDot((*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f, (*(HopPlayer *)((HeroStateView *)&g_hero)).field20.f);
        matrix_mul_vec3((*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f, probe_start, &(*(HopPlayer *)((HeroStateView *)&g_hero)));
    } else if ((*(HopPlayer *)((HeroStateView *)&g_hero)).state == 72) {
        if ((*(HopPlayer *)((HeroStateView *)&g_hero)).anim_frame >= 5.0f && (*(HopPlayer *)((HeroStateView *)&g_hero)).anim_frame <= 18.0f) {
            if ((*(HopPlayer *)((HeroStateView *)&g_hero)).anim_frame > 15.0f) {
                ApproachValue(&(*(HopPlayer *)((HeroStateView *)&g_hero)).ledge_jump_speed, 0.0f, 0.002222222276031971f);
            } else {
                ApproachValue(&(*(HopPlayer *)((HeroStateView *)&g_hero)).ledge_jump_speed, 0.02083333395421505f, 0.002222222276031971f);
            }
        }
        probe_start[1] = 0.0f;
        probe_start[0] = (*(HopPlayer *)((HeroStateView *)&g_hero)).ledge_jump_speed;
        probe_start[2] = FastVecDot((*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f, (*(HopPlayer *)((HeroStateView *)&g_hero)).field20.f);
        matrix_mul_vec3((*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f, probe_start, &(*(HopPlayer *)((HeroStateView *)&g_hero)));
    } else if ((*(HopPlayer *)((HeroStateView *)&g_hero)).state == 11) {
        (*(HopPlayer *)((HeroStateView *)&g_hero)).move_yaw = (*(HopPlayer *)((HeroStateView *)&g_hero)).takeoff_yaw;
        qcopy((*(HopPlayer *)((HeroStateView *)&g_hero)).move_dir.f, (*(HopPlayer *)((HeroStateView *)&g_hero)).field480.f);
        hero_steer_heading(0, 0.04f, 0.2f, 0.116355299949646f);
        if ((*(HopPlayer *)((HeroStateView *)&g_hero)).field4D4 != 3) {
            (*(HopPlayer *)((HeroStateView *)&g_hero)).ground_speed = (*(HopPlayer *)((HeroStateView *)&g_hero)).air_target_speed;
        } else {
            (*(HopPlayer *)((HeroStateView *)&g_hero)).ground_speed = 0.0f;
        }
        if ((*(HopPlayer *)((HeroStateView *)&g_hero)).field52D) {
            float drift = (*(HopPlayer *)((HeroStateView *)&g_hero)).stick_magnitude * 0.0833333358168602f;

            if (drift < 0.03333333507180214f) drift = 0.03333333507180214f;
            ApproachValue(&(*(HopPlayer *)((HeroStateView *)&g_hero)).high_jump_drift_speed, drift, 0.010277777910232544f);
            (*(HopPlayer *)((HeroStateView *)&g_hero)).ground_speed = (*(HopPlayer *)((HeroStateView *)&g_hero)).flat_speed;
        } else if ((*(HopPlayer *)((HeroStateView *)&g_hero)).field49E && (*(HopPlayer *)((HeroStateView *)&g_hero)).field4AE < 12) {
            ApproachValue(&(*(HopPlayer *)((HeroStateView *)&g_hero)).high_jump_drift_speed, 0.0f, 0.002222222276031971f);
        } else {
            ApproachValue(&(*(HopPlayer *)((HeroStateView *)&g_hero)).high_jump_drift_speed, 0.07f, 0.002222222276031971f);
        }
        if (!(*(HopPlayer *)((HeroStateView *)&g_hero)).field22C3) {
            (*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f[0] = FastCos((*(HopPlayer *)((HeroStateView *)&g_hero)).high_jump_drift_yaw) * (*(HopPlayer *)((HeroStateView *)&g_hero)).high_jump_drift_speed;
            (*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f[1] = FastSin((*(HopPlayer *)((HeroStateView *)&g_hero)).high_jump_drift_yaw) * (*(HopPlayer *)((HeroStateView *)&g_hero)).high_jump_drift_speed;
        } else {
            cam_set_view_space_vector_length(probe_start, (*(HopPlayer *)((HeroStateView *)&g_hero)).field470.f, (*(HopPlayer *)((HeroStateView *)&g_hero)).high_jump_drift_speed);
            cam_set_view_space_height(probe_start, probe_start, 0.0f);
            cam_set_view_space_vector_length((*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f, (*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f, 0.0f);
            FastVecAdd((*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f, (*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f, probe_start);
        }
        if (!(*(HopPlayer *)((HeroStateView *)&g_hero)).field22C3 && !(*(HopPlayer *)((HeroStateView *)&g_hero)).field52D) {
            float drift = (*(HopPlayer *)((HeroStateView *)&g_hero)).air_target_speed * FastSin(FastDiffRots((*(HopPlayer *)((HeroStateView *)&g_hero)).takeoff_yaw, (*(HopPlayer *)((HeroStateView *)&g_hero)).high_jump_drift_yaw));

            (*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f[0] += FastCos((*(HopPlayer *)((HeroStateView *)&g_hero)).takeoff_yaw) * drift;
            (*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f[1] += FastSin((*(HopPlayer *)((HeroStateView *)&g_hero)).takeoff_yaw) * drift;
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((*(HopPlayer *)((HeroStateView *)&g_hero)).momentum.f, (*(HopPlayer *)((HeroStateView *)&g_hero)).move_impulse.f);
    } else if ((*(HopPlayer *)((HeroStateView *)&g_hero)).state == 17) {
        (*(HopPlayer *)((HeroStateView *)&g_hero)).move_yaw = (*(HopPlayer *)((HeroStateView *)&g_hero)).field4F0.f[3];
        qcopy((*(HopPlayer *)((HeroStateView *)&g_hero)).move_dir.f, (*(HopPlayer *)((HeroStateView *)&g_hero)).field4F0.f);
        if ((*(HopPlayer *)((HeroStateView *)&g_hero)).state_timer >= 10) {
            hero_steer_heading(-1, 0.041999999433755875f, 0.2f, 0.1978040188550949f);
        }
        if ((*(HopPlayer *)((HeroStateView *)&g_hero)).state_timer >= 9) {
            if (!(*(HopPlayer *)((HeroStateView *)&g_hero)).field348) {
                (*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f[0] = FastCos((*(HopPlayer *)((HeroStateView *)&g_hero)).move_yaw) * 0.08166667073965073f;
                (*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f[1] = FastSin((*(HopPlayer *)((HeroStateView *)&g_hero)).move_yaw) * 0.08166667073965073f;
            } else {
                cam_set_view_space_vector_length((*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f, (*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f, 0.0f);
                vec_scale_to_length(probe_start, (*(HopPlayer *)((HeroStateView *)&g_hero)).move_dir.f, 0.08166667073965073f);
                FastVecAdd((*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f, (*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f, probe_start);
            }
        }
        (*(HopPlayer *)((HeroStateView *)&g_hero)).ground_speed = (*(HopPlayer *)((HeroStateView *)&g_hero)).flat_speed;
    } else if ((*(HopPlayer *)((HeroStateView *)&g_hero)).state == 0x81 && !g_hero_height_zone_active) {
        hero_steer_heading(0, 0.04f, 0.2f, (*(HopPlayer *)((HeroStateView *)&g_hero)).field494);
        (*(HopPlayer *)((HeroStateView *)&g_hero)).ground_speed = 0.0f;
    } else {
        if ((*(HopPlayer *)((HeroStateView *)&g_hero)).state == 44) {
            yaw = (*(HopPlayer *)((HeroStateView *)&g_hero)).yaw;
            (*(HopPlayer *)((HeroStateView *)&g_hero)).yaw_error = math_approach_with_velocity(&yaw, (*(HopPlayer *)((HeroStateView *)&g_hero)).move_yaw, &(*(HopPlayer *)((HeroStateView *)&g_hero)).yaw_rate,
                                      0.018f, 0.2f, 0.12217307090759277f, 0);
            {
                float delta = fast_subtract_rotations(yaw, (*(HopPlayer *)((HeroStateView *)&g_hero)).yaw);

                hero_start_pose_offset(0.0f, 0.0f, delta);
            }
        } else {
            float saved = (*(HopPlayer *)((HeroStateView *)&g_hero)).move_yaw;

            qcopy(probe_start, (*(HopPlayer *)((HeroStateView *)&g_hero)).move_dir.f);
            if ((*(HopPlayer *)((HeroStateView *)&g_hero)).field1454) {
                (*(HopPlayer *)((HeroStateView *)&g_hero)).move_yaw = HOP_SAVED.yaw;
                qcopy((*(HopPlayer *)((HeroStateView *)&g_hero)).move_dir.f, HOP_SAVED.direction.f);
            }
            hero_steer_heading(0, 0.04f, 0.2f, (*(HopPlayer *)((HeroStateView *)&g_hero)).field494);
            if ((*(HopPlayer *)((HeroStateView *)&g_hero)).field1454) {
                (*(HopPlayer *)((HeroStateView *)&g_hero)).field1458 = saved;
                qcopy((*(HopPlayer *)((HeroStateView *)&g_hero)).field1440.f, probe_start);
                (*(HopPlayer *)((HeroStateView *)&g_hero)).move_yaw = saved;
                qcopy((*(HopPlayer *)((HeroStateView *)&g_hero)).move_dir.f, (*(HopPlayer *)((HeroStateView *)&g_hero)).field1440.f);
            }
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((*(HopPlayer *)((HeroStateView *)&g_hero)).momentum.f, (*(HopPlayer *)((HeroStateView *)&g_hero)).move_impulse.f);
        rate = 0.0055555556900799274f;
        if ((*(HopPlayer *)((HeroStateView *)&g_hero)).target_speed < g_hero_airborne_speed_limit * 0.0033333336468786f) {
            if ((*(HopPlayer *)((HeroStateView *)&g_hero)).control_mode == 2) {
                float decel = (*(HopPlayer *)((HeroStateView *)&g_hero)).fieldA84;

                if ((*(HopPlayer *)((HeroStateView *)&g_hero)).field1492) decel = 0.000047222223947152495f;
                speed = cam_get_view_space_vector_length((*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f);
                ApproachValue(&speed, 0.0f, decel);
                cam_set_view_space_vector_length((*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f, (*(HopPlayer *)((HeroStateView *)&g_hero)).velocity.f, speed);
                return;
            }
            if ((*(HopPlayer *)((HeroStateView *)&g_hero)).field34A) {
                rate = 0.003055555745959282f;
            } else if ((*(HopPlayer *)((HeroStateView *)&g_hero)).field524) {
                rate = 0.0005555555690079927f;
            } else {
                rate = 0.002222222276031971f;
            }
        }
        if ((*(HopPlayer *)((HeroStateView *)&g_hero)).field528 && (*(HopPlayer *)((HeroStateView *)&g_hero)).field1492) {
            rate = 0.00013888889225199819f;
            if ((*(HopPlayer *)((HeroStateView *)&g_hero)).stick_magnitude > 0.9f) {
                BuildOffsetVectorPair(probe_start, probe_end, 0, 0.5f, -1.5f);
                probe_start[0] += FastCos((*(HopPlayer *)((HeroStateView *)&g_hero)).move_yaw) * 0.7f;
                probe_start[1] += FastSin((*(HopPlayer *)((HeroStateView *)&g_hero)).move_yaw) * 0.7f;
                probe_end[0] += FastCos((*(HopPlayer *)((HeroStateView *)&g_hero)).move_yaw) * 0.7f;
                probe_end[1] += FastSin((*(HopPlayer *)((HeroStateView *)&g_hero)).move_yaw) * 0.7f;
                if (CollLine(probe_start, probe_end, 2, 0, 0) && GetCollHitMaterial() != 7) {
                    (*(HopPlayer *)((HeroStateView *)&g_hero)).target_speed = 0.0833333358168602f;
                    rate = 0.0027777778450399637f;
                }
            }
            if ((*(HopPlayer *)((HeroStateView *)&g_hero)).state == 15) {
                hero_resolve_stick_direction(0, 0.0416666679084301f);
                rate = 0.0008333333535119891f;
            }
            if ((*(HopPlayer *)((HeroStateView *)&g_hero)).field320 > 0.2617994248867035f) {
                (*(HopPlayer *)((HeroStateView *)&g_hero)).target_speed = 0.0f;
                rate = (*(HopPlayer *)((HeroStateView *)&g_hero)).field320 * 0.003183098277077079f;
            }
        }
        ApproachHeroVelocity(rate);
    }
}
#undef HOP_SAVED

#define NOT_SDA __attribute__((section(".data")))


/* rac1-decomp src/core/00118A40.c: func_00118EC0 */

typedef int L04Quad __attribute__((mode(TI)));





extern s32 FloatToInt(f32 value);
extern s32 math_random_int_below(s32 limit);
extern void vec_scale_to_length(f32 *dst, f32 *a, f32 len);
extern void FastVecSub(f32 *dst, f32 *a, f32 *b);

/* the level's pointer to the byte the record carries in its second flag byte */
extern u32 g_part_tex_sparkle;
extern u32 g_part_tex_streak;

/* func_L04_0030C4C0 is matched in L04_0030C4C0.c (built with -frac2-qcopy and -g). */


typedef struct {
    u8 pad00[0x44];
    s16 count;
    u8 pad46[0x18C - 0x46];
    u32 mobs[1];          /* the array the count field bounds */
} MobListStruct;

/* the list of mobs: level 04 has it at 0x001BD380, every level at its own address */
extern MobListStruct g_level_update_mob_list;

/* shared callee, named by its catalogue row (04:0031D3C8) */
extern void UpdateEquipmentPieces(void *mob);
extern void math_store_angle_update_result(void *mob, void *p, s32 a2, s32 a3, f32 alpha);

/* Walks the list of mobs: the ones of type 0xE29 get the 0x800 flag, the ones of type
   0xD54 are handed to func_002E64A0, and the ones of type 0xFA0 with a 0x68 pointer
   get that pointer's block (from +0xC) to func_L00_00326048. */

/* sched1 hoists the last statement of */

/* func_L04_0033D0C0 is defined in L04_0033D0C0.c. */



/* func_L04_00344568 is in L04_002CC748-axis.c. */

extern f32 FastVecDot(void *a, void *b);
extern void transform_vector(void *a, void *b, void *c);

/* Copies the caller's matrix into a local one, takes the two aim angles off
   the target vector, springs one of them, and turns the copy by the three
   angles before handing its axes to the caller. */

typedef struct {
    u8 pad00[0x18E];
    s16 head;
    s32 count;
    u8 pad194[0x13C];
    f32 history[30];
} PadHistory;

extern PadHistory g_pad_state;

/* Returns the float steps entries back from the head of a 30-entry history ring (steps capped
   at the ring's count); RAC1's read_pad_float_history. */

/* the level's pointer to the byte the record carries in its second flag byte */

/* the block at +0x20 of the record of kind 0x1A: what func_002BE7E8 reads to keep
   the effect on its target or on one of the target's joints */


/* Builds the record of kind 0x1A that follows TARGET for DURATION frames, with COLOR
   and its alpha byte: it starts at the target, or at its joint JOINT moved 0.4 toward
   D_L04_001B9680 when JOINT is not -1. */

extern s32 FloatToInt(f32);
extern f32 math_random_float_range(f32, f32);
extern s32 math_random_int_below(s32);
/* func_L04_0035F3E0 is defined in L04_0035F3E0-qcopy.c. */

typedef int TI128 __attribute__((mode(TI)));
extern void part_kill(void *);
extern void FastVecAdd(void *, void *, void *);
extern float FastVecLength(void *);
extern float IntToFloat(int);

/* Same body as func_002C7620, with this function's own callees. */

/* func_L04_00363690 is defined in L04_00363690-qcopy.c. */

/* func_L04_00363CA0 is matched in L04_00363CA0.c (built with -frac2-qcopy). */

/* func_L04_00365300 is defined in L04_00365300.c. */

/* func_L04_003A0FC8 is in L04_003A0FC8-g8.c. */



/* clears the three grids of every ripple patch and sets the patch's header fields */

/* func_L04_0039FEA8 is matched in L04_0039FEA8.c (built with -g). */

/* func_L04_0039FEF0 is matched in L04_0039FEF0-g8.c (built with -G8). */


extern void RippleDisturb(u32 a0, u32 a1, void *a2);

/* Cull a water grid tile against the near and far clip volumes, then submit it.
 * Adapted from RAC1 cull_and_submit_water_grid_tile (GPL-3.0), itself adapted
 * from Lombyte src/overlays/shared/gameplay/entities/002b8c08.c. */

/* Build the eight cardinal and diagonal neighbor indices for each water tile. */

/* Record the neighboring cells of the 16-unit grid. */

/* returns the packed header's signed rounded sixteen-byte block count in word units */

/* func_L04_003A15C0 is in L04_002CC748-water-header.c. */

/* func_L04_003A1868 is in L04_002CC748-lighting-g8.c. */

/* Toggle the water controller, animate its height, and disturb its ripple tiles. */

extern u32 FastDecTimer(u8 *ptr);

/* func_L04_003A1FE0 is matched in L04_002CC748-g8.c (built with -G8). */

typedef struct {
    u32 value;
    float factor;
    u32 pad[2];
} TblEntry;
typedef struct {
    TblEntry entries[64];
    u32 count;
} Tbl;
extern Tbl g_water_splash_table;

extern unsigned char g_bouncing_weapon_index;
extern void FastVecScale(void *, void *, float);
typedef unsigned int B352Quad __attribute__((mode(TI)));
typedef union { B352Quad q; float f[4]; } Vec;
typedef struct { char pad[0x18]; char *hit; int count; Vec point; char gap[0x10]; Vec normal; } Collision;
extern int g_debris_l04_model_id __attribute__((sda));
extern Collision g_probe_hit;
extern int CollLine(void *, void *, int, void *, void *);

/* func_L04_003C3BA0 is matched in L04-particle-emitter-g8.c. */

/* A sixteen-byte record per spawn slot: three floats the level fills in. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} L04SpawnRecord;

extern L04SpawnRecord g_particle_positions[];
extern f32 g_particle_speeds[];
extern f32 g_particle_sizes[];
extern f32 g_particle_uv_offsets[];
extern f32 g_particle_life_rates[];
extern u8 g_particle_sprite_flags[];
extern u16 g_particle_fade_in_timers[];
extern u16 g_particle_fade_out_timers[];
extern u16 g_particle_delay_timers[];
#ifndef MACRO_ADDR
#define MACRO_ADDR __attribute__((section(".sdata")))
#endif
extern s32 g_particle_life_step MACRO_ADDR;
extern u16 g_particle_life_reload MACRO_ADDR;
extern f32 math_random_signed_float_range(f32 a0, f32 a1);
extern f32 math_random_float_range(f32 a0, f32 a1);

/* A sixteen-byte record per spawn slot (L04SpawnRecord, above). */

extern L04SpawnRecord g_particle_positions[];
extern f32 g_particle_speeds[];
extern f32 g_particle_sizes[];
extern f32 g_particle_uv_offsets[];
extern f32 g_particle_life_rates[];
extern u8 g_particle_sprite_flags[];
extern u16 g_particle_fade_in_timers[];
extern u16 g_particle_fade_out_timers[];
extern u16 g_particle_delay_timers[];
extern s32 g_particle_life_step;
extern u16 g_particle_life_reload;

extern f32 math_random_signed_float_range(f32 a0, f32 a1);
extern f32 math_random_float_range(f32 a0, f32 a1);

extern u32 g_running_total __attribute__((sda));

/* adds VALUE to the running total and returns the total as it was before */
