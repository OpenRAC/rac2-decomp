/* ship_read_steering_pal, the PAL copy of ship_read_steering: the same C, where the roll and combo
   timers scale to 50 Hz (the tunables are read as ints) and roll_inverse is stored before roll_delay. */
#include "common.h"
#include "units.h"
#include "structs/ship_flight.h"
#include "structs/camera.h"
#include "pal_frames.h"
#include "enums/level.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/hero.h"
#include "structs/pad.h"
#include "structs/ship_item.h"
#include "game/camera.h"
#include "game/system.h"

/* The steering input reader. The controller block's analog stick and button words are read
   through the plain symbol (lui/addiu), its small tunables through $gp, so the unit is -G8.
   -frac2-zero-ti-por gives the quadword zero of the axis vector (por + sq) and
   -frac2-hazard-labels keeps the deadzone division's join label on its mtc1 hazard nop. */

typedef struct {
    char pad0[0x108];
    float stick_x, stick_y;
    char pad110[0x90];
    union {
        long buttons;
        struct { int held, pressed; } words;
    } input;
} ShipPad;

extern int g_current_map_index;
extern unsigned char g_cheat_mirrored_levels;
extern float g_ship_stick_deadzone __attribute__((sda));
extern float g_ship_climb_stiffness __attribute__((sda));
extern float g_ship_climb_damping __attribute__((sda));
extern float g_ship_climb_max_step __attribute__((sda));
extern float g_ship_horizontal_input_ramp __attribute__((sda));
extern float g_ship_vertical_input_ramp __attribute__((sda));
extern float g_ship_input_ramp_step __attribute__((sda));
extern int g_ship_roll_frames __attribute__((sda));
extern int g_ship_roll_delay_offset __attribute__((sda));
extern int g_ship_warp_frames __attribute__((sda));
extern int g_ship_warp_delay __attribute__((sda));
extern int g_ship_state __attribute__((sda));
extern ShipItem g_ship_items_l05[];
extern int ship_update_turn_animation_pal(char *);

/* Reads the stick and buttons into pitch and yaw rates for the ship, and handles the barrel roll and double-tap combo timers (PAL: 50 Hz). */
void ship_read_steering_pal(Camera *obj, float *yawRate, float *pitchRate)
{
    float axis[4] __attribute__((aligned(16)));
    ShipSteering *state = &((ShipCamState *)obj->state_buf)->steering;
    float vertical, horizontal;
    ShipRoll *roll;

    ship_load_settings(obj);
    horizontal = -g_pad_state.analog[2];
    vertical = g_pad_state.analog[3];
    if (math_fabs(vertical) < g_ship_stick_deadzone) {
        if (vertical == 0.0f) {
            if (g_pad_state.held & PAD_UP) {
                vertical = -g_ship_vertical_input_ramp;
                g_ship_vertical_input_ramp += g_ship_input_ramp_step;
                if (g_ship_vertical_input_ramp > 1.0f) g_ship_vertical_input_ramp = 1.0f;
            } else if (g_pad_state.held & PAD_DOWN) {
                vertical = g_ship_vertical_input_ramp;
                g_ship_vertical_input_ramp += g_ship_input_ramp_step;
                if (g_ship_vertical_input_ramp > 1.0f) g_ship_vertical_input_ramp = 1.0f;
            } else {
                g_ship_vertical_input_ramp = 0.0f;
            }
        } else {
            vertical = 0.0f;
            g_ship_vertical_input_ramp = vertical;
        }
    } else {
        g_ship_vertical_input_ramp = 0.0f;
        if (vertical > 0.0f)
            vertical = (vertical - g_ship_stick_deadzone) / (1.0f - g_ship_stick_deadzone);
        else
            vertical = (vertical + g_ship_stick_deadzone) / (1.0f - g_ship_stick_deadzone);
    }
    if (horizontal == 0.0f) {
        if (g_pad_state.held & PAD_LEFT) {
            horizontal = g_ship_horizontal_input_ramp;
            g_ship_horizontal_input_ramp += g_ship_input_ramp_step;
            if (g_ship_horizontal_input_ramp > 1.0f) g_ship_horizontal_input_ramp = 1.0f;
        } else if (g_pad_state.held & PAD_RIGHT) {
            horizontal = -g_ship_horizontal_input_ramp;
            g_ship_horizontal_input_ramp += g_ship_input_ramp_step;
            if (g_ship_horizontal_input_ramp > 1.0f) g_ship_horizontal_input_ramp = 1.0f;
        } else {
            g_ship_horizontal_input_ramp = 0.0f;
        }
    } else {
        g_ship_horizontal_input_ramp = 0.0f;
    }
    if ((g_current_map_index != LEVEL_FELTZIN_SYSTEM && g_current_map_index != LEVEL_HRUGIS_CLOUD) || !space_is_race()) {
        if (horizontal < 0.0f) horizontal = -(horizontal * horizontal);
        else horizontal = horizontal * horizontal;
        if (vertical < 0.0f) vertical = -(vertical * vertical);
        else vertical = vertical * vertical;
    }
    if (state->turn_mode == SHIP_TURN_NONE && (horizontal != 0.0f || vertical != 0.0f)) {
        state->unk_1F = 0;
        state->turn_mode = SHIP_TURN_STEERED;
    } else if (state->turn_mode == SHIP_TURN_STEERED) {
        state->unk_1F = 0;
    }
    *(VecQuad *)axis = 0;
    axis[3] = axis[2] = 1.0f;
    if (state->turn_mode < SHIP_TURN_AROUND && ((g_pad_state.pressed & (PAD_L2 | PAD_R2)) || ship_is_at_level_edge(obj))) {
        if (math_fabs(FastVecDot(axis, obj)) < 0.7f)
            state->turn_mode = SHIP_TURN_AROUND;
    }
    if (ship_update_turn_animation_pal(obj)) {
        *pitchRate = (*yawRate = 0.0f);
    }
    *pitchRate = (-vertical * DEG(1)) * state->limits[1];
    *yawRate = (horizontal * DEG(1)) * state->limits[2];
    state->angles[1] = math_step_spring_damper_clamped(&state->speeds[1], state->angles[1], *pitchRate,
                                 state->pitch_spring[0], state->pitch_spring[1], state->pitch_spring[2]);
    state->angles[2] = math_step_spring_damper_clamped(&state->speeds[2], state->angles[2], *yawRate,
                               state->yaw_spring[0], state->yaw_spring[1], state->yaw_spring[2]);
    {
        ShipCamState *record = obj->state_buf;
        record->climb = math_step_spring_damper_clamped(&record->climb_speed, record->climb, vertical,
                                      g_ship_climb_stiffness, g_ship_climb_damping, g_ship_climb_max_step);
    }
    *pitchRate = state->angles[1];
    *yawRate = state->angles[2];
    roll = &((ShipCamState *)obj->state_buf)->roll;
    if (roll->frames && FastDecTimer(&roll->frames))
        roll->direction = 0;
    if (roll->delay == 0) {
        if (((ShipPad *)&g_pad_state)->input.buttons & 0xC) {
            roll->frames = PAL_FRAMES(g_ship_roll_frames);
            roll->rate = 1.0f / IntToFloat(roll->frames);
            roll->delay = roll->frames + PAL_FRAMES(g_ship_roll_delay_offset);
            if (g_pad_state.held & PAD_L1) roll->direction = -1;
            else roll->direction = 1;
            if (g_cheat_mirrored_levels) roll->direction = roll->direction == -1 ? 1 : -1;
        }
    } else {
        FastDecTimer(&roll->delay);
    }
    if (FastDecTimer(&roll->warp_delay) && g_ship_items_l05[SHIP_ITEM_HYPERSPACE].is_owned && g_current_map_index != LEVEL_YEEDIL) {
        if ((g_pad_state.held & (PAD_L2 | PAD_R2)) == 3 || (g_pad_state.held & (PAD_L1 | PAD_R1)) == 0xC) {
            roll->warp_delay = PAL_FRAMES(g_ship_warp_delay);
            g_ship_state = SHIP_WARPS_OUT;
            roll->warp_frames = PAL_FRAMES(g_ship_warp_frames);
            roll->warp_rate = 1.0f / IntToFloat(roll->warp_frames);
        }
    }
}
