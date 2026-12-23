#include "include_asm.h"
#include "names.h"

typedef unsigned char u8;
typedef int s32;
typedef struct {
    u8 field00[0x218]; signed short field218; u8 field21A[0x12e];
    signed short field348; u8 field34A[4]; signed short field34E;
    u8 field350[0x1147]; u8 field1497; u8 field1498[2]; u8 field149A;
    u8 field149B[0xdf9]; s32 field2294;
} NativeModeResident;
extern NativeModeResident g_hero_movement_mode_fields;
extern s32 g_hero_locked_flag __attribute__((sda));
extern volatile u8 g_status_flag_b[4] __attribute__((sda));
extern s32 D_L00_001A8FF4_1 __attribute__((sda));
extern u8 g_hero_state_block[];

/* resident mode predicate: returns 0, 1 or 2 from the resident state words */
s32 hero_get_movement_mode_pal(void) {
    s32 result = g_hero_movement_mode_fields.field348;
    if (g_hero_locked_flag != 0 && D_L00_001A8FF4_1 == 0) result = 2;
    if (D_L00_001A8FF4_1 != 0 || g_hero_movement_mode_fields.field2294 == 59 ||
        (g_hero_movement_mode_fields.field2294 == 110 && g_hero_movement_mode_fields.field149A == 0) ||
        g_hero_movement_mode_fields.field2294 == 109 || g_hero_movement_mode_fields.field218 != 0 ||
        (g_hero_movement_mode_fields.field1497 != 0 && g_status_flag_b[3] != 0 &&
         g_hero_movement_mode_fields.field2294 == 0 && g_hero_movement_mode_fields.field34E < 3)) result = 1;
    if (result == 1 && g_hero_movement_mode_fields.field149A != 0) result = 0;
    return result;
}


