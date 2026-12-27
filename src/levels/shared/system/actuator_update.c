#include "common.h"
#include "game/gameplay.h"
#include "structs/cam_override.h"

/* The first pad's state (g_actuator_pad_motors is g_pad_state in every program) as far as the
 * vibration goes: the two motor bytes the pad's actuator command is built from. */
typedef struct {
    unsigned char prefix[0x188];
    unsigned char small_motor;
    unsigned char large_motor;
} PadMotors;

/* [2]: the motors are only set while it is non-zero (the vibration option, by its use). */
extern unsigned char g_actuator_vibration_options[3];

/* The small motor's running sum. */
extern int g_actuator_small_motor_sum;

extern PadMotors g_actuator_pad_motors;

/* LevelActuatorCalcPower. */

/* Mixes the vibration's wave channels (LevelActuatorCalcPower) and, with vibration on, sets the
 * pad's motors: the large one to its mixed value, the small one (only on or off) on each time its
 * value's running sum reaches 256, which then drops by 255, so its value says how often it is on. */
void actuator_update(void)
{
    int words[4];
    LevelActuatorCalcPower(words);
    if (g_actuator_vibration_options[2] != 0) {
        g_actuator_small_motor_sum += words[0];
        if (g_actuator_small_motor_sum >= 256) {
            g_actuator_pad_motors.small_motor = 1;
            g_actuator_small_motor_sum -= 255;
        } else {
            g_actuator_pad_motors.small_motor = 0;
        }
        g_actuator_pad_motors.large_motor = ((unsigned char *)words)[4];
    } else {
        words[0] = 0;
        words[1] = 0;
    }
}

/* Clears one byte of each of the 32 64-byte records that end at the level pool root plus
   0x7DD, walking down one record at a time; the stored -1 is the function's return value. */
extern CamOverride g_cam_override_slots_l00[32];
extern int g_cam_override_selected_slot;

/* Switches off all 32 camera override slots and marks that none is selected. */
int cam_clear_override_slots(void)
{
    int i;
    int no_selection = -1;

    for (i = 0; i < 32; i++) {
        g_cam_override_slots_l00[i].active = 0;
    }
    g_cam_override_selected_slot = no_selection;
    return no_selection;
}

extern CamOverride g_cam_override_slots_l16[];

/* Finds a free camera override slot, fills it with starting values and returns it, or returns 0 if all are used. */
CamOverride *cam_alloc_override_slot(int kind)
{
    CamOverride *slot = g_cam_override_slots_l16;
    int i;

    for (i = 0; i < 32; i++) {
        if (slot->active == 0) {
            slot->dist = -1.0f;
            slot->height = -1.0f;
            slot->z_ofs = -1.0f;
            slot->elv = -1.0f;
            slot->fov = -1.0f;
            slot->slide_fac = -1.0f;
            slot->priority = kind;
            slot->turn_speed = 6;
            slot->lock_timer_default = 120;
            slot->active = 1;
            slot->ticks_left = -1;
            slot->strafe = 0;
            slot->slide = 0;
            slot->disable_user_cam = 0;
            slot->look_dir_lock = 0;
            slot->look_dir_release = 0;
            slot->set_level_flag = 0;
            slot->lock_timer = 0;
            return slot;
        }
        slot++;
    }
    return 0;
}
