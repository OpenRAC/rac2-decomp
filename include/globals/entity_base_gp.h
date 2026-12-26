#ifndef GLOBALS_ENTITY_BASE_GP_H
#define GLOBALS_ENTITY_BASE_GP_H
#include "common.h"

/* One entry of entity_base_gp. */
typedef struct EntityBaseGp {
    /* 0x000 */ u8 pad_000[0x20];
    /* 0x020 */ u8 state;
    /* 0x021 */ u8 rest[223];
} EntityBaseGp;

#endif
