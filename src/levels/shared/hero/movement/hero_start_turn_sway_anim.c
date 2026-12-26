#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FallingDebris2Vars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} FallingDebris2Vars;

typedef struct { float v[4]; } RibbonPoint;
typedef struct {
    float vertex[4][4]; unsigned int color[4]; float uv[8]; u64 state[4];
} RibbonPacket;
extern void gfx_init_quad_packet_state(void *, int, int, int);
extern void draw_world_quad(void *, int, int);
extern void FastVecCross(void *, void *, void *);

extern void FastVecScale(void *, void *, float);
extern float g_water_tile_half_x MACRO_ADDR, g_water_tile_half_y MACRO_ADDR;
extern char g_camera_l04_position[];
extern void transform_vector(void *, void *, void *);
extern int is_vector_outside_clip(void *);
extern void ripple_emit_sub_block(int, int);

extern int g_hero_mode_state[] __attribute__((sda));
extern unsigned char g_contact_hit_flag MACRO_ADDR;
extern unsigned char g_bolt_multiplier MACRO_ADDR;
extern char g_surface_table[];
extern float fade_get_value(void);
extern float fade_reduce_value(float);
extern void hero_clear_tracked_slots(void);
extern void FastVecSub(f32 *,f32 *,f32 *);
extern void hero_build_relative_point(void *,int,float,float,float);
extern s32 hero_l04_set_move_state(int,int);
extern char *moby_get_hit(void *,int,int);
extern void AdjustPlayerHealth(int);
extern int hero_play_sound(int,int);
extern void hero_flatten_push_vector(void *,int,float,float);
extern void cam_scale_view_space_height(void *,void *,float);
typedef union {
    unsigned char b[0x2500];
    short h[0x1280];
    int i[0x940];
    float f[0x940];
    char *p[0x940];
} GroundHero;

typedef struct {
    u8 pad00[0x7A8];
    f32 field7A8, field7AC, field7B0, field7B4;
    u8 pad7B8[0x2290 - 0x7B8];
    u32 field2290, field2294, field2298, field229C;
} RippleHero;
extern void STUB_printf(void *, int, int, int, int);
extern void water_select_table_slot(void *, int, int);
extern float math_random_float_range(float, float);
extern void func_002FD1B8_ripple(void *, int, int, float, float, float, float) __asm__("func_002FD1B8");
extern int point_in_path_xy(void *, void *, int);
extern float FastAddRotations(float, float);
extern int math_random_int_below(int);
extern char g_str_water_controller_fmt[];
extern char *g_route_path_table[];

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
extern unsigned char g_camera_l04_state[];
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
#define HOP_SAVED (*(HopSavedState *)D_L04_001B9540)

extern f32 math_approach_with_velocity(f32 *position, f32 target, f32 *velocity,
                         f32 acceleration, f32 damping, f32 limit, s32 direction);

typedef struct {
    u32 unknown;
    s32 data_offset;
    s32 length;
    s32 extra;
} PackedHeaderCountView;


typedef struct {
    u8 pad00[0x7A8];
    f32 field7A8;
    f32 field7AC;
    f32 field7B0;
    f32 field7B4;
    u8 pad7B8[0x2290 - 0x7B8];
    u32 field2290;
    u32 field2294;
} HeroSwayState;
extern void math_update_wrapped_angle_offset(u32 a0, void *a1, void *a2, f32 f0, f32 f1, f32 f2);
extern void moby_scale_owner_words_by_angles(u32 a0, void *a1, void *a2, f32 f0, f32 f1, f32 f2);
/* Starts the hero's turn-and-sway animation when in the matching state. */
void hero_start_turn_sway_anim(void) {
    if (g_hero.state.current != HERO_STATE_FREEZE_IN_WATER)
        return;
    math_update_wrapped_angle_offset((u32)g_hero.moby, &g_hero.bob_phase, &g_hero.bob_offset,
                  0.3f, 0.116355299949646f, -1.0f);
}

/* Starts the second hero sway animation when in the matching state. */
void hero_start_second_sway_anim(void) {
    if (g_hero.state.current != HERO_STATE_FREEZE_IN_WATER)
        return;
    moby_scale_owner_words_by_angles((u32)g_hero.moby, &g_hero.rock_phase_a, &g_hero.rock_phase_b,
                  0.174532949924469f, 0.02617994323372841f, 0.03490659222006798f);
}

/* Check the hero's surface contact and optionally apply its movement impulse. */
int hero_check_surface_contact(int update) {
    char *surface_entry;
    Moby *surface_moby;
    HopVector delta;
    int is_special;
    float impulse_amount;

    if ((*(GroundHero *)((HeroSwayState *)&g_hero)).i[0x229C / 4] == 20) return 0;
    if ((*(GroundHero *)((HeroSwayState *)&g_hero)).i[0x229C / 4] == 7) return 0;
    if ((*(GroundHero *)((HeroSwayState *)&g_hero)).i[0x2294 / 4] == 0x31) return 0;
    if ((*(GroundHero *)((HeroSwayState *)&g_hero)).h[0x1DC / 2]) return 0;
    if (g_hero_mode_state[0]) return 0;
    (*(GroundHero *)((HeroSwayState *)&g_hero)).i[0x249C / 4] = 0;
    surface_moby = (*(GroundHero *)((HeroSwayState *)&g_hero)).p[0x2290 / 4];
    if (surface_moby->hit_slot == 255) return 0;
    surface_entry = g_surface_table + surface_moby->hit_slot * 64;
    if (*(char **)((u8 *)surface_entry + 0x38) != surface_moby) return 0;
    if (!(*(int *)((u8 *)surface_entry + 0x24) & 9)) return 0;
    if (*(float *)((u8 *)surface_entry + 0x2C) != 0.0f) {
        g_contact_hit_flag = 0;
        g_bolt_multiplier = 1;
    }
    if (fade_get_value() != 0.0f && !(*(GroundHero *)((HeroSwayState *)&g_hero)).b[0x22B4]) {
        *(float *)((u8 *)surface_entry + 0x2C) = fade_reduce_value(*(float *)((u8 *)surface_entry + 0x2C));
        if (*(float *)((u8 *)surface_entry + 0x2C) == 0.0f) return 0;
    }
    (*(GroundHero *)((HeroSwayState *)&g_hero)).p[0x249C / 4] = *(char **)((u8 *)surface_entry + 0x20);
    if (!update) return 1;
    hero_clear_tracked_slots();
    is_special = 0;
    if (*(int *)((u8 *)surface_entry + 0x30) & 1) {
        qcopy(&delta, surface_entry + 0x10);
        if (*(float *)((u8 *)surface_entry + 0x1C) == 5627.925f) is_special = 1;
    } else if (*(char **)((u8 *)surface_entry + 0x20)) {
        FastVecSub(delta.f, (float *)((*(GroundHero *)((HeroSwayState *)&g_hero)).b + 0x80),
                     (float *)(*(char **)((u8 *)surface_entry + 0x20) + 0x10));
    } else {
        hero_build_relative_point(&delta, 0, -1.0f, 0.0f, 0.0f);
    }
    if (!(*(GroundHero *)((HeroSwayState *)&g_hero)).b[0x22B4]) {
        Moby *surface_moby = (*(GroundHero *)((HeroSwayState *)&g_hero)).p[0x249C / 4];
        if (surface_moby && (surface_moby->oclass == 0x4EB /* moby class 1259 */ || surface_moby->oclass == 0x558 /* moby class 1368 */)) {
            hero_l04_set_move_state(HERO_STATE_ELECTRIC_DEATH, 1);
            return 1;
        }
        if (((*(GroundHero *)((HeroSwayState *)&g_hero)).i[0x2294 / 4] == 1 ||
             (*(GroundHero *)((HeroSwayState *)&g_hero)).i[0x2294 / 4] == 0x1D || (*(GroundHero *)((HeroSwayState *)&g_hero)).i[0x1500 / 4]) &&
            !(*(int *)((u8 *)surface_entry + 0x24) & 8)) {
            Moby *surface_moby = moby_get_hit((*(GroundHero *)((HeroSwayState *)&g_hero)).p[0x2290 / 4], 1, 0);
            if (surface_moby) AdjustPlayerHealth(FloatToInt(surface_moby->scale));
            if (!(*(GroundHero *)((HeroSwayState *)&g_hero)).i[0x24CC / 4]) hero_l04_set_move_state(HERO_STATE_HURT, 1);
            (*(GroundHero *)((HeroSwayState *)&g_hero)).h[0x1DC / 2] = 0x4D;
            if (!(*(GroundHero *)((HeroSwayState *)&g_hero)).h[0x21C / 2]) (*(GroundHero *)((HeroSwayState *)&g_hero)).h[0x21C / 2] = 0x12;
            hero_play_sound(20, 0);
            return 0;
        }
        if ((*(GroundHero *)((HeroSwayState *)&g_hero)).i[0x229C / 4] == 0x12) hero_l04_set_move_state(HERO_STATE_WATER_SURFACE_HURT, 1);
        else if ((*(GroundHero *)((HeroSwayState *)&g_hero)).i[0x229C / 4] == 0x11) hero_l04_set_move_state(HERO_STATE_SWIM_HURT, 1);
        else if (*(int *)((u8 *)surface_entry + 0x24) & 8) hero_l04_set_move_state(HERO_STATE_SURFACE_HURT, 1);
        else hero_l04_set_move_state(HERO_STATE_HURT, 1);
        if ((*(GroundHero *)((HeroSwayState *)&g_hero)).i[0x2294 / 4] == 0x8C) {
            qzero(&delta);
        } else {
            impulse_amount = 0.055000003427267075f;
            if ((*(GroundHero *)((HeroSwayState *)&g_hero)).b[0x1497]) impulse_amount = 0.0f;
            hero_flatten_push_vector(&delta, is_special, impulse_amount, 0.028333336f);
            if (is_special && *(unsigned char *)((u8 *)surface_entry + 0x28) == 4)
                cam_scale_view_space_height(&delta, &delta, 2.0f);
        }
    }
    FastVecAdd((*(GroundHero *)((HeroSwayState *)&g_hero)).b + 0xF0, (*(GroundHero *)((HeroSwayState *)&g_hero)).b + 0xF0, &delta);
    FastVecAdd((*(GroundHero *)((HeroSwayState *)&g_hero)).b + 0x110, (*(GroundHero *)((HeroSwayState *)&g_hero)).b + 0x110, &delta);
    return 1;
}


/* func_L04_002DB970 is defined in L04_002CC748-collision-g8.c. */

/* func_L04_002DBE70 is defined in L04_002CC748-movement.c. */

/* Per-state airborne steering; shares the hop-velocity state cases with
   rac1-decomp's hero_update_hop_velocity. */
void hero_steer_airborne_by_state(void) {
    float probe_start[4], probe_end[4], yaw, speed, rate;

    if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).state == 10) {
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((*(HopPlayer *)((HeroSwayState *)&g_hero)).momentum.f, (*(HopPlayer *)((HeroSwayState *)&g_hero)).move_impulse.f);
        (*(HopPlayer *)((HeroSwayState *)&g_hero)).ground_speed = (*(HopPlayer *)((HeroSwayState *)&g_hero)).flat_speed;
    } else if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).state == 16) {
        if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).state_timer >= 55) {
            ApproachValue(&(*(HopPlayer *)((HeroSwayState *)&g_hero)).jump_gravity, 0.0069444444961845875f, 0.0019444444915279746f);
        }
        if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).state_timer < 55) {
            (*(HopPlayer *)((HeroSwayState *)&g_hero)).target_speed = (*(HopPlayer *)((HeroSwayState *)&g_hero)).field454;
        } else {
            (*(HopPlayer *)((HeroSwayState *)&g_hero)).target_speed = 0.05833333730697632f;
        }
        hero_approach_speed(0.012222222983837128f, 0.0125f);
        cam_set_view_space_vector_length((*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f, (*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f, 0.0f);
        cam_offset_point_by_side_direction((*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f, (*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f, (*(HopPlayer *)((HeroSwayState *)&g_hero)).ground_speed);
    } else if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).state == 27) {
        if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).state_timer >= 41) {
            hero_steer_heading(0, 0.04f, 0.2f, 0.2501639127731323f);
            ApproachHeroVelocity(0.0055555556900799274f);
        }
        if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).anim_frame >= 13.0f && (*(HopPlayer *)((HeroSwayState *)&g_hero)).anim_frame <= 30.0f) {
            if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).anim_frame > 27.0f) {
                ApproachValue(&(*(HopPlayer *)((HeroSwayState *)&g_hero)).ledge_jump_speed, 0.0f, 0.002222222276031971f);
            } else {
                ApproachValue(&(*(HopPlayer *)((HeroSwayState *)&g_hero)).ledge_jump_speed, 0.03333333507180214f, 0.002222222276031971f);
            }
        }
        probe_start[1] = 0.0f;
        probe_start[0] = (*(HopPlayer *)((HeroSwayState *)&g_hero)).ledge_jump_speed;
        probe_start[2] = FastVecDot((*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f, (*(HopPlayer *)((HeroSwayState *)&g_hero)).field20.f);
        matrix_mul_vec3((*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f, probe_start, &(*(HopPlayer *)((HeroSwayState *)&g_hero)));
    } else if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).state == 11) {
        (*(HopPlayer *)((HeroSwayState *)&g_hero)).move_yaw = (*(HopPlayer *)((HeroSwayState *)&g_hero)).takeoff_yaw;
        qcopy((*(HopPlayer *)((HeroSwayState *)&g_hero)).move_dir.f, (*(HopPlayer *)((HeroSwayState *)&g_hero)).field480.f);
        hero_steer_heading(0, 0.04f, 0.2f, 0.116355299949646f);
        if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).field4D4 != 3) {
            (*(HopPlayer *)((HeroSwayState *)&g_hero)).ground_speed = (*(HopPlayer *)((HeroSwayState *)&g_hero)).air_target_speed;
        } else {
            (*(HopPlayer *)((HeroSwayState *)&g_hero)).ground_speed = 0.0f;
        }
        if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).field52D) {
            float drift = (*(HopPlayer *)((HeroSwayState *)&g_hero)).stick_magnitude * 0.0833333358168602f;

            if (drift < 0.03333333507180214f) drift = 0.03333333507180214f;
            ApproachValue(&(*(HopPlayer *)((HeroSwayState *)&g_hero)).high_jump_drift_speed, drift, 0.010277777910232544f);
            (*(HopPlayer *)((HeroSwayState *)&g_hero)).ground_speed = (*(HopPlayer *)((HeroSwayState *)&g_hero)).flat_speed;
        } else if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).field49E && (*(HopPlayer *)((HeroSwayState *)&g_hero)).field4AE < 12) {
            ApproachValue(&(*(HopPlayer *)((HeroSwayState *)&g_hero)).high_jump_drift_speed, 0.0f, 0.002222222276031971f);
        } else {
            ApproachValue(&(*(HopPlayer *)((HeroSwayState *)&g_hero)).high_jump_drift_speed, 0.07f, 0.002222222276031971f);
        }
        if (!(*(HopPlayer *)((HeroSwayState *)&g_hero)).field22C3) {
            (*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f[0] = FastCos((*(HopPlayer *)((HeroSwayState *)&g_hero)).high_jump_drift_yaw) * (*(HopPlayer *)((HeroSwayState *)&g_hero)).high_jump_drift_speed;
            (*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f[1] = FastSin((*(HopPlayer *)((HeroSwayState *)&g_hero)).high_jump_drift_yaw) * (*(HopPlayer *)((HeroSwayState *)&g_hero)).high_jump_drift_speed;
        } else {
            cam_set_view_space_vector_length(probe_start, (*(HopPlayer *)((HeroSwayState *)&g_hero)).field470.f, (*(HopPlayer *)((HeroSwayState *)&g_hero)).high_jump_drift_speed);
            cam_set_view_space_height(probe_start, probe_start, 0.0f);
            cam_set_view_space_vector_length((*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f, (*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f, 0.0f);
            FastVecAdd((*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f, (*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f, probe_start);
        }
        if (!(*(HopPlayer *)((HeroSwayState *)&g_hero)).field22C3 && !(*(HopPlayer *)((HeroSwayState *)&g_hero)).field52D) {
            float drift = (*(HopPlayer *)((HeroSwayState *)&g_hero)).air_target_speed * FastSin(FastDiffRots((*(HopPlayer *)((HeroSwayState *)&g_hero)).takeoff_yaw, (*(HopPlayer *)((HeroSwayState *)&g_hero)).high_jump_drift_yaw));

            (*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f[0] += FastCos((*(HopPlayer *)((HeroSwayState *)&g_hero)).takeoff_yaw) * drift;
            (*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f[1] += FastSin((*(HopPlayer *)((HeroSwayState *)&g_hero)).takeoff_yaw) * drift;
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((*(HopPlayer *)((HeroSwayState *)&g_hero)).momentum.f, (*(HopPlayer *)((HeroSwayState *)&g_hero)).move_impulse.f);
    } else if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).state == 17) {
        (*(HopPlayer *)((HeroSwayState *)&g_hero)).move_yaw = (*(HopPlayer *)((HeroSwayState *)&g_hero)).field4F0.f[3];
        qcopy((*(HopPlayer *)((HeroSwayState *)&g_hero)).move_dir.f, (*(HopPlayer *)((HeroSwayState *)&g_hero)).field4F0.f);
        if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).state_timer >= 10) {
            hero_steer_heading(-1, 0.041999999433755875f, 0.2f, 0.1978040188550949f);
        }
        if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).state_timer >= 9) {
            if (!(*(HopPlayer *)((HeroSwayState *)&g_hero)).field348) {
                (*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f[0] = FastCos((*(HopPlayer *)((HeroSwayState *)&g_hero)).move_yaw) * 0.08166667073965073f;
                (*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f[1] = FastSin((*(HopPlayer *)((HeroSwayState *)&g_hero)).move_yaw) * 0.08166667073965073f;
            } else {
                cam_set_view_space_vector_length((*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f, (*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f, 0.0f);
                vec_scale_to_length(probe_start, (*(HopPlayer *)((HeroSwayState *)&g_hero)).move_dir.f, 0.08166667073965073f);
                FastVecAdd((*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f, (*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f, probe_start);
            }
        }
        (*(HopPlayer *)((HeroSwayState *)&g_hero)).ground_speed = (*(HopPlayer *)((HeroSwayState *)&g_hero)).flat_speed;
    } else if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).state == 0x81 && !g_hero_height_zone_active) {
        hero_steer_heading(0, 0.04f, 0.2f, (*(HopPlayer *)((HeroSwayState *)&g_hero)).field494);
        (*(HopPlayer *)((HeroSwayState *)&g_hero)).ground_speed = 0.0f;
    } else {
        if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).state == 44) {
            yaw = (*(HopPlayer *)((HeroSwayState *)&g_hero)).yaw;
            (*(HopPlayer *)((HeroSwayState *)&g_hero)).yaw_error = math_approach_with_velocity(&yaw, (*(HopPlayer *)((HeroSwayState *)&g_hero)).move_yaw, &(*(HopPlayer *)((HeroSwayState *)&g_hero)).yaw_rate,
                                      0.018f, 0.2f, 0.12217307090759277f, 0);
            {
                float delta = fast_subtract_rotations(yaw, (*(HopPlayer *)((HeroSwayState *)&g_hero)).yaw);

                hero_start_pose_offset(0.0f, 0.0f, delta);
            }
        } else {
            float saved = (*(HopPlayer *)((HeroSwayState *)&g_hero)).move_yaw;

            qcopy(probe_start, (*(HopPlayer *)((HeroSwayState *)&g_hero)).move_dir.f);
            if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).field1454) {
                (*(HopPlayer *)((HeroSwayState *)&g_hero)).move_yaw = HOP_SAVED.yaw;
                qcopy((*(HopPlayer *)((HeroSwayState *)&g_hero)).move_dir.f, HOP_SAVED.direction.f);
            }
            hero_steer_heading(0, 0.04f, 0.2f, (*(HopPlayer *)((HeroSwayState *)&g_hero)).field494);
            if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).field1454) {
                (*(HopPlayer *)((HeroSwayState *)&g_hero)).field1458 = saved;
                qcopy((*(HopPlayer *)((HeroSwayState *)&g_hero)).field1440.f, probe_start);
                (*(HopPlayer *)((HeroSwayState *)&g_hero)).move_yaw = saved;
                qcopy((*(HopPlayer *)((HeroSwayState *)&g_hero)).move_dir.f, (*(HopPlayer *)((HeroSwayState *)&g_hero)).field1440.f);
            }
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((*(HopPlayer *)((HeroSwayState *)&g_hero)).momentum.f, (*(HopPlayer *)((HeroSwayState *)&g_hero)).move_impulse.f);
        rate = 0.0055555556900799274f;
        if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).target_speed < g_hero_airborne_speed_limit * 0.0033333336468786f) {
            if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).control_mode == 2) {
                float decel = (*(HopPlayer *)((HeroSwayState *)&g_hero)).fieldA84;

                if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).field1492) decel = 0.000047222223947152495f;
                speed = cam_get_view_space_vector_length((*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f);
                ApproachValue(&speed, 0.0f, decel);
                cam_set_view_space_vector_length((*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f, (*(HopPlayer *)((HeroSwayState *)&g_hero)).velocity.f, speed);
                return;
            }
            if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).field34A) {
                rate = 0.003055555745959282f;
            } else if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).field524) {
                rate = 0.0005555555690079927f;
            } else {
                rate = 0.002222222276031971f;
            }
        }
        if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).field528 && (*(HopPlayer *)((HeroSwayState *)&g_hero)).field1492) {
            rate = 0.00013888889225199819f;
            if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).stick_magnitude > 0.9f) {
                BuildOffsetVectorPair(probe_start, probe_end, 0, 0.5f, -1.5f);
                probe_start[0] += FastCos((*(HopPlayer *)((HeroSwayState *)&g_hero)).move_yaw) * 0.7f;
                probe_start[1] += FastSin((*(HopPlayer *)((HeroSwayState *)&g_hero)).move_yaw) * 0.7f;
                probe_end[0] += FastCos((*(HopPlayer *)((HeroSwayState *)&g_hero)).move_yaw) * 0.7f;
                probe_end[1] += FastSin((*(HopPlayer *)((HeroSwayState *)&g_hero)).move_yaw) * 0.7f;
                if (CollLine(probe_start, probe_end, 2, 0, 0) && GetCollHitMaterial() != 7) {
                    (*(HopPlayer *)((HeroSwayState *)&g_hero)).target_speed = 0.0833333358168602f;
                    rate = 0.0027777778450399637f;
                }
            }
            if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).state == 15) {
                hero_resolve_stick_direction(0, 0.0416666679084301f);
                rate = 0.0008333333535119891f;
            }
            if ((*(HopPlayer *)((HeroSwayState *)&g_hero)).field320 > 0.2617994248867035f) {
                (*(HopPlayer *)((HeroSwayState *)&g_hero)).target_speed = 0.0f;
                rate = (*(HopPlayer *)((HeroSwayState *)&g_hero)).field320 * 0.003183098277077079f;
            }
        }
        ApproachHeroVelocity(rate);
    }
}
#undef HOP_SAVED

#define NOT_SDA __attribute__((section(".data")))

extern int r1_D_0012FCF0 NOT_SDA;

/* rac1-decomp src/core/00118A40.c: func_00118EC0 */
/* Clears a leftover global flag. */
void level_clear_leftover_flag(void) {
    r1_D_0012FCF0 = 0;
}

typedef int L04Quad __attribute__((mode(TI)));

/* the record the level's spawner builds: flag bytes, a halfword, a float,
   two sixteen-byte blocks and the fields that follow them */
typedef struct {
    u8  field00;
    u8  field01;
    u8  field02;
    u8  field03;
    u8  pad04[4];
    u8  field08;
    u8  field09;
    u16 field0A;
    f32 field0C;
    L04Quad field10;
    L04Quad field20;
    f32 field30;
    f32 field34;
    u16 field38;
} L04Record;

/* the second half of the record, at +0x20 */
typedef struct {
    u8  pad00[0xC];
    u32 field0C;
    f32 field10;
    f32 field14;
    u16 field18;
} L04RecordTail;

/* the record the level's other spawner builds: the same flag bytes, a word
   and a colour, then a sixteen-byte block and the fields that follow it */
typedef struct {
    u8  field00;
    u8  field01;
    u8  field02;
    u8  field03;
    u32 field04;
    u8  field08;
    u8  field09;
    u16 field0A;
    u32 field0C;
    L04Quad field10;
    u8  pad20[0xC];
    f32 field2C;
    L04Quad field30;
} L04Spawned;

/* the block at +0x30: a sixteen-byte vector and the float inside its last word */
typedef struct {
    L04Quad v;
} L04Vector;

extern void *part_alloc(s32 kind);
extern s32 FloatToInt(f32 value);
extern s32 math_random_int_below(s32 limit);
extern void vec_scale_to_length(f32 *dst, f32 *a, f32 len);
extern void FastVecSub(f32 *dst, f32 *a, f32 *b);

/* the level's pointer to the byte the record carries in its second flag byte */
extern u32 g_part_tex_sparkle;
extern u32 g_part_tex_streak;

/* func_L04_0030C4C0 is matched in L04_0030C4C0.c (built with -frac2-qcopy and -g). */

/* Draws a camera-facing ribbon along a polyline, one quad per segment; each point's fourth
   float is its half width.  The first segment uses first_texture, the last one last_texture
   and the others middle_texture. */
void DrawCameraFacingRibbon(RibbonPoint *line, int first_texture, int middle_texture,
                     int last_texture, int count, unsigned int color)
{
    RibbonPacket q;
    RibbonPoint *points;
    float camera[4];
    float cross[4];
    float side[4];
    float camera_delta[4];
    float segment[4];
    float width;
    int i = 0;
    int changed;

    changed = 0;
    qcopy(camera, g_camera_l04_position);
    points = line;
    line = 0;
    gfx_init_quad_packet_state(&q, first_texture, 0, 0x80);
    q.color[3] = color;
    q.color[2] = color;
    q.color[1] = color;
    q.color[0] = color;
    q.uv[0] = 0.0f;
    q.uv[1] = 0.0f;
    q.uv[2] = 1.0f;
    q.uv[3] = 0.0f;
    q.uv[4] = 0.0f;
    q.uv[5] = 1.0f;
    q.uv[6] = 1.0f;
    q.uv[7] = 1.0f;
    FastVecSub(camera_delta, points[0].v, camera);
    FastVecSub(segment, points[1].v, points[0].v);
    FastVecCross(cross, segment, camera_delta);
    width = points[0].v[3];
    vec_scale_to_length(side, cross, width);
    FastVecAdd(q.vertex[0], points[0].v, side);
    FastVecSub(q.vertex[1], points[0].v, side);
    for (i = 1; i < count; i++) {
        FastVecSub(camera_delta, points[i].v, camera);
        FastVecSub(segment, points[i].v, points[i - 1].v);
        FastVecCross(cross, segment, camera_delta);
        width = points[i].v[3];
        vec_scale_to_length(side, cross, width);
        FastVecAdd(q.vertex[2], points[i].v, side);
        FastVecSub(q.vertex[3], points[i].v, side);
        draw_world_quad(&q, 0, 0);
        if (!changed) {
            if (i == count - 2) gfx_init_quad_packet_state(&q, last_texture, 0, 0x80);
            else gfx_init_quad_packet_state(&q, middle_texture, 0, 0x80);
            changed = 1;
        } else if (i == count - 2) {
            gfx_init_quad_packet_state(&q, last_texture, 0, 0x80);
        }
        qcopy(q.vertex[0], q.vertex[2]);
        qcopy(q.vertex[1], q.vertex[3]);
    }
}


ASM_FUNC("asm/levels", func_L04_0030EDE0);

ASM_FUNC("asm/levels", func_L04_0030FA30);

typedef struct {
    u8 pad00[0x34];
    u16 flags;
    u8 pad36[0x68 - 0x36];
    u32 p68;
    u8 pad6C[0xAA - 0x6C];
    s16 type;
} MobStruct;

typedef struct {
    u8 pad00[0x44];
    s16 count;
    u8 pad46[0x18C - 0x46];
    u32 mobs[1];          /* the array the count field bounds */
} MobListStruct;

/* the list of mobs: level 04 has it at 0x001BD380, every level at its own address */
extern MobListStruct g_level_update_mob_list;

/* shared callee, named by its catalogue row (04:0031D3C8) */
extern void anim_start_startup_animations(void);
extern void UpdateEquipmentPieces(void *mob);
extern void math_store_angle_update_result(void *mob, void *p, s32 a2, s32 a3, f32 alpha);

/* Walks the list of mobs: the ones of type 0xE29 get the 0x800 flag, the ones of type
   0xD54 are handed to func_002E64A0, and the ones of type 0xFA0 with a 0x68 pointer
   get that pointer's block (from +0xC) to func_L00_00326048. */
void level_update_mob_list_by_type(void) {
    s32 i;

    anim_start_startup_animations();
    for (i = 0; i < g_level_update_mob_list.count; i++) {
        MobStruct *mob = (MobStruct *)g_level_update_mob_list.mobs[i];

        if (mob != 0 && mob->type == 0xE29 /* moby class 3625 */) {
            mob->flags |= 0x800;
        }
        if (mob->type == 0xD54 /* moby class 3412 */) {
            UpdateEquipmentPieces(mob);
        }
        if (mob != 0 && mob->type == MOBY_CLASS_TV_SCREENS && mob->p68 != 0) {
            math_store_angle_update_result(mob, (void *)((u8 *)mob->p68 + 0xC), 0x80AAAAD2, 0x80396464, 0.0610865355f);
        }
    }
}

ASM_FUNC("asm/levels", func_L04_0032F1D8);

ASM_FUNC("asm/levels", func_L04_0032F340);

ASM_FUNC("asm/levels", func_L04_0032F3C0);

ASM_FUNC("asm/levels", func_L04_0032F62C);

ASM_FUNC("asm/levels", func_L04_0032F994);


/* sched1 hoists the last statement of */
/* Fills in the default settings of a small movement-control block. */
void MoveCtl_Init(char *settings)
{
    *(int *)(settings + 0) = 640;
    *(float *)(settings + 8) = 0.5f;
    *(int *)(settings + 20) = 0;
    *(float *)(settings + 4) = 1.0f;
    *(float *)(settings + 12) = 0.5f;
    *(int *)(settings + 16) = 0;
    *(float *)(settings + 36) = 2.7f;
    *(int *)(settings + 24) = 0;
    *(float *)(settings + 32) = 0.3f;
    *(float *)(settings + 28) = 0.3f;
    *(float *)(settings + 40) = 1.57f;
    *(float *)(settings + 44) = 0.1f;
}

/* func_L04_0033CC00 is defined in L04_002CC748-movement.c. */

/* func_L04_0033D0C0 is defined in L04_0033D0C0.c. */

extern s32 GetFirstMobyInGroup(u32 *out, s32 kind, s32 arg2, s32 arg3);
extern s32 GetNextMobyInGroup(u32 *out, u32 value, s32 arg2, s32 arg3);
/* Looks up the object linked to this one and returns it, or 0 if none. */
u8 *moby_find_linked_object(u8 *src_obj) {
    u32 out = 0;
    if (GetFirstMobyInGroup(&out, *(u8 *)(src_obj + 0x21), 0, 0) == -1)
        return 0;
    if (out != (u32)src_obj)
        return out;
    if (GetNextMobyInGroup(&out, out, 0, 0) != -1)
        return out;
    return 0;
}


extern void scale_vector(void *buf, u32 value, float scale);
extern int fast_bsphere_check(void *buf, float value);
/* Turns a number into a vector and passes it on with a value. */
int vec_apply_scaled_value(u32 value, float f) {
    u8 buf[16];
    scale_vector(buf, value, 0.0009765625f);
    return fast_bsphere_check(buf, f);
}

/* func_L04_00344568 is in L04_002CC748-axis.c. */

extern void copy_matrix_rotation(void *dst, void *src);
extern f32 FastVecDot(void *a, void *b);
extern f32 square_root(f32 x);
extern f32 fast_arc_tan(f32 a, f32 b);
extern void FastVecCross(void *dst, void *a, void *b);
extern void euler_to_matrix_ee(void *dst, void *src);
extern void multiply_matrix(void *a, void *b, void *c);
extern void transform_vector(void *a, void *b, void *c);
extern void mat_get_euler_angles(f32 *src, f32 *out);

/* Copies the caller's matrix into a local one, takes the two aim angles off
   the target vector, springs one of them, and turns the copy by the three
   angles before handing its axes to the caller. */
void mat_aim_with_spring(void *src_matrix, void *out_angles, void *spring_velocity, void *target_vec, f32 spring_accel, f32 spring_damp, f32 max_step)
{
    f32 spring_pos;
    f32 buf0[16];
    f32 buf1[16];
    f32 mat[16];
    f32 vec[4];
    f32 res[4];
    f32 saved_roll;
    f32 pitch_angle;
    f32 yaw_angle;
    f32 base_angle;

    saved_roll = *(f32 *)((u8 *)out_angles + 8);
    spring_pos = 0.0f;
    copy_matrix_rotation(mat, src_matrix);
    pitch_angle = FastVecDot(target_vec, mat + 8);
    base_angle = fast_arc_tan(pitch_angle, square_root(1.0f - pitch_angle * pitch_angle));
    FastVecCross(res, target_vec, mat + 8);
    if (res[2] < 0.99f) {
        yaw_angle = fast_arc_tan(res[0], res[1]);
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = -yaw_angle;
        euler_to_matrix_ee(buf1, vec);
        multiply_matrix(mat, buf1, mat);
        transform_vector(res, res, buf1);
        pitch_angle = fast_arc_tan(res[2], res[0]);
        vec[0] = 0.0f;
        vec[1] = -pitch_angle;
        vec[2] = 0.0f;
        euler_to_matrix_ee(buf0, vec);
        multiply_matrix(mat, buf0, mat);
        transform_vector(res, res, buf0);
    } else {
        yaw_angle = 0.0f;
        pitch_angle = 0.0f;
    }
    math_approach_with_velocity(&spring_pos, base_angle, (f32 *)spring_velocity, spring_accel, spring_damp, max_step, 0);
    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = spring_pos;
    euler_to_matrix_ee(buf1, vec);
    multiply_matrix(mat, buf1, mat);
    vec[1] = pitch_angle;
    vec[2] = 0.0f;
    euler_to_matrix_ee(buf0, vec);
    multiply_matrix(mat, buf0, mat);
    vec[1] = 0.0f;
    vec[2] = yaw_angle;
    euler_to_matrix_ee(buf1, vec);
    multiply_matrix(mat, buf1, mat);
    mat_get_euler_angles(mat, (f32 *)out_angles);
    *(f32 *)((u8 *)out_angles + 8) = saved_roll;
}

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
float pad_read_float_history(int steps)
{
    if (g_pad_state.count < steps)
        steps = g_pad_state.count;
    return g_pad_state.history[(g_pad_state.head - steps + 30) % 30];
}

extern s32 func_001163B0(void);
/* the level's pointer to the byte the record carries in its second flag byte */
extern u8 *g_part_tex_joint_follow[];

/* the block at +0x20 of the record of kind 0x1A: what func_002BE7E8 reads to keep
   the effect on its target or on one of the target's joints */
typedef struct {
    void *target;
    u16 timer;
    s16 joint;
    u32 duration;
    s32 alpha;
} L04Follow;

typedef struct {
    u8  field00;
    u8  field01;
    u8  field02;
    u8  field03;
    s32 color;
    u8  seed;
    u8  field09;
    u16 field0A;
    f32 field0C;
    s32 position[4];
    L04Follow follow;
} JointFollowParticle;

/* Builds the record of kind 0x1A that follows TARGET for DURATION frames, with COLOR
   and its alpha byte: it starts at the target, or at its joint JOINT moved 0.4 toward
   D_L04_001B9680 when JOINT is not -1. */
JointFollowParticle *SpawnJointFollowParticle(void *target, s32 color, u32 duration, u32 joint, f32 value)
{
    JointFollowParticle *p = part_alloc(0x1A);

    if (p != 0) {
        L04Follow *f = &p->follow;

        f->target = target;
        f->alpha = color >> 24;
        f->joint = joint;
        f->duration = duration;
        f->timer = duration;
        if ((s16)joint == -1) {
            qcopy(p->position, (u8 *)target + 0x10);
        } else {
            f32 pos[4], dir[4];

            moby_transform_joint_to_world(f->target, (s16)joint, pos);
            FastVecSub(dir, (f32 *)g_camera_l04_position, pos);
            vec_scale_to_length(dir, dir, 0.4f);
            FastVecAdd(p->position, pos, dir);
        }
        p->seed = func_001163B0();
        p->color = color;
        p->field09 = FloatToInt(4.0f) + 0x70;
        p->field03 = 0x48;
        p->field0C = value;
        p->field01 = 0;
        p->field02 = *g_part_tex_joint_follow[0];
    }
    return p;
}


extern s32 FloatToInt(f32);
extern f32 math_random_float_range(f32, f32);
extern s32 math_random_int_below(s32);
/* func_L04_0035F3E0 is defined in L04_0035F3E0-qcopy.c. */

/* Creates a short-lived sparkle effect at a position with a given size. */
void *part_spawn_sparkle(void *spawn_pos, void *spawn_vel, u32 life_time, f32 effect_size) {
    L04Record *new_effect = (L04Record *)(u32)part_alloc(0x5E);
    L04RecordTail *effect_tail;
    L04Quad vel_copy;

    if ((u32)new_effect != 0) {
        new_effect->field10 = *(L04Quad *)spawn_pos;
        effect_tail = (L04RecordTail *)((u8 *)new_effect + 0x20);
        new_effect->field09 = (u8)(FloatToInt(2.0f) + 0x40);
        new_effect->field03 = 0x48;
        new_effect->field01 = 0;
        new_effect->field02 = *(u8 *)g_part_tex_sparkle;
        new_effect->field0C = effect_size * 105000.0f;
        new_effect->field08 = (u8)math_random_int_below(0xFF);
        new_effect->field0A = (u16)life_time;
        vel_copy = *(L04Quad *)spawn_vel;
        new_effect->field20 = vel_copy;
        effect_tail->field0C = 0;
        effect_tail->field10 = 0.5f;
        effect_tail->field14 = effect_size;
        effect_tail->field18 = (u16)(math_random_int_below(2) - 1);
    }
    return (u32)new_effect;
}

/* Creates a fading streak effect at a position, moving in a given direction. */
void *part_spawn_streak(void *spawn_pos, void *spawn_vel, u32 life_time, f32 effect_size) {
    L04Spawned *new_effect = (L04Spawned *)(u32)part_alloc(0x5F);
    L04Vector *vel_block;
    f32 half_velocity[4];

    if ((u32)new_effect != 0) {
        new_effect->field04 = 0x7F003CFF;
        new_effect->field0C = 0x7F003CFF;
        new_effect->field09 = (u8)(FloatToInt(2.0f) + 0x20);
        new_effect->field03 = 0x48;
        new_effect->field01 = 3;
        vel_block = (L04Vector *)((u8 *)new_effect + 0x30);
        new_effect->field02 = *(u8 *)g_part_tex_streak;
        vel_block->v = *(L04Quad *)spawn_vel;
        *(f32 *)((u8 *)vel_block + 0xC) = effect_size;
        new_effect->field10 = *(L04Quad *)spawn_pos;
        vec_scale_to_length(half_velocity, (f32 *)vel_block, 0.5f);
        FastVecSub((f32 *)((u8 *)new_effect + 0x20), (f32 *)spawn_pos, half_velocity);
        new_effect->field0A = (u16)life_time;
        *(f32 *)((u8 *)new_effect + 0x1C) = 0.005f;
        new_effect->field08 = (u8)(*(u8 *)&new_effect->field0A - 5);
        new_effect->field2C = 1.0f;
    }
    return (u32)new_effect;
}

typedef int TI128 __attribute__((mode(TI)));
typedef union { TI128 word; float values[4]; } Vec4;
extern int func_00282978_2a50(void *);
extern void part_kill(void *);
extern void FastVecAdd(void *, void *, void *);
extern float FastVecLength(void *);
extern void func_00282F20_2a50(void *, void *, float);
extern void func_00282CF0_2a50(void *, void *, void *);
extern float IntToFloat(int);
extern int func_00283CF0_2a50(float);

/* Same body as func_002C7620, with this function's own callees. */
/* Moves a streak effect along its direction each frame and fades it out. */
void part_l04_update_streak(char *self) {
    Vec4 buf, offset;
    char *cur_pos;
    char *vel_block = self + 0x30;
    float ratio;
    int color;

    if (func_00282978_2a50(self + 0xA) != 0) {
        part_kill(self);
        return;
    }
    cur_pos = self + 0x10;
    buf.word = *(TI128 *)cur_pos;
    FastVecAdd(cur_pos, cur_pos, vel_block);
    *(float *)(vel_block + 8) = *(float *)(vel_block + 8) - *(float *)(vel_block + 0xC);
    ratio = FastVecLength(vel_block);
    func_00282F20_2a50(&offset, vel_block, ratio * 0.4f);
    func_00282CF0_2a50(self + 0x20, cur_pos, &offset);
    *(float *)(self + 0x2C) = 1.0f;
    if (*(short *)(self + 0xA) < *(unsigned char *)(self + 8)) {
        ratio = IntToFloat(*(short *)(self + 0xA)) / IntToFloat(*(unsigned char *)(self + 8));
        color = (func_00283CF0_2a50(ratio * 127.0f) << 24) | 0x00FFFFFF;
        *(int *)(self + 0xC) = color;
        *(int *)(self + 4) = color;
    }
}

/* func_L04_00363690 is defined in L04_00363690-qcopy.c. */

/* func_L04_00363CA0 is matched in L04_00363CA0.c (built with -frac2-qcopy). */

/* func_L04_00365300 is defined in L04_00365300.c. */

/* func_L04_00378838 is defined in L04_00378838-g8.c (it reads its list through $gp). */

/* func_L04_003A0FC8 is in L04_003A0FC8-g8.c. */


extern void *memset(void *dst, s32 value, s32 size);

/* the header of one 0x1190-byte ripple patch */
typedef struct {
    u8 pad00[0x20];
    s32 field20;
    s32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
    f32 field38;
    f32 field3C;
    f32 field40;
    s32 field44;
} RipplePatch;

/* clears the three grids of every ripple patch and sets the patch's header fields */
void water_clear_ripple_grids(u8 *base, s32 count) {
    s32 i;
    s32 j;
    u8 *main_grid;
    u8 *aux_grid2;
    u8 *aux_grid3;
    u8 *aux_grid4;
    u8 *aux_grid5;
    u8 *aux_grid6;
    u8 *aux_grid7;
    u8 *small_block;
    f32 small_value;

    for (i = 0; i < count; i++) {
        small_block = base + (i * 0x1190 + 0x5D0);
        aux_grid7 = base + (i * 0x1190 + 0x590);
        aux_grid6 = base + (i * 0x1190 + 0x510);
        aux_grid5 = base + (i * 0x1190 + 0x550);
        aux_grid4 = base + (i * 0x1190 + 0x4D0);
        aux_grid3 = base + (i * 0x1190 + 0x490);
        aux_grid2 = base + (i * 0x1190 + 0x450);
        main_grid = base + (i * 0x1190 + 0x50);
        small_value = -0.0016f;
        for (j = 0; j < 3; j++) {
            memset(main_grid, 0, 0x400);
            main_grid += 0x5C0;
            memset(aux_grid2, 0, 0x40);
            aux_grid2 += 0x5C0;
            memset(aux_grid3, 0, 0x40);
            aux_grid3 += 0x5C0;
            memset(aux_grid4, 0, 0x40);
            aux_grid4 += 0x5C0;
            memset(aux_grid5, 0, 0x40);
            aux_grid5 += 0x5C0;
            memset(aux_grid6, 0, 0x40);
            aux_grid6 += 0x5C0;
            memset(aux_grid7, 0, 0x40);
            aux_grid7 += 0x5C0;
            memset(small_block, 0, 0x18);
            small_block += 0x5C0;
        }
        {
            RipplePatch *patch_header = (RipplePatch *)(base + i * 0x1190);

            patch_header->field30 = 1.5707964f;
            patch_header->field34 = -1.5707964f;
            patch_header->field38 = 0.02f;
            patch_header->field3C = -0.031f;
            patch_header->field40 = 0.03f;
            patch_header->field20 = 0;
            patch_header->field24 = 0;
            patch_header->field28 = small_value;
            patch_header->field2C = small_value;
            patch_header->field44 = 0;
        }
    }
}


/* func_L04_0039FEA8 is matched in L04_0039FEA8.c (built with -g). */

/* func_L04_0039FEF0 is matched in L04_0039FEF0-g8.c (built with -G8). */


typedef struct {
    u8 pad00[0x20];
    f32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
    f32 field38;
    f32 field3C;
    f32 field40;
} WaterScrollPatch;
extern f32 g_water_texture_coords[];
extern f32 g_water_base_texture_coords[];
extern s32 g_water_scroll_flags[];
extern f32 func_30F3A0(f32 x);
extern f32 func_30F3B8(f32 x);
extern f32 func_30FE40(f32 a, f32 b);

/* Slides the water texture coordinates a little each frame. */
void water_scroll_texture_coords(WaterScrollPatch *water_patch) {
    f32 scroll_xa, scroll_ya, scroll_xb, scroll_yb;
    s32 i;
    water_patch->field20 = water_patch->field20 + water_patch->field28;
    if (water_patch->field20 > 1.0f)
        water_patch->field20 = water_patch->field20 - 1.0f;
    if (water_patch->field20 < 0.0f)
        water_patch->field20 = water_patch->field20 + 1.0f;
    water_patch->field24 = water_patch->field24 + water_patch->field2C;
    if (water_patch->field24 > 1.0f)
        water_patch->field24 = water_patch->field24 - 1.0f;
    if (water_patch->field24 < 0.0f)
        water_patch->field24 = water_patch->field24 + 1.0f;
    water_patch->field30 = func_30FE40(water_patch->field30, water_patch->field38);
    water_patch->field34 = func_30FE40(water_patch->field34, water_patch->field3C);
    scroll_xa = water_patch->field20 + func_30F3A0(water_patch->field30) * water_patch->field40;
    scroll_ya = water_patch->field24 + func_30F3B8(water_patch->field30) * water_patch->field40;
    scroll_xb = water_patch->field20 + func_30F3A0(water_patch->field34) * water_patch->field40;
    scroll_yb = water_patch->field24 + func_30F3B8(water_patch->field34) * water_patch->field40;
    for (i = 0; i < 0x5C; i += 2) {
        if (g_water_scroll_flags[i >> 1] == 0) {
            g_water_texture_coords[i] = g_water_base_texture_coords[i] + scroll_xa;
            g_water_texture_coords[i + 1] = g_water_base_texture_coords[i + 1] + scroll_ya;
        } else {
            g_water_texture_coords[i] = g_water_base_texture_coords[i] + scroll_xb;
            g_water_texture_coords[i + 1] = g_water_base_texture_coords[i + 1] + scroll_yb;
        }
    }
}

extern void RippleDisturb(u32 a0, u32 a1, void *a2);
/* Passes a water patch to the ripple function with no position. */
void water_start_ripple_patch(u32 ripple_patch, u32 param) {
    RippleDisturb(ripple_patch, param, 0);
}


/* Cull a water grid tile against the near and far clip volumes, then submit it.
 * Adapted from RAC1 cull_and_submit_water_grid_tile (GPL-3.0), itself adapted
 * from Lombyte src/overlays/shared/gameplay/entities/002b8c08.c. */
void water_cull_and_submit_tile(f32 *pos, s32 index, s32 mode) {
    f32 corners[4][4];
    f32 near_clip[4];
    f32 far_clip[4];
    f32 offsets[4][4];
    f32 x_offset, y_offset, x_end, y_end;
    f32 half_x, half_y;
    f32 x, y;
    u32 near_bits, far_bits;
    s32 i, value, row, column;

    if (mode != 0) {
        row = index >> 2;
        column = index & 3;
        half_x = 0.5f * -g_water_tile_half_x;
        half_y = 0.5f * -g_water_tile_half_y;
        x_offset = half_x * (f32)column;
        y_offset = half_y * (f32)row;
        y_end = y_offset + half_y;
        x_end = x_offset + half_x;
        offsets[0][1] = y_offset;
        offsets[0][0] = x_offset;
        offsets[1][1] = y_offset;
        offsets[1][0] = x_end;
        offsets[2][0] = x_offset;
        offsets[2][1] = y_end;
        offsets[3][0] = x_end;
        offsets[3][1] = y_end;
        x = pos[0] + g_water_tile_half_x;
        y = pos[1] + g_water_tile_half_y;
        corners[0][0] = x + offsets[2][0];
        corners[0][1] = y + offsets[0][1];
        corners[0][2] = pos[2];
        corners[0][3] = 1.0f;
        corners[1][0] = x + offsets[1][0];
        corners[1][1] = y + offsets[1][1];
        corners[1][2] = pos[2];
        corners[1][3] = 1.0f;
        corners[2][0] = corners[0][0];
        corners[2][1] = y + offsets[2][1];
        corners[2][2] = pos[2];
        corners[2][3] = 1.0f;
        corners[3][0] = corners[1][0];
        corners[3][1] = corners[2][1];
        corners[3][2] = pos[2];
        corners[3][3] = 1.0f;
        near_bits = 0;
        far_bits = 0;
        for (i = 0; i < 4; i++) {
            FastVecSub(near_clip, corners[i], (float *)g_camera_l04_position);
            FastVecScale(far_clip, near_clip, 1024.0f);
            FastVecScale(near_clip, near_clip, 1024.0f);
            transform_vector(far_clip, far_clip, g_camera_l04_position - 0x80);
            transform_vector(near_clip, near_clip, g_camera_l04_position - 0x40);
            far_bits = (far_bits << 8) | is_vector_outside_clip(far_clip);
            near_bits = (near_bits << 8) | is_vector_outside_clip(near_clip);
        }
        if (mode == 1) {
            if ((near_bits & 0x01010101) == 0x01010101) return;
            if ((near_bits & 0x02020202) == 0x02020202) return;
            if ((near_bits & 0x04040404) == 0x04040404) return;
            if ((near_bits & 0x08080808) == 0x08080808) return;
            if (far_bits == 0) mode = 0;
            if ((near_bits & 0x20202020) == 0x20202020) return;
        } else {
            if ((near_bits & 0x01010101) == 0x01010101) return;
            if ((near_bits & 0x02020202) == 0x02020202) return;
            if ((near_bits & 0x04040404) == 0x04040404) return;
            if ((near_bits & 0x08080808) == 0x08080808) return;
            if ((near_bits & 0x20202020) == 0x20202020) return;
            mode = 0;
        }
    }
    value = (index & 3) * 4 + (index >> 2) * 0x44;
    if (mode != 0) {
        mode = 0xe;
    } else {
        mode = 0xc;
    }
    ripple_emit_sub_block(mode, value);
}

/* Build the eight cardinal and diagonal neighbor indices for each water tile. */
extern float math_fabs(float);

/* Record the neighboring cells of the 16-unit grid. */
void water_link_neighbor_patches(unsigned char *cells, int count)
{
    int i, j;
    for (i = 0; i < count; i++) {
        unsigned char *cell = cells + i * 0x1190;
        cell[0xC] = 255;
        cell[0xE] = 255;
        cell[0xD] = 255;
        cell[0xF] = 255;
        cell[0x10] = 255;
        cell[0x11] = 255;
        cell[0x12] = 255;
        cell[0x13] = 255;
        for (j = 0; j < count; j++) {
            if (i != j) {
                unsigned char *cell = cells + i * 0x1190;
                float dx = *(float *)cell - *(float *)(cells + j * 0x1190);
                float dy = *(float *)(cell + 4) - *(float *)(cells + j * 0x1190 + 4);
                if (math_fabs(dx) < 0.1f) {
                    if (math_fabs(dy - 16.0f) < 0.1f) cell[0xC] = j;
                    if (math_fabs(dy + 16.0f) < 0.1f) cell[0xE] = j;
                } else if (math_fabs(dy) < 0.1f) {
                    if (math_fabs(dx - 16.0f) < 0.1f) cell[0xD] = j;
                    if (math_fabs(dx + 16.0f) < 0.1f) cell[0xF] = j;
                } else if (math_fabs(dx + 16.0f) < 0.1f) {
                    if (math_fabs(dy - 16.0f) < 0.1f) cell[0x11] = j;
                    if (math_fabs(dy + 16.0f) < 0.1f) cell[0x13] = j;
                } else if (math_fabs(dx - 16.0f) < 0.1f) {
                    if (math_fabs(dy - 16.0f) < 0.1f) cell[0x10] = j;
                    if (math_fabs(dy + 16.0f) < 0.1f) cell[0x12] = j;
                }
            }
        }
    }
}


/* Sets the 6-bit tag (bits 24-29) of every word in the state block's sub-array. */
void water_set_tag_bits(u8 *object, u32 value) {
    u8 *state = *(u8 **)(object + 0x98);
    u32 tag;
    u8 *base;
    u32 *p;
    s32 count;
    s32 offset;
    s32 i;

    count = *(s32 *)(state + 0x8) / 4;
    tag = value & 0x3F;
    tag <<= 24;
    offset = *(s32 *)(state + 0xC) / 8;
    base = state + *(s32 *)(state + 0x4) + 0x10;
    p = (u32 *)(base + offset * 8);

    for (i = 0; i < count; i++) {
        p[i] = (p[i] & 0xC0FFFFFF) | tag;
    }
}


/* returns the packed header's signed rounded sixteen-byte block count in word units */
s32 gfx_get_packed_header_block_count(const PackedHeaderCountView *header) {
    s32 fixed = header->extra + 16;
    s32 total = header->data_offset + fixed + header->length;
    return ((total + 15) / 16) * 4;
}

/* func_L04_003A15C0 is in L04_002CC748-water-header.c. */

/* func_L04_003A1868 is in L04_002CC748-lighting-g8.c. */

/* Copies one 16-bit value into each water patch in a list. */
void water_copy_halfword_to_patches(u8 *dst, u16 *src, s32 count) {
    if (count <= 0)
        return;
    dst += 0x1E;
    do {
        *(u16 *)dst = *src;
        src++;
        dst += 0x1190;
        count--;
    } while (count != 0);
}

/* Toggle the water controller, animate its height, and disturb its ripple tiles. */
void water_update_controller(char *self) {
    char *state = *(char **)((u8 *)*(char **)((u8 *)self + 0x28) + 0x68);
    float x, y, half, r;

    if (*(unsigned char *)((u8 *)*(char **)((u8 *)self + 0x28) + 0xBC) >= *(unsigned char *)((u8 *)state + 0x15)) {
        STUB_printf(g_str_water_controller_fmt, *(short *)((u8 *)*(char **)((u8 *)self + 0x28) + 0xB2),
                      *(short *)((u8 *)*(char **)((u8 *)self + 0x28) + 0xAA), *(unsigned char *)((u8 *)*(char **)((u8 *)self + 0x28) + 0xBC),
                      *(unsigned char *)((u8 *)state + 0x15));
        *(unsigned char *)((u8 *)*(char **)((u8 *)self + 0x28) + 0x20) = 2;
        *(unsigned char *)((u8 *)*(char **)((u8 *)self + 0x28) + 0xBC) = 0;
        *(short *)((u8 *)state + 0x16) = 60;
        *(unsigned char *)((u8 *)state + 0x14) ^= 1;
        water_select_table_slot(*(char **)((u8 *)self + 0x28), *(int *)((u8 *)self + 0x1C), *(int *)((u8 *)self + 0x18));
        if (*(int *)((u8 *)state + 0x10) >= 0 && !*(unsigned char *)((u8 *)state + 0x14)) {
            int i;
            for (i = *(int *)((u8 *)state + 0x10); i < *(int *)((u8 *)self + 4); i++) {
                r = math_random_float_range(-4.0f, 4.0f);
                x = *(float *)((u8 *)*(char **)((u8 *)self + 8) + i * 0x1190 + 0);
                x += r;
                y = *(float *)((u8 *)*(char **)((u8 *)self + 8) + i * 0x1190 + 4) + math_random_float_range(-4.0f, 4.0f);
                func_002FD1B8_ripple(*(char **)((u8 *)self + 8) + i * 0x1190, 1, 1,
                                     x, y, 1.0f, -0.05f);
            }
        }
    }
    if (*(unsigned char *)((u8 *)state + 0x14)) return;
    if (*(int *)((u8 *)state + 0x20) != -1) {
        char *p = g_route_path_table[*(int *)((u8 *)state + 0x20)];
        if (point_in_path_xy(&g_hero.motion, p + 0x10, *(int *)((u8 *)p + 0)))
            *(float *)((u8 *)((HeroSwayState *)&g_hero) + 0x330) = *(float *)((u8 *)*(char **)((u8 *)self + 0x28) + 0x18);
    }
    half = (*(float *)((u8 *)state + 0) - *(float *)((u8 *)state + 4)) * 0.5f;
    *(float *)((u8 *)*(char **)((u8 *)self + 0x28) + 0x18) =
        *(float *)((u8 *)state + 4) + (FastCos(*(float *)((u8 *)state + 8)) * half + half);
    if ((*(RippleHero *)((HeroSwayState *)&g_hero)).field229C != 20 && (*(RippleHero *)((HeroSwayState *)&g_hero)).field229C != 25 &&
        (*(RippleHero *)((HeroSwayState *)&g_hero)).field2294 != 0x39 && (*(RippleHero *)((HeroSwayState *)&g_hero)).field2294 != 0x78 &&
        (*(RippleHero *)((HeroSwayState *)&g_hero)).field2294 != 0x79)
        *(float *)((u8 *)state + 8) = FastAddRotations(*(float *)((u8 *)state + 8), *(float *)((u8 *)state + 0xC));
    if (*(int *)((u8 *)state + 0x10) >= 0 && !math_random_int_below(200)) {
        int i;
        for (i = *(int *)((u8 *)state + 0x10); i < *(int *)((u8 *)self + 4); i++) {
            r = math_random_float_range(-4.0f, 4.0f);
            x = *(float *)((u8 *)*(char **)((u8 *)self + 8) + i * 0x1190 + 0);
            x += r;
            y = *(float *)((u8 *)*(char **)((u8 *)self + 8) + i * 0x1190 + 4) + math_random_float_range(-4.0f, 4.0f);
            func_002FD1B8_ripple(*(char **)((u8 *)self + 8) + i * 0x1190, 1, 1,
                                 x, y, 1.0f, -0.05f);
        }
    }
}


extern u32 FastDecTimer(u8 *ptr);
/* Switches the water controller to its next state when its timer runs out. */
void water_advance_controller_state(u8 *self) {
    if (FastDecTimer((u8 *)(*(u32 *)(*(u32 *)(self + 0x28) + 0x68) + 0x16)) != 0)
        *(u8 *)(*(u32 *)(self + 0x28) + 0x20) = 1;
}

/* func_L04_003A1FE0 is matched in L04_002CC748-g8.c (built with -G8). */

/* func_L04_003A21F8 is matched in L04_002CC748-water-g8.c (built with -G8). */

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
/* Adds one entry to the water splash table. */
void water_add_splash_entry(u32 value, float factor) {
    g_water_splash_table.entries[g_water_splash_table.count].value = value;
    g_water_splash_table.entries[g_water_splash_table.count].factor = factor;
    g_water_splash_table.count++;
}

extern unsigned char g_bouncing_weapon_index;
extern void FastVecScale(void *, void *, float);
extern void gravity_get_up_direction(void *, void *, int);
extern void part_l00_spawn_impact_burst(void *, void *, void *);
extern void part_spawn_random_bubble(void *);
typedef unsigned int B352Quad __attribute__((mode(TI)));
typedef union { B352Quad q; float f[4]; } Vec;
typedef struct { char pad[0x18]; char *hit; int count; Vec point; char gap[0x10]; Vec normal; } Collision;
typedef struct { char pad[0x70]; float material; char tail[0x6C]; } Material;
extern int g_debris_l04_model_id __attribute__((sda));
extern Collision g_probe_hit;
extern Material g_item_l04_record_table[];
extern void vec_set_length_xy(void *, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern void reflect_vector(void *, void *, void *);
extern int fast_dec_word_timer(char *);
extern void table_clear_entry_flag(int);
extern void part_spawn_big_explosion(void *, void *, void *);

/* Moves a falling object, bounces it off what it hits and spawns the hit effect. */
void falling_l04_debris_update(Moby *obj) {
    struct {
        Vec velocity, normal, old, surface;
        struct {
            Vec vector;
            char *moby;
            int flags;
            unsigned char kind, active;
            unsigned short class_id;
            float material;
            int enabled;
        } packet;
    } frame;
    FallingDebris2Vars *ctx = obj->pvars;
    char *position = obj->position;
    char *hit;
    Collision *collision;

    frame.velocity.q = 0;
    frame.velocity.f[2] = 0.033333335f;
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, ctx);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    part_spawn_random_bubble(obj);
    frame.packet.moby = obj;
    frame.packet.flags = 0x830000;
    if (ctx->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.enabled = 1;
    frame.packet.material = (g_bouncing_weapon_index + g_item_l04_record_table)->material;
    qcopy(&frame.packet.vector, ctx);
    vec_set_length_xy(&frame.packet.vector, &frame.packet.vector, 1.0f);
    frame.packet.kind = 2;
    frame.packet.vector.f[3] = 5627.925f;
    frame.packet.class_id = (u16)obj->oclass;
    frame.packet.vector.f[2] = 1.0f;
    frame.packet.active = 1;
    (ctx->unk_14)++;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        collision = &g_probe_hit;
        hit = collision->hit;
        if (hit) {
            Collision *reread;
            char *model;
            if ((hit == g_hero.moby || *(short *)(hit + 0xAA) == MOBY_CLASS_BOMB_GLOVE) && ctx->timer >= 0x122)
                goto finish;
            reread = &g_probe_hit;
            model = reread->hit;
            if (*(int *)(model + 0x64) == g_debris_l04_model_id && *(short *)(model + 0xAA) != 0x336 /* moby class 822 */)
                goto finish;
            obj->unk_BC = 1;
            {
                void *source = &reread->point;
                void *dest = obj->position;
                qcopy(dest, source);
            }
            reflect_vector(&frame.velocity, ctx, &reread->normal);
            vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
            vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
        } else {
            collision = &g_probe_hit;
            if (collision->count <= 0)
                goto finish;
            obj->unk_BC = 1;
            qcopy(position, &collision->point);
            reflect_vector(&frame.velocity, ctx, &collision->normal);
            vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
            vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
        }
    } else if (fast_dec_word_timer(&ctx->timer)) {
        obj->unk_BC = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, ctx);
    }
finish:
    if (obj->unk_BC) {
        table_clear_entry_flag(ctx->unk_1C);
        if (ctx->unk_14 < 20)
            part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
        else
            part_l00_spawn_impact_burst(obj, &frame.velocity, &frame.normal);
    }
}


/* func_L04_003C3BA0 is matched in L04-particle-emitter-g8.c. */

/* func_L04_003C4050 is matched in L04-particle-render-g8.c. */

/* Initialises particle i of this emitter: a random unit-cube direction, a random
   speed, size and lifetime from the emitter's three ranges, a zero age, the current
   colour, cleared flags and a start delay staggered by the particle's index. */
typedef struct {
    short first;
    u8 pad2[6];
    float life_min;
    float life_max;
    float speed_min;
    float speed_max;
    float size_min;
    float size_max;
} ParticleRanges;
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

/* Initializes particle i of the emitter: random direction components in the unit cube, then
   speed, size and life rate drawn from the ranges in the emitter's pvars. It loads the fade-in
   timer, clears the fade-out timer, sprite flags and texture offset, and staggers the start
   delay by the particle's index. */
void part_init_from_ranges(void *emitter, s32 i)
{
    ParticleRanges *ranges = *(ParticleRanges **)((u8 *)emitter + 0x68);
    L04SpawnRecord *direction;
    f32 direction_x;

    direction_x = math_random_signed_float_range(0.0f, 1.0f);
    direction = &g_particle_positions[i];
    direction->x = direction_x;
    direction->y = math_random_signed_float_range(0.0f, 1.0f);
    direction->z = math_random_signed_float_range(0.0f, 1.0f);
    g_particle_speeds[i] = math_random_float_range(ranges->speed_min, ranges->speed_max);
    g_particle_sizes[i] = math_random_float_range(ranges->size_min, ranges->size_max);
    g_particle_uv_offsets[i] = 0.0f;
    g_particle_life_rates[i] = math_random_float_range(ranges->life_min, ranges->life_max);
    g_particle_fade_in_timers[i] = g_particle_life_reload;
    g_particle_fade_out_timers[i] = 0;
    g_particle_delay_timers[i] = (i - ranges->first + 1) * g_particle_life_step;
    g_particle_sprite_flags[i] = 0;
}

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


/* Sets up one particle with a random direction, speed, size and lifetime. */
void part_init_simple(void *particle_emitter, u32 a1) {
    f32 *params = *(f32 **)((u8 *)particle_emitter + 0x68);
    L04SpawnRecord *rec;
    f32 rand_x;

    rand_x = math_random_signed_float_range(0.0f, 1.0f);
    rec = &g_particle_positions[a1];
    rec->x = rand_x;
    rec->y = math_random_signed_float_range(0.0f, 1.0f);
    rec->z = math_random_signed_float_range(0.0f, 1.0f);
    {
        f32 speedMin = params[0x11];
        f32 sizeMin = params[0x13];

        g_particle_speeds[a1] = math_random_float_range(speedMin, speedMin + 2.0f);
        g_particle_sizes[a1] = math_random_float_range(sizeMin, sizeMin + 4.0f);
    }
    g_particle_uv_offsets[a1] = 0.0f;
    g_particle_life_rates[a1] = math_random_float_range(0.003f, 0.005f);
    g_particle_sprite_flags[a1] = 1;
}


extern u32 g_running_total __attribute__((sda));

/* adds VALUE to the running total and returns the total as it was before */
u32 math_add_to_running_total(u32 value) {
    u32 old = g_running_total;
    g_running_total = old + value;
    return old;
}
