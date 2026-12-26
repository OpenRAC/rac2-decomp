#ifndef GLOBALS_FIREFLY_RADIUS_RECORD_H
#define GLOBALS_FIREFLY_RADIUS_RECORD_H
#include "common.h"

/* One entry of g_firefly_radius_record: record init. */
typedef struct FireflyRadiusRecord {
    /* 0x000 */ u8 pad_000[0x2C];
    /* 0x02C */ f32 radius;
} FireflyRadiusRecord;

#endif
