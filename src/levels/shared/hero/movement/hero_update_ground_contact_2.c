#include "common.h"
#include "units.h"
#include "enums/level.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/camera.h"

extern int g_spherical_world_l07 MACRO_ADDR;
extern int g_current_map_index __attribute__((sda));
extern int g_hollow_world_l07 __attribute__((sda));
extern CollisionHit g_collision_hit_l07;
extern void hero_build_relative_offset(float *, float, float, float, int);
/* This entry is +0x24 inside the catalogued ASM extent, not a new function identity. */


typedef struct {
    /* 0x00 */ u8 pad_00[0x1E];
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u8 pad_20[0x1C];
    /* 0x3C */ u32 unk_3C;
} HeroUpdateGroundContactRecord;

/* Checks the ground under the hero each frame: finds the floor height and slope, and works out how his feet should tilt. */
void hero_update_ground_contact_l07(void)
{
    float end[4];
    float start[4];
    float difference[4];
    float left[4];
    float right[4];
    float angles[2];
    float normal[4];
    float reach, scale;
    int side;
    ++g_hero.air_frames;
    g_hero.ground_normal[2] = 1.0f;
    ++g_hero.frames_off_ground;
    g_hero.ground_normal[0] = 0;
    g_hero.ground_normal[1] = 0;
    g_hero.ground_slope = 0.0f;
    g_hero.ground_z = 0.0f;
    vec_clear_128(g_hero.ground_point);
    g_hero.on_no_walk_moby = 0;
    g_hero.ground_distance = 32.0f;
    g_hero.ground_moby = 0;
    scale = 2.2f;
    if (g_hero.in_water_frames)
        ++g_hero.in_water_frames;
    reach = g_hero.capsule_radius * scale;
    if (g_hero.state.control_mode == HERO_MODE_FALL)
        reach = g_hero.capsule_radius * 2.9f;
    if (hero_is_in_water())
        reach = 0.0f;
    BuildOffsetVectorPair(start, end, 1, reach, -48.0f);
    if (CollLine(start, end, 2, g_hero.moby, 0)) {
        g_hero.ground_sound_class = get_coll_hit_surface_kind();
        if ((unsigned char *)g_collision_hit_l07.moby)
            g_hero.ground_sound_class = 0;
        if (g_current_map_index == LEVEL_SIBERIUS && (unsigned char *)g_collision_hit_l07.moby)
            g_hero.ground_sound_class = 1;
        g_hero.ground_type = GetCollHitMaterial();
        if (!g_hero.ground_type) {
            g_hero.water_surface_z = coll_get_ground_height_at_position(g_collision_hit_l07.point.f, g_hero.water_surface_normal);
            if (g_hero.motion.pos[2] < g_hero.water_surface_z && g_hero.in_water_frames < 1)
                g_hero.in_water_frames = 1;
            if (!CollLine(start, end, 0x24, g_hero.moby, 0))
                goto contacts_done;
            g_hero.ground_sound_class = get_coll_hit_surface_kind();
        }
        if (g_hero.ground_type == GROUND_ICE_WATER) {
            start[2] = g_collision_hit_l07.point.f[2] - 0.01f;
            g_hero.water_surface_z = g_collision_hit_l07.point.f[2];
            if (!CollLine(start, end, 4, g_hero.moby, 0))
                goto contacts_done;
        }
        if (g_hero.ground_type == GROUND_QUICKSAND) {
            start[2] = g_collision_hit_l07.point.f[2] - 0.01f;
            g_hero.sink_surface_z = g_collision_hit_l07.point.f[2];
            if (!CollLine(start, end, 4, g_hero.moby, 0))
                goto contacts_done;
        }
        if (g_hero.ground_type == GROUND_DEADLY) {
            g_hero.sink_surface_z = g_collision_hit_l07.point.f[2];
        } else {
            if ((unsigned char *)g_collision_hit_l07.moby) {
                HeroUpdateGroundContactRecord *record;
                if (moby_is_in_special_class_range((char *)(unsigned char *)g_collision_hit_l07.moby))
                    g_hero.on_no_walk_moby = 1;
                record = (unsigned char *)moby_get_target_info((unsigned char *)g_collision_hit_l07.moby);
                if (record && (record->unk_1E & 8))
                    g_hero.on_no_walk_moby = 1;
                record = (unsigned char *)moby_get_ride((unsigned char *)g_collision_hit_l07.moby);
                if (record && (record->unk_3C & 8))
                    g_hero.on_no_walk_moby = 1;
            }
            if (g_collision_hit_l07.surface > 0) {
                qcopy(g_hero.ground_point, g_collision_hit_l07.point.f);
                g_hero.ground_z = g_collision_hit_l07.point.f[2];
                if (g_spherical_world_l07)
                    g_hero.ground_z = gravity_get_center_distance(g_collision_hit_l07.point.f);
                g_hero.ground_distance = fast_vec_dist(g_hero.motion.pos, g_hero.ground_point);
                g_hero.ground_moby = (int)g_collision_hit_l07.moby;
                sceVu0Normalize(g_hero.ground_normal, g_collision_hit_l07.normal.f);
                g_hero.ground_slope = cam_get_view_space_angle(g_collision_hit_l07.normal.f);
                g_hero.downhill_yaw = fast_arc_tan(g_collision_hit_l07.normal.f[0], g_collision_hit_l07.normal.f[1]);
                FastVecSub(difference, g_hero.ground_point, g_hero.motion.pos);
                if (FastVecDot(difference, g_hero.ground_normal) > 0.0f)
                    g_hero.ground_distance = -g_hero.ground_distance;
                if (g_hero.ground_distance < 0.02f) {
                    g_hero.frames_off_ground = 0;
                    if (g_hero.ground_slope <= DEG(50) || g_hero.gravity_mode) {
                        g_hero.air_frames = 0;
                        g_hero.last_landed_moby = (int)g_collision_hit_l07.moby;
                    }
                }
            }
        }
    }
contacts_done:
    if (g_hero.motion.pos[2] > g_hero.water_surface_z)
        g_hero.in_water_frames = 0;
    if (g_hero.air_frames) {
        g_hero.grounded_frames = 0;
    } else {
        ++g_hero.grounded_frames;
        qcopy(g_hero.last_ground_point, g_hero.ground_point);
        if (g_hero.state.current != HERO_STATE_BURN_JUMP)
            g_hero.sink_jump_count = 0;
    }
    vec_clear_128(g_hero.gravity_dir);
    switch (g_hero.gravity_mode) {
    case HERO_GRAVITY_WORLD_DOWN:
        g_hero.gravity_dir[2] = -1.0f;
        break;
    case HERO_GRAVITY_OPPOSITE_GROUND_NORMAL:
        if (g_hollow_world_l07) {
            vec_compute_flat_direction_from_point(g_hero.motion.pos, g_hero.gravity_dir, 0);
        } else {
            if (g_hero.gravity_override[3] != 0.0f) {
                ApproachValue(&g_hero.gravity_override[3], 0.0f, 1.0f);
                qcopy(g_hero.gravity_dir, g_hero.gravity_override);
            } else {
                qcopy(g_hero.gravity_dir, g_hero.ground_normal);
                FastVecScale(g_hero.gravity_dir, g_hero.gravity_dir, -1.0f);
            }
        }
        break;
    case HERO_GRAVITY_TOWARD_REFERENCE_POINT:
        {
            float sign = -1.0f;
            if (g_hero.motion.gravity_point[3] > 0.0f)
                sign = 1.0f;
            FastVecSub(g_hero.gravity_dir, g_hero.motion.gravity_point, g_hero.motion.pos);
            vec_scale_to_length(g_hero.gravity_dir, g_hero.gravity_dir, sign);
        }
        break;
    }
    g_hero.ground_pitch = 0.0f;
    g_hero.ground_roll = 0.0f;
    g_hero.foot_roll[0] = 0;
    g_hero.foot_roll[1] = 0;
    g_hero.foot_pitch[0] = 0;
    g_hero.foot_pitch[1] = 0;
    g_hero.foot_height[0] = 0;
    g_hero.foot_height[1] = 0;
    if (g_hero.ground_distance < 0.25f &&
        (g_hero.state.control_mode == HERO_MODE_IDLE || g_hero.state.control_mode == HERO_MODE_CROUCH || g_hero.state.control_mode == HERO_MODE_NO_CONTROL || g_hero.state.control_mode == HERO_MODE_HURT ||
         (g_hero.state.control_mode == HERO_MODE_JUMP && g_hero.frames_since_landing) || g_hero.state.control_mode == HERO_MODE_RUN)) {
        hero_compute_angles_to_local_dir(g_hero.ground_normal, difference);
        if (difference[1] > -DEG(45) && difference[1] < DEG(45))
            g_hero.ground_pitch = difference[1];
        if (difference[0] > -DEG(45) && difference[0] < DEG(45))
            g_hero.ground_roll = difference[0];
        for (side = 0; side < 2; ++side) {
            float angle = DEG(90);
            if (side == 1)
                angle = -angle;
            hero_build_relative_offset(left, 0.2f, angle, 0.45f, 1);
            hero_build_relative_offset(right, 0.2f, angle, -0.45f, 1);
            if (CollLine(left, right, 0x22, g_hero.moby, 0)) {
                if (g_spherical_world_l07) {
                    float firstHeight = gravity_get_center_distance(g_collision_hit_l07.point.f);
                    g_hero.foot_height[side] = firstHeight - gravity_get_center_distance(g_hero.ground_point);
                } else {
                    g_hero.foot_height[side] = g_collision_hit_l07.point.f[2] - g_hero.ground_z;
                }
                if (math_fabs(g_hero.foot_height[side]) > 0.4f)
                    g_hero.foot_height[side] = 0.0f;
                sceVu0Normalize(normal, g_collision_hit_l07.normal.f);
                hero_compute_angles_to_local_dir(normal, angles);
                if (angles[1] > -DEG(45) && angles[1] < DEG(45))
                    g_hero.foot_pitch[side] = angles[1];
                if (angles[0] > -DEG(45) && angles[0] < DEG(45))
                    g_hero.foot_roll[side] = angles[0];
            } else {
                g_hero.foot_height[side] = 0.0f;
                g_hero.foot_pitch[side] = g_hero.ground_pitch;
                g_hero.foot_roll[side] = g_hero.ground_roll;
            }
        }
    }
}
