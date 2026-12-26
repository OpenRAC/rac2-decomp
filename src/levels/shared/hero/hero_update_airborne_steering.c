#include "common.h"
#include "structs/mob_list.h"
#include "structs/collision.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/particles.h"
#include "globals/water_splash_table.h"
#include "structs/camera.h"

extern float g_water_tile_half_x MACRO_ADDR, g_water_tile_half_y MACRO_ADDR;
extern char g_camera_l04_position[];

extern int g_hero_height_zone_active MACRO_ADDR;
extern float g_hero_airborne_speed_limit MACRO_ADDR;
extern CameraSystem g_camera_l00_state;
typedef struct {
    unsigned char pad0[0x20];
    Vec4 field20;
    unsigned char pad30[0x68];
    float yaw;
    unsigned char pad9C[0x54];
    Vec4 velocity;
    unsigned char pad100[0x60];
    Vec4 momentum;
    unsigned char pad170[0x4];
    float flat_speed;
    unsigned char pad178[0x18];
    Vec4 move_dir;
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
    Vec4 field470;
    Vec4 field480;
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
    Vec4 field4F0;
    unsigned char pad500[0x20];
    float jump_gravity;
    short field524;
    unsigned char pad526[0x2];
    short field528;
    unsigned char pad52A[0x3];
    unsigned char field52D;
    unsigned char pad52E[0x532];
    Vec4 move_impulse;
    unsigned char padA70[0x14];
    float fieldA84;
    unsigned char padA88[0x1B0];
    float anim_frame;
    unsigned char padC3C[0x804];
    Vec4 field1440;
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
    Vec4 direction;
} HopSavedState;
#define HOP_SAVED (*(HopSavedState *)(unsigned char *)&g_camera_l00_state)

/* Check the hero's surface contact and optionally apply its movement impulse. */

/* Per-state airborne steering; shares the hop-velocity state cases with
   rac1-decomp's hero_update_hop_velocity. */
void hero_update_airborne_steering(void) {
    float probe_start[4], probe_end[4], yaw, speed, rate;

    if ((*(HopPlayer *)((Hero *)&g_hero)).state == 10) {
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).momentum.i[0]), ((float *)&(*(HopPlayer *)((Hero *)&g_hero)).move_impulse.i[0]));
        (*(HopPlayer *)((Hero *)&g_hero)).ground_speed = (*(HopPlayer *)((Hero *)&g_hero)).flat_speed;
    } else if ((*(HopPlayer *)((Hero *)&g_hero)).state == 16) {
        if ((*(HopPlayer *)((Hero *)&g_hero)).state_timer >= 55) {
            ApproachValue(&(*(HopPlayer *)((Hero *)&g_hero)).jump_gravity, 0.0069444444961845875f, 0.0019444444915279746f);
        }
        if ((*(HopPlayer *)((Hero *)&g_hero)).state_timer < 55) {
            (*(HopPlayer *)((Hero *)&g_hero)).target_speed = (*(HopPlayer *)((Hero *)&g_hero)).field454;
        } else {
            (*(HopPlayer *)((Hero *)&g_hero)).target_speed = 0.05833333730697632f;
        }
        hero_approach_speed(0.012222222983837128f, 0.0125f);
        cam_set_view_space_vector_length(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).velocity.i[0]), ((float *)&(*(HopPlayer *)((Hero *)&g_hero)).velocity.i[0]), 0.0f);
        cam_offset_point_by_side_direction(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).velocity.i[0]), ((float *)&(*(HopPlayer *)((Hero *)&g_hero)).velocity.i[0]), (*(HopPlayer *)((Hero *)&g_hero)).ground_speed);
    } else if ((*(HopPlayer *)((Hero *)&g_hero)).state == 27) {
        if ((*(HopPlayer *)((Hero *)&g_hero)).state_timer >= 41) {
            hero_steer_heading(0, 0.04f, 0.2f, 0.2501639127731323f);
            ApproachHeroVelocity(0.0055555556900799274f);
        }
        if ((*(HopPlayer *)((Hero *)&g_hero)).anim_frame >= 13.0f && (*(HopPlayer *)((Hero *)&g_hero)).anim_frame <= 30.0f) {
            if ((*(HopPlayer *)((Hero *)&g_hero)).anim_frame > 27.0f) {
                ApproachValue(&(*(HopPlayer *)((Hero *)&g_hero)).ledge_jump_speed, 0.0f, 0.002222222276031971f);
            } else {
                ApproachValue(&(*(HopPlayer *)((Hero *)&g_hero)).ledge_jump_speed, 0.03333333507180214f, 0.002222222276031971f);
            }
        }
        probe_start[1] = 0.0f;
        probe_start[0] = (*(HopPlayer *)((Hero *)&g_hero)).ledge_jump_speed;
        probe_start[2] = FastVecDot(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).velocity.i[0]), ((float *)&(*(HopPlayer *)((Hero *)&g_hero)).field20.i[0]));
        matrix_mul_vec3(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).velocity.i[0]), probe_start, &(*(HopPlayer *)((Hero *)&g_hero)));
    } else if ((*(HopPlayer *)((Hero *)&g_hero)).state == 72) {
        if ((*(HopPlayer *)((Hero *)&g_hero)).anim_frame >= 5.0f && (*(HopPlayer *)((Hero *)&g_hero)).anim_frame <= 18.0f) {
            if ((*(HopPlayer *)((Hero *)&g_hero)).anim_frame > 15.0f) {
                ApproachValue(&(*(HopPlayer *)((Hero *)&g_hero)).ledge_jump_speed, 0.0f, 0.002222222276031971f);
            } else {
                ApproachValue(&(*(HopPlayer *)((Hero *)&g_hero)).ledge_jump_speed, 0.02083333395421505f, 0.002222222276031971f);
            }
        }
        probe_start[1] = 0.0f;
        probe_start[0] = (*(HopPlayer *)((Hero *)&g_hero)).ledge_jump_speed;
        probe_start[2] = FastVecDot(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).velocity.i[0]), ((float *)&(*(HopPlayer *)((Hero *)&g_hero)).field20.i[0]));
        matrix_mul_vec3(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).velocity.i[0]), probe_start, &(*(HopPlayer *)((Hero *)&g_hero)));
    } else if ((*(HopPlayer *)((Hero *)&g_hero)).state == 11) {
        (*(HopPlayer *)((Hero *)&g_hero)).move_yaw = (*(HopPlayer *)((Hero *)&g_hero)).takeoff_yaw;
        qcopy(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).move_dir.i[0]), ((float *)&(*(HopPlayer *)((Hero *)&g_hero)).field480.i[0]));
        hero_steer_heading(0, 0.04f, 0.2f, 0.116355299949646f);
        if ((*(HopPlayer *)((Hero *)&g_hero)).field4D4 != 3) {
            (*(HopPlayer *)((Hero *)&g_hero)).ground_speed = (*(HopPlayer *)((Hero *)&g_hero)).air_target_speed;
        } else {
            (*(HopPlayer *)((Hero *)&g_hero)).ground_speed = 0.0f;
        }
        if ((*(HopPlayer *)((Hero *)&g_hero)).field52D) {
            float drift = (*(HopPlayer *)((Hero *)&g_hero)).stick_magnitude * 0.0833333358168602f;

            if (drift < 0.03333333507180214f) drift = 0.03333333507180214f;
            ApproachValue(&(*(HopPlayer *)((Hero *)&g_hero)).high_jump_drift_speed, drift, 0.010277777910232544f);
            (*(HopPlayer *)((Hero *)&g_hero)).ground_speed = (*(HopPlayer *)((Hero *)&g_hero)).flat_speed;
        } else if ((*(HopPlayer *)((Hero *)&g_hero)).field49E && (*(HopPlayer *)((Hero *)&g_hero)).field4AE < 12) {
            ApproachValue(&(*(HopPlayer *)((Hero *)&g_hero)).high_jump_drift_speed, 0.0f, 0.002222222276031971f);
        } else {
            ApproachValue(&(*(HopPlayer *)((Hero *)&g_hero)).high_jump_drift_speed, 0.07f, 0.002222222276031971f);
        }
        if (!(*(HopPlayer *)((Hero *)&g_hero)).field22C3) {
            (*(HopPlayer *)((Hero *)&g_hero)).velocity.f[0] = FastCos((*(HopPlayer *)((Hero *)&g_hero)).high_jump_drift_yaw) * (*(HopPlayer *)((Hero *)&g_hero)).high_jump_drift_speed;
            (*(HopPlayer *)((Hero *)&g_hero)).velocity.f[1] = FastSin((*(HopPlayer *)((Hero *)&g_hero)).high_jump_drift_yaw) * (*(HopPlayer *)((Hero *)&g_hero)).high_jump_drift_speed;
        } else {
            cam_set_view_space_vector_length(probe_start, ((float *)&(*(HopPlayer *)((Hero *)&g_hero)).field470.i[0]), (*(HopPlayer *)((Hero *)&g_hero)).high_jump_drift_speed);
            cam_set_view_space_height(probe_start, probe_start, 0.0f);
            cam_set_view_space_vector_length(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).velocity.i[0]), ((float *)&(*(HopPlayer *)((Hero *)&g_hero)).velocity.i[0]), 0.0f);
            FastVecAdd(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).velocity.i[0]), ((float *)&(*(HopPlayer *)((Hero *)&g_hero)).velocity.i[0]), probe_start);
        }
        if (!(*(HopPlayer *)((Hero *)&g_hero)).field22C3 && !(*(HopPlayer *)((Hero *)&g_hero)).field52D) {
            float drift = (*(HopPlayer *)((Hero *)&g_hero)).air_target_speed * FastSin(FastDiffRots((*(HopPlayer *)((Hero *)&g_hero)).takeoff_yaw, (*(HopPlayer *)((Hero *)&g_hero)).high_jump_drift_yaw));

            (*(HopPlayer *)((Hero *)&g_hero)).velocity.f[0] += FastCos((*(HopPlayer *)((Hero *)&g_hero)).takeoff_yaw) * drift;
            (*(HopPlayer *)((Hero *)&g_hero)).velocity.f[1] += FastSin((*(HopPlayer *)((Hero *)&g_hero)).takeoff_yaw) * drift;
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).momentum.i[0]), ((float *)&(*(HopPlayer *)((Hero *)&g_hero)).move_impulse.i[0]));
    } else if ((*(HopPlayer *)((Hero *)&g_hero)).state == 17) {
        (*(HopPlayer *)((Hero *)&g_hero)).move_yaw = (*(HopPlayer *)((Hero *)&g_hero)).field4F0.f[3];
        qcopy(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).move_dir.i[0]), ((float *)&(*(HopPlayer *)((Hero *)&g_hero)).field4F0.i[0]));
        if ((*(HopPlayer *)((Hero *)&g_hero)).state_timer >= 10) {
            hero_steer_heading(-1, 0.041999999433755875f, 0.2f, 0.1978040188550949f);
        }
        if ((*(HopPlayer *)((Hero *)&g_hero)).state_timer >= 9) {
            if (!(*(HopPlayer *)((Hero *)&g_hero)).field348) {
                (*(HopPlayer *)((Hero *)&g_hero)).velocity.f[0] = FastCos((*(HopPlayer *)((Hero *)&g_hero)).move_yaw) * 0.08166667073965073f;
                (*(HopPlayer *)((Hero *)&g_hero)).velocity.f[1] = FastSin((*(HopPlayer *)((Hero *)&g_hero)).move_yaw) * 0.08166667073965073f;
            } else {
                cam_set_view_space_vector_length(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).velocity.i[0]), ((float *)&(*(HopPlayer *)((Hero *)&g_hero)).velocity.i[0]), 0.0f);
                vec_scale_to_length(probe_start, ((float *)&(*(HopPlayer *)((Hero *)&g_hero)).move_dir.i[0]), 0.08166667073965073f);
                FastVecAdd(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).velocity.i[0]), ((float *)&(*(HopPlayer *)((Hero *)&g_hero)).velocity.i[0]), probe_start);
            }
        }
        (*(HopPlayer *)((Hero *)&g_hero)).ground_speed = (*(HopPlayer *)((Hero *)&g_hero)).flat_speed;
    } else if ((*(HopPlayer *)((Hero *)&g_hero)).state == 0x81 && !g_hero_height_zone_active) {
        hero_steer_heading(0, 0.04f, 0.2f, (*(HopPlayer *)((Hero *)&g_hero)).field494);
        (*(HopPlayer *)((Hero *)&g_hero)).ground_speed = 0.0f;
    } else {
        if ((*(HopPlayer *)((Hero *)&g_hero)).state == 44) {
            yaw = (*(HopPlayer *)((Hero *)&g_hero)).yaw;
            (*(HopPlayer *)((Hero *)&g_hero)).yaw_error = math_approach_with_velocity(&yaw, (*(HopPlayer *)((Hero *)&g_hero)).move_yaw, &(*(HopPlayer *)((Hero *)&g_hero)).yaw_rate,
                                      0.018f, 0.2f, 0.12217307090759277f, 0);
            {
                float delta = fast_subtract_rotations(yaw, (*(HopPlayer *)((Hero *)&g_hero)).yaw);

                hero_start_pose_offset(0.0f, 0.0f, delta);
            }
        } else {
            float saved = (*(HopPlayer *)((Hero *)&g_hero)).move_yaw;

            qcopy(probe_start, ((float *)&(*(HopPlayer *)((Hero *)&g_hero)).move_dir.i[0]));
            if ((*(HopPlayer *)((Hero *)&g_hero)).field1454) {
                (*(HopPlayer *)((Hero *)&g_hero)).move_yaw = HOP_SAVED.yaw;
                qcopy(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).move_dir.i[0]), HOP_SAVED.direction.f);
            }
            hero_steer_heading(0, 0.04f, 0.2f, (*(HopPlayer *)((Hero *)&g_hero)).field494);
            if ((*(HopPlayer *)((Hero *)&g_hero)).field1454) {
                (*(HopPlayer *)((Hero *)&g_hero)).field1458 = saved;
                qcopy(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).field1440.i[0]), probe_start);
                (*(HopPlayer *)((Hero *)&g_hero)).move_yaw = saved;
                qcopy(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).move_dir.i[0]), ((float *)&(*(HopPlayer *)((Hero *)&g_hero)).field1440.i[0]));
            }
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).momentum.i[0]), ((float *)&(*(HopPlayer *)((Hero *)&g_hero)).move_impulse.i[0]));
        rate = 0.0055555556900799274f;
        if ((*(HopPlayer *)((Hero *)&g_hero)).target_speed < g_hero_airborne_speed_limit * 0.0033333336468786f) {
            if ((*(HopPlayer *)((Hero *)&g_hero)).control_mode == 2) {
                float decel = (*(HopPlayer *)((Hero *)&g_hero)).fieldA84;

                if ((*(HopPlayer *)((Hero *)&g_hero)).field1492) decel = 0.000047222223947152495f;
                speed = cam_get_view_space_vector_length(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).velocity.i[0]));
                ApproachValue(&speed, 0.0f, decel);
                cam_set_view_space_vector_length(((float *)&(*(HopPlayer *)((Hero *)&g_hero)).velocity.i[0]), ((float *)&(*(HopPlayer *)((Hero *)&g_hero)).velocity.i[0]), speed);
                return;
            }
            if ((*(HopPlayer *)((Hero *)&g_hero)).field34A) {
                rate = 0.003055555745959282f;
            } else if ((*(HopPlayer *)((Hero *)&g_hero)).field524) {
                rate = 0.0005555555690079927f;
            } else {
                rate = 0.002222222276031971f;
            }
        }
        if ((*(HopPlayer *)((Hero *)&g_hero)).field528 && (*(HopPlayer *)((Hero *)&g_hero)).field1492) {
            rate = 0.00013888889225199819f;
            if ((*(HopPlayer *)((Hero *)&g_hero)).stick_magnitude > 0.9f) {
                BuildOffsetVectorPair(probe_start, probe_end, 0, 0.5f, -1.5f);
                probe_start[0] += FastCos((*(HopPlayer *)((Hero *)&g_hero)).move_yaw) * 0.7f;
                probe_start[1] += FastSin((*(HopPlayer *)((Hero *)&g_hero)).move_yaw) * 0.7f;
                probe_end[0] += FastCos((*(HopPlayer *)((Hero *)&g_hero)).move_yaw) * 0.7f;
                probe_end[1] += FastSin((*(HopPlayer *)((Hero *)&g_hero)).move_yaw) * 0.7f;
                if (CollLine(probe_start, probe_end, 2, 0, 0) && GetCollHitMaterial() != 7) {
                    (*(HopPlayer *)((Hero *)&g_hero)).target_speed = 0.0833333358168602f;
                    rate = 0.0027777778450399637f;
                }
            }
            if ((*(HopPlayer *)((Hero *)&g_hero)).state == 15) {
                hero_resolve_stick_direction(0, 0.0416666679084301f);
                rate = 0.0008333333535119891f;
            }
            if ((*(HopPlayer *)((Hero *)&g_hero)).field320 > 0.2617994248867035f) {
                (*(HopPlayer *)((Hero *)&g_hero)).target_speed = 0.0f;
                rate = (*(HopPlayer *)((Hero *)&g_hero)).field320 * 0.003183098277077079f;
            }
        }
        ApproachHeroVelocity(rate);
    }
}
#undef HOP_SAVED

#define NOT_SDA __attribute__((section(".data")))

/* rac1-decomp src/core/00118A40.c: func_00118EC0 */

/* the level's pointer to the byte the record carries in its second flag byte */
extern u32 g_part_tex_sparkle;
extern u32 g_part_tex_streak;

/* the list of mobs: level 04 has it at 0x001BD380, every level at its own address */
extern MobList g_level_update_mob_list;

/* shared callee, named by its catalogue row (04:0031D3C8) */

/* Walks the list of mobs: the ones of type 0xE29 get the 0x800 flag, the ones of type
   0xD54 are handed to UpdateEquipmentPieces, and the ones of type 0xFA0 with a 0x68 pointer
   get that pointer's block (from +0xC) to math_store_angle_update_result. */

/* sched1 hoists the last statement of */

/* Copies the caller's matrix into a local one, takes the two aim angles off
   the target vector, springs one of them, and turns the copy by the three
   angles before handing its axes to the caller. */

/* Returns the float steps entries back from the head of a 30-entry history ring (steps capped
   at the ring's count); RAC1's read_pad_float_history. */

/* the level's pointer to the byte the record carries in its second flag byte */

/* the block at +0x20 of the record of kind 0x1A: what part_update_target_following reads to keep
   the effect on its target or on one of the target's joints */

/* Builds the record of kind 0x1A that follows TARGET for DURATION frames, with COLOR
   and its alpha byte: it starts at the target, or at its joint JOINT moved 0.4 toward
   g_camera_l04_position when JOINT is not -1. */

/* Same body as part_update_stretched_streak, with this function's own callees. */

/* clears the three grids of every ripple patch and sets the patch's header fields */

/* Cull a water grid tile against the near and far clip volumes, then submit it.
 * Adapted from RAC1 cull_and_submit_water_grid_tile (GPL-3.0), itself adapted
 * from Lombyte src/overlays/shared/gameplay/entities/002b8c08.c. */

/* Build the eight cardinal and diagonal neighbor indices for each water tile. */

/* Record the neighboring cells of the 16-unit grid. */

/* returns the packed header's signed rounded sixteen-byte block count in word units */

/* Toggle the water controller, animate its height, and disturb its ripple tiles. */

typedef struct {
    u32 value;
    float factor;
    u32 pad[2];
} TblEntry;
extern WaterSplashTable g_water_splash_table;

extern unsigned char g_bouncing_weapon_index;
extern int g_debris_l04_model_id __attribute__((sda));
extern CollisionHit g_probe_hit;

/* A sixteen-byte record per spawn slot: three floats the level fills in. */

extern Vec4f g_particle_positions[];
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

/* A sixteen-byte record per spawn slot (L04SpawnRecord, above). */

extern Vec4f g_particle_positions[];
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

extern u32 g_running_total __attribute__((sda));

/* adds VALUE to the running total and returns the total as it was before */
