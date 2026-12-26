#ifndef GLOBALS_CONTROLLER_LEVEL_STATE_H
#define GLOBALS_CONTROLLER_LEVEL_STATE_H
#include "common.h"
#include "structs/vector.h"

/* The record of g_controller_level_state, g_level_work_area: collected byUid active. */
typedef struct ControllerLevelState {
    /* 0x000 */ s32 active;
    /* 0x004 */ u8 pad_004[0xC];
    /* 0x010 */ VecQuad position;
    /* 0x020 */ VecQuad rotation;
    /* 0x030 */ s32 unk_030;
    /* 0x034 */ s32 unk_034;
    /* 0x038 */ s32 unk_038;
    /* 0x03C */ u8 field3_c;
    /* 0x03D */ u8 field3_d;
    /* 0x03E */ u8 field3_e;
    /* 0x03F */ u8 field3_f;
    /* 0x040 */ u8 unk_040;
    /* 0x041 */ u8 unk_041;
    /* 0x042 */ u8 pad_042[0x2];
    /* 0x044 */ f32 unk_044;
    /* 0x048 */ f32 unk_048;
    /* 0x04C */ f32 field4_c;
    /* 0x050 */ f32 unk_050;
    /* 0x054 */ s32 unk_054;
    /* 0x058 */ s32 unk_058;
    /* 0x05C */ s32 field5_c;
    /* 0x060 */ u8 pad_060[0x404];
    /* 0x464 */ u8 by_uid[1];
    /* 0x465 */ u8 pad_465[0x7FF];
    /* 0xC64 */ u16 unk_C64;
    /* 0xC66 */ u16 unk_C66;
    /* 0xC68 */ s32 unk_C68;
} ControllerLevelState;

#endif
