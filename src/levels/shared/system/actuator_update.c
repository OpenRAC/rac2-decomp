#include "common.h"
#include "globals/cam_override_slots.h"

/* The first pad's state (ref_L00_002D6FD8_03 is g_pad_state in every program) as far as the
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
extern int ref_L00_002D6FD8_02(int words[2]);

/* Mixes the vibration's wave channels (LevelActuatorCalcPower) and, with vibration on, sets the
 * pad's motors: the large one to its mixed value, the small one (only on or off) on each time its
 * value's running sum reaches 256, which then drops by 255, so its value says how often it is on. */
void actuator_update(void)
{
    int words[4];
    ref_L00_002D6FD8_02(words);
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
extern unsigned char g_cam_l00_override_slots[];
extern int g_cam_override_selected_slot;

/* Switches off all 32 camera override slots and marks that none is selected. */
int cam_clear_override_slots(void)
{
    unsigned char *slot = g_cam_l00_override_slots;
    int i;
    int no_selection = -1;

    slot += 0x7DD;
    for (i = 31; i >= 0; i--) {
        *slot = 0;
        slot -= 64;
    }
    g_cam_override_selected_slot = no_selection;
    return no_selection;
}

extern CamOverrideSlots g_cam_l16_override_slots[];

/* Finds a free camera override slot, fills it with starting values and returns it, or returns 0 if all are used. */
CamOverrideSlots *cam_alloc_override_slot(int kind)
{
    CamOverrideSlots *slot = g_cam_l16_override_slots;
    int i;

    for (i = 0; i < 32; i++) {
        if (slot->unk_01D == 0) {
            slot->unk_000 = -1.0f;
            slot->unk_004 = -1.0f;
            slot->unk_008 = -1.0f;
            slot->unk_00C = -1.0f;
            slot->unk_010 = -1.0f;
            slot->unk_014 = -1.0f;
            slot->unk_01C = kind;
            slot->unk_034 = 6;
            slot->unk_032 = 120;
            slot->unk_01D = 1;
            slot->unk_038 = -1;
            slot->unk_018 = 0;
            slot->unk_019 = 0;
            slot->unk_01A = 0;
            slot->unk_01E = 0;
            slot->unk_01F = 0;
            slot->unk_03C = 0;
            slot->unk_030 = 0;
            return slot;
        }
        slot++;
    }
    return 0;
}
