/* ship_camera_move_pal, the PAL copy of ship_camera_move: the same C. */
#include "common.h"
#include "structs/cuboid.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/hero_ship.h"
#include "structs/ship_flight.h"
#include "game/math.h"
#include "game/hero.h"

/* ship_camera_move_pal needs -g -frac2-qcopy -frac2-qcopy-barrier besides -G8, so it has a unit
   of its own (config/cflags.txt). */


extern char *g_camera_defs_alt, *g_moby_pool_start_l05;
extern int g_current_map_index;
/* Retail splits this address: its lui fills a branch delay slot on its own. */
extern char *g_chase_target __attribute__((nosda));
extern Cuboid *g_spheres_l05 __attribute__((sda));
/* The output vector. As an incomplete sda array its address stays one `la` (an adjacent
   lui/addiu pair), which reorg does not copy into the early exits' delay slots. */
extern char g_ship_saved_position[] __attribute__((sda));
extern float g_ship_speed __attribute__((sda));
extern float g_ship_boost_speed __attribute__((sda)), g_ship_race_boost_speed __attribute__((sda));
extern float g_ship_boost_stiffness __attribute__((sda)), g_ship_speed_stiffness __attribute__((sda));
extern float g_cam_rise_rate_end __attribute__((sda)), g_cam_rise_rate_start __attribute__((sda));
extern float g_cam_side_high __attribute__((sda)), g_cam_side_low __attribute__((sda));
extern float g_ship_roll_side_speed __attribute__((sda)), g_cam_climb_rate_end_a __attribute__((sda));
extern float g_cam_climb_rate_end_b __attribute__((sda)), g_cam_climb_rate_start __attribute__((sda));
extern float g_ship_forward_offset __attribute__((sda));

#define FRAME_TIME 0.020000001f /* 1/60 s */
#define DEG_TO_RAD 0.017453294f

static inline float Lerp_L05_004432E0(float from, float to, float t)
{
    return from + (to - from) * t;
}

/* Moves the camera position at camera+0x30 along its moby's +0xC0 direction by the moby
   state's speed, which outside level 20 first approaches a goal (math_step_spring_damper_clamped). Level 20 adds
   a height and a side step interpolated from the record's +0x50 block; level 15 adds an
   interpolated climb (written per arm, so jump2 cross-jumps the common tail) and clamps the
   height to 400..650. A sway along camera+0x10 driven by the record's +0xD4 block follows, then
   the [5, 1000] box clamp and a pull back towards entry `index` of g_spheres_l05. The frame's
   motion is accumulated at record+0x30; the position is copied to g_ship_saved_position. */
void ship_camera_move_pal(Camera *camera)
{
    Vec4 motion;
    Vec4 delta;
    ShipCamState *cam_state = camera->state_buf;
    Moby *moby = g_moby_pool_start_l05
        + (*(int *)(*(char **)(g_camera_defs_alt + camera->def_index * 32 + 0x1C) + 0x20) << 8);
    HeroShipVars *state = moby->pvars;

    if (g_current_map_index != LEVEL_YEEDIL) {
        float goal;
        if (state->boost_frames) {
            goal = (space_is_race() ? g_ship_race_boost_speed : g_ship_boost_speed) * FRAME_TIME;
            state->speed = math_step_spring_damper_clamped(&state->acceleration,
                state->speed, goal, g_ship_boost_stiffness, 0.2f, 0.0f);
        } else {
            goal = g_ship_speed * FRAME_TIME;
            state->speed = math_step_spring_damper_clamped(&state->acceleration,
                state->speed, goal, g_ship_speed_stiffness, 0.2f, 0.0f);
        }
    }
    FastVecScale(&motion, moby->rot_rows, state->speed);
    FastVecAdd(camera->pos, camera->pos, &motion);
    qzero_nc(cam_state->velocity);

    if (g_current_map_index == LEVEL_YEEDIL) {
        ShipSteering *input = &((ShipCamState *)camera->state_buf)->steering;
        float t = -input->angles[1] / (input->limits[1] * DEG_TO_RAD);
        float rise = (g_cam_rise_rate_start + (g_cam_rise_rate_end - g_cam_rise_rate_start) * t) * FRAME_TIME;
        float sideLow = g_cam_side_low, sideHigh = g_cam_side_high;
        float side;
        camera->pos[2] += rise;
        cam_state->velocity[2] = rise;
        t = input->angles[2] / (input->limits[2] * DEG_TO_RAD);
        side = (sideLow + (sideHigh - sideLow) * t) * FRAME_TIME;
        FastVecScale(&delta, camera->basis[1], side);
        FastVecAdd(camera->pos, camera->pos, &delta);
        FastVecAdd(cam_state->velocity, cam_state->velocity, &delta);
    }

    if (g_current_map_index == LEVEL_GORN) {
        float oldHeight = camera->pos[2];
        float t = cam_state->climb;
        float climb;
        if (space_is_race())
            climb = Lerp_L05_004432E0(g_cam_climb_rate_start, g_cam_climb_rate_end_b, t) * FRAME_TIME;
        else
            climb = Lerp_L05_004432E0(g_cam_climb_rate_start, g_cam_climb_rate_end_a, t) * FRAME_TIME;
        camera->pos[2] += climb;
        if (camera->pos[2] < 400.0f)
            camera->pos[2] = 400.0f;
        else if (camera->pos[2] > 650.0f)
            camera->pos[2] = 650.0f;
        cam_state->velocity[2] = camera->pos[2] - oldHeight;
    }

    {
        ShipRoll *roll = &((ShipCamState *)camera->state_buf)->roll;
        if (roll->direction) {
            float amount = IntToFloat(roll->frames);
            amount = g_ship_roll_side_speed * FastSin(amount * roll->rate * PI);
            if (roll->direction == 1)
                amount = -amount;
            FastVecScale(&delta, camera->basis[1], amount);
            FastVecAdd(camera->pos, camera->pos, &delta);
            FastVecAdd(cam_state->velocity, cam_state->velocity, &delta);
        }
    }

    if (camera->pos[0] < 5.0f) camera->pos[0] = 5.0f;
    if (camera->pos[1] < 5.0f) camera->pos[1] = 5.0f;
    if (camera->pos[2] < 5.0f) camera->pos[2] = 5.0f;
    if (camera->pos[0] > 1000.0f) camera->pos[0] = 1000.0f;
    if (camera->pos[1] > 1000.0f) camera->pos[1] = 1000.0f;
    if (camera->pos[2] > 1000.0f) camera->pos[2] = 1000.0f;

    if (!space_is_race() && g_chase_target) {
        int index = **(int **)(g_chase_target + 0x68);
        if (index >= 0) {
            Cuboid *sphere = &g_spheres_l05[index];
            float radius = FastVecLength(sphere) - g_ship_forward_offset;
            float distance;
            FastVecSub(&delta, sphere->position, camera->pos);
            distance = FastVecLength(&delta);
            if (radius < distance) {
                vec_scale_to_length(&delta, &delta, distance - radius);
                FastVecAdd(camera->pos, camera->pos, &delta);
            }
        }
    }
    vec_copy(g_ship_saved_position, camera->pos);
}
