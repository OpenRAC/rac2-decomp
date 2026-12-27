#ifndef PVARS_FLASH4364_H
#define PVARS_FLASH4364_H

#include "common.h"

/*
 * Class 4364.
 * Its update: hit_flash_update_l12.
 */
typedef struct Flash4364Vars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
} Flash4364Vars;

typedef char Flash4364VarsSizeCheck[(sizeof(Flash4364Vars) == 0x10) ? 1 : -1];

#endif /* PVARS_FLASH4364_H */
