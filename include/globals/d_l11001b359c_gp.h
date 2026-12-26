#ifndef GLOBALS_D_L11001B359C_GP_H
#define GLOBALS_D_L11001B359C_GP_H
#include "common.h"

/* One entry of D_L11_001B359C_GP. */
typedef struct DL11001b359cGp {
    /* 0x000 */ u8 pad_000[0x10];
    /* 0x010 */ f32 position[4];
    /* 0x020 */ u8 pad_020[0x11];
    /* 0x031 */ u8 enabled;
    /* 0x032 */ u16 mask;
    /* 0x034 */ u16 flags;
    /* 0x036 */ u8 rest[202];
} DL11001b359cGp;

#endif
