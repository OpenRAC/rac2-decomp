#ifndef GLOBALS_WATER_SPLASH_TABLE_H
#define GLOBALS_WATER_SPLASH_TABLE_H
#include "common.h"

/* The record of g_water_splash_table: count and entries. */
typedef struct WaterSplashTable {
    /* 0x000 */ u8 pad_000[0x400];
    /* 0x400 */ u32 count;
} WaterSplashTable;

#endif
