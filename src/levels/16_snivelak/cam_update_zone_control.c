#include "common.h"


#include "common.h"

/* func_L23_004402D8 is a unit of its own: it reads $gp (hence -g8), and it is built with -g,
   whose line labels make the assembler pad its two divisions with two nops each, as retail
   has them (the same effect as func_L23_003BF9B0). Each division stays on a line of its own.
   The structs are partial layouts measured from this function.
   Measured on this body:
   - the plain (unmarked) externs D_L16_001B24C4, D_L16_001A8FF0, D_001A79F0 and D_L16_001B26CC
     come out absolute (`lui`+op) outside delay slots and $gp-relative inside them, as retail;
     the floats marked sda are $gp-relative everywhere;
   - the entry address is an integer sum with the scaled index first, which gives retail's
     `addu $a2,$v1,$v0` (a pointer sum puts the table first);
   - the slot scan is a do-while: with a for loop, cc1 rolls the `< 0` break to the bottom and
     duplicates it before the loop;
   - each pair of interpolated values is computed before the two calls that take them;
   - the block that ends in `return` is written inside the loop: cc1 itself moves it behind
     the last clamp, where retail has it. */

typedef struct Vars {
    u8 pad00[0x20];
    s32 initialized;      /* 0x20 */
    f32 start_distance;   /* 0x24 */
    s32 cuboids[6];       /* 0x28 */
    f32 near_distance;    /* 0x40 */
    f32 near_height;      /* 0x44 */
    f32 far_distance;     /* 0x48 */
    f32 far_height;       /* 0x4C */
    s32 stick_hold_timer; /* 0x50 */
} Vars;

typedef struct Entry {
    f32 x; /* 0x00 */
    f32 y; /* 0x04 */
    f32 z; /* 0x08 */
    u8 pad0C[0x10];
    Vars *vars; /* 0x1C */
} Entry;

typedef struct MobyView {
    u8 pad00[0x84];
    s16 f84; /* 0x84 */
} MobyView;

typedef struct Player {
    u8 pad000[0x80];
    f32 f80[4]; /* 0x080 */
    u8 pad090[0x20];
    f32 fB0[4]; /* 0x0B0 */
    u8 pad0C0[0xB0];
    f32 f170; /* 0x170 */
    u8 pad174[0x32A];
    u8 f49E; /* 0x49E */
    u8 pad49F[0x81];
    f32 f520; /* 0x520 */
    u8 pad524[0xF30];
    s16 f1454; /* 0x1454 */
    u8 pad1456[0xE3A];
    u8 *f2290; /* 0x2290 */
    s32 f2294; /* 0x2294 */
    u8 pad2298[0x4];
    s32 f229C; /* 0x229C */
    u8 pad22A0[0x14];
    u8 f22B4; /* 0x22B4 */
} Player;

typedef struct Pad {
    u8 pad000[0x100];
    f32 f100; /* 0x100 */
    f32 f104; /* 0x104 */
} Pad;

typedef struct CamSub {
    u8 pad000[0x250];
    s32 f250; /* 0x250 */
} CamSub;

typedef struct CameraView {
    u8 pad00[0x70];
    CamSub *f70; /* 0x70 */
    u8 pad74[0x12];
    s16 f86; /* 0x86 */
} CameraView;

typedef struct CameraManager {
    u8 pad000[0x140];
    f32 f140[4]; /* 0x140 */
    u8 pad150[0x40];
    CameraView *cam; /* 0x190 */
} CameraManager;

extern Entry *g_moby_entry_table;

extern s32 g_hero_l16_block_flag;

extern s32 g_current_map_index;

extern s32 g_hero_current_state __attribute__((nosda));

extern Player g_hero_state;

extern Pad g_pad_state;

extern CameraManager g_camera_l16_state;

extern s32 g_zone_cam_mode;

extern f32 g_zone_cam_tuning_angle __attribute__((sda));

extern f32 g_zone_cam_blend_distance __attribute__((sda));

extern f32 g_zone_cam_speed __attribute__((sda));

extern f32 g_zone_cam_value_a_near __attribute__((sda));

extern f32 g_zone_cam_value_b_near __attribute__((sda));

extern f32 g_zone_cam_value_a_far __attribute__((sda));

extern f32 g_zone_cam_value_b_far __attribute__((sda));

extern f32 g_zone_cam_distance __attribute__((sda));

extern f32 g_zone_cam_height __attribute__((sda));

extern f32 g_zone_cam_aim_offset_first __attribute__((sda));

extern f32 g_zone_cam_aim_offset_second __attribute__((sda));

extern f32 g_zone_cam_tuning_degrees __attribute__((sda));

extern f32 g_zone_cam_angle_degrees __attribute__((sda));

extern f32 g_zone_cam_gravity_radius __attribute__((sda));

extern f32 fast_vec_dist(void *, void *);

extern f32 gravity_get_center_distance(void *);

extern s32 cam_release_request_slot(void *);

extern s32 cam_claim_request_slot(void *);

extern s32 IsPointInCuboid(void *, s32);

extern f32 math_fabs(f32);

extern void cam_set_snap_flag(void);

extern void set_follow_camera_orbit_clamp_mode(s32);

extern void cam_set_lock_flag(void);

extern void cam_set_speeds_if_nonzero(f32, f32);

extern s32 fast_dec_word_timer(void *);

extern void cam_set_strength_and_steer(void *, f32, f32);

extern f32 hero_solve_fall_collision_time(f32, f32, f32);

extern s32 FloatToInt(f32);

extern void cam_set_turn_speeds_if_nonzero(f32, f32);

extern void moby_push_axis_to_linked_node(f32, f32);

extern void cam_set_aim_offset_target(s32, f32, f32);

extern void follow_camera_set_distance(s32, f32, f32);

extern void follow_camera_set_height(f32, f32);

extern void cam_set_tuning_value(f32);


/* Same body as func_L23_004402D8, with this function's own callees. */
/* Controls the camera while the player is near this spot, choosing distance and angle from what the player is doing. */
void cam_update_zone_control(MobyView *moby)
{
    Entry *zone = (Entry *)(moby->f84 * 32 + (s32)g_moby_entry_table);
    Vars *zone_vars = zone->vars;
    s32 i;

    /* The first visit only records how far the hero is from this spot; later distances are
       measured relative to it. */
    if (zone_vars->initialized == 0) {
        if (g_hero_l16_block_flag != 0 || (g_current_map_index == 16 && g_hero_current_state == 0x81)) {
            f32 zone_position[4];

            zone_position[0] = zone->x;
            zone_position[1] = zone->y;
            zone_position[2] = zone->z;
            zone_position[3] = 0.0f;
            zone_vars->start_distance = fast_vec_dist(zone_position, g_hero_state.fB0);
            zone_vars->initialized = 1;
        }
        return;
    }
    if (g_camera_l16_state.cam->f86 != 0
        || (g_hero_l16_block_flag == 0 && (g_current_map_index != 16 || g_hero_current_state != 0x81))) {
        if (g_zone_cam_gravity_radius < gravity_get_center_distance(g_camera_l16_state.f140)) {
            g_zone_cam_mode = 3;
        } else {
            g_zone_cam_mode = 0;
        }
        cam_release_request_slot(moby);
        return;
    }
    if (cam_claim_request_slot(moby) <= 0) {
        return;
    }
    /* Inside any of the listed cuboids, a fixed distance and height override everything else. */
    i = 0;
    do {
        if (zone_vars->cuboids[i] < 0) {
            break;
        }
        if (IsPointInCuboid(g_hero_state.f80, zone_vars->cuboids[i]) != 0) {
            cam_set_turn_speeds_if_nonzero(0.04f, 0.2f);
            follow_camera_set_distance(0, zone_vars->near_distance, 0.003f);
            follow_camera_set_height(zone_vars->near_height, 0.003f);
            return;
        }
        i++;
    } while (i < 6);
    if (g_hero_state.f22B4 == 2) {
        if (g_hero_state.f1454 != 0 || g_hero_state.f2294 == 0x5B
            || math_fabs(g_pad_state.f100) >= 0.3f || math_fabs(g_pad_state.f104) >= 0.3f) {
            cam_set_snap_flag();
            set_follow_camera_orbit_clamp_mode(0);
        }
    } else {
        cam_set_snap_flag();
        set_follow_camera_orbit_clamp_mode(0);
    }
    cam_set_lock_flag();
    cam_set_speeds_if_nonzero(g_zone_cam_speed, 0.2f);
    if (fast_dec_word_timer(&zone_vars->stick_hold_timer) != 0 && !(g_hero_state.f170 > 0.005f)) {
        cam_set_strength_and_steer(g_hero_state.f2290 + 0xC0, 0.0052359886f, 0.0f);
    }
    if (math_fabs(g_pad_state.f100) >= 0.3f || math_fabs(g_pad_state.f104) >= 0.3f) {
        zone_vars->stick_hold_timer = 300;
    }
    if (g_hero_state.f22B4 == 2) {
        s32 frames_to_land;

        g_camera_l16_state.cam->f70->f250 = 2;
        frames_to_land = 0;
        if (g_hero_state.f49E != 0) {
            frames_to_land = FloatToInt(hero_solve_fall_collision_time(90.0f, g_hero_state.f520, -1.0f));
        }
        if (g_hero_state.f2294 == 0x5B && (g_hero_state.f49E == 0 || frames_to_land >= 20)) {
            cam_set_speeds_if_nonzero(0.5f, 1.0f);
            cam_set_turn_speeds_if_nonzero(0.05f, 0.2f);
            moby_push_axis_to_linked_node(0.04f, 0.0f);
            cam_set_aim_offset_target(0, g_zone_cam_aim_offset_second, 0.005f);
            follow_camera_set_distance(1, g_zone_cam_distance, 0.01f);
            follow_camera_set_height(g_zone_cam_height, 0.01f);
            g_zone_cam_tuning_angle = g_zone_cam_angle_degrees * 0.017453294f;
            cam_set_tuning_value(g_zone_cam_tuning_degrees * 0.017453294f);
        } else {
            f32 distance_moved;
            f32 blend;
            f32 camera_distance;
            f32 camera_height;

            cam_set_aim_offset_target(0, g_zone_cam_aim_offset_first, 0.03f);
            if (g_hero_state.f229C == 2) {
                cam_set_turn_speeds_if_nonzero(0.04f, 0.2f);
            } else {
                cam_set_turn_speeds_if_nonzero(0.015f, 0.2f);
            }
            distance_moved = fast_vec_dist(g_hero_state.f80, g_hero_state.fB0) - zone_vars->start_distance;
            if (g_zone_cam_blend_distance < distance_moved) {
                distance_moved = g_zone_cam_blend_distance;
            } else if (distance_moved < 0.0f) {
                distance_moved = 0.0f;
            }
            blend = distance_moved / g_zone_cam_blend_distance;
            camera_distance = (g_zone_cam_value_a_far - g_zone_cam_value_a_near) * blend + g_zone_cam_value_a_near;
            camera_height = (g_zone_cam_value_b_far - g_zone_cam_value_b_near) * blend + g_zone_cam_value_b_near;
            follow_camera_set_distance(1, camera_distance, 0.005f);
            follow_camera_set_height(camera_height, 0.005f);
        }
        if (g_zone_cam_gravity_radius < gravity_get_center_distance(g_camera_l16_state.f140)) {
            g_zone_cam_mode = 3;
        } else {
            g_zone_cam_mode = 0;
        }
    } else if (g_hero_state.f2294 == 0x81) {
        cam_set_turn_speeds_if_nonzero(0.05f, 0.2f);
        moby_push_axis_to_linked_node(0.04f, 0.0f);
        if (g_current_map_index == 16) {
            cam_set_aim_offset_target(0, 0.5f, 0.04f);
            follow_camera_set_distance(0, 4.0f, 0.002f);
            follow_camera_set_height(2.0f, 0.04f);
        } else {
            cam_set_aim_offset_target(0, 1.0f, 0.04f);
            follow_camera_set_distance(0, 2.0f, 0.002f);
            follow_camera_set_height(7.0f, 0.04f);
        }
    } else {
        if (g_hero_state.f229C == 2) {
            cam_set_turn_speeds_if_nonzero(0.04f, 0.2f);
        } else {
            cam_set_turn_speeds_if_nonzero(0.015f, 0.2f);
        }
        if (g_hero_state.f229C == 5) {
            follow_camera_set_distance(0, 4.0f, 0.003f);
            follow_camera_set_height(6.0f, 0.003f);
        } else {
            f32 distance_moved;
            f32 blend;
            f32 camera_distance;
            f32 camera_height;

            distance_moved = fast_vec_dist(g_hero_state.f80, g_hero_state.fB0) - zone_vars->start_distance;
            if (g_zone_cam_blend_distance < distance_moved) {
                distance_moved = g_zone_cam_blend_distance;
            } else if (distance_moved < 0.0f) {
                distance_moved = 0.0f;
            }
            blend = distance_moved / g_zone_cam_blend_distance;
            camera_distance = (zone_vars->far_distance - zone_vars->near_distance) * blend + zone_vars->near_distance;
            camera_height = (zone_vars->far_height - zone_vars->near_height) * blend + zone_vars->near_height;
            follow_camera_set_distance(0, camera_distance, 0.003f);
            follow_camera_set_height(camera_height, 0.003f);
        }
    }
}
