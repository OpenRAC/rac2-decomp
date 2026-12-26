#ifndef GLOBALS_LANCER_HELD_RUMBLE_WAVES_H
#define GLOBALS_LANCER_HELD_RUMBLE_WAVES_H
#include "common.h"

/* One entry of g_lancer_held_rumble_waves, g_lancer_shot_rumble_waves: wave list passed only to actuator_play_waves, by lancer_update for its other class, kept until the button is let go (actuator_end_looping_waves) (was g_lancer_sound_records_b). */
typedef struct LancerHeldRumbleWaves {
    /* 0x000 */ u8 unk_000;
    /* 0x001 */ u8 unk_001;
    /* 0x002 */ u8 unk_002;
    /* 0x003 */ u8 unk_003;
    /* 0x004 */ u16 unk_004;
    /* 0x006 */ u16 unk_006;
    /* 0x008 */ u16 unk_008;
    /* 0x00A */ u16 unk_00A;
    /* 0x00C */ u16 unk_00C;
    /* 0x00E */ u8 unk_00E;
    /* 0x00F */ u8 unk_00F;
} LancerHeldRumbleWaves;

#endif
