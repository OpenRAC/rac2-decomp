typedef signed short s16;
typedef float f32;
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



#ifndef RAC2_T_FAMILYC94396F4VECTOR_FC94396F4
#define RAC2_T_FAMILYC94396F4VECTOR_FC94396F4
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} HeroVector3;
#endif

#ifndef RAC2_T_FAMILYC94396F4STATE_FC94396F4
#define RAC2_T_FAMILYC94396F4STATE_FC94396F4
typedef struct {
    u8 reserved0[846];
    s16 gate;
    u8 reserved1[8004];
    s32 state;
    u8 reserved2[43];
    u8 mode;
} HeroModeTransformFields;
#endif

extern HeroModeTransformFields g_hero_mode_transform_fields;

extern u8 g_hero_state_block[];

extern void func_00282F20_6(u8 *buffer, u8 *table, f32 parameter);

extern void cam_set_view_space_vector_length(u8 *buffer, HeroVector3 *source, f32 zero);

extern void cam_set_view_space_height(HeroVector3 *destination,
                    HeroVector3 *source, f32 zero);

extern void func_00282CC0_16(HeroVector3 *destination,
                    HeroVector3 *source, u8 *buffer);

extern float func_00283180_1(float v);

extern float func_00283198_1(float v);

extern void func_002830C0_2(void *p, void *q, char *data);

extern void func_00282CC0_2(void *p, void *q, char *data);

extern char g_hero_state_aim_view[];

/* Measured partial layouts; original type and game roles are unknown. */

/* resident mode predicate: returns 0, 1 or 2 from the resident state words */
s32 hero_get_movement_mode(void) {
    s32 result = g_hero_movement_mode_fields.field348;
    if (g_hero_locked_flag != 0 && D_L00_001A8FF4_1 == 0) result = 2;
    if (D_L00_001A8FF4_1 != 0 || g_hero_movement_mode_fields.field2294 == 59 ||
        (g_hero_movement_mode_fields.field2294 == 110 && g_hero_movement_mode_fields.field149A == 0) ||
        g_hero_movement_mode_fields.field2294 == 109 || g_hero_movement_mode_fields.field218 != 0 ||
        (g_hero_movement_mode_fields.field1497 != 0 && g_status_flag_b[3] != 0 &&
         g_hero_movement_mode_fields.field2294 == 0 && g_hero_movement_mode_fields.field34E < 4)) result = 1;
    if (result == 1 && g_hero_movement_mode_fields.field149A != 0) result = 0;
    return result;
}

/* Dispatches a shared mode to update the destination Z component or compose two temporary transforms through the measured helper sequence. */
void hero_apply_mode_transform(HeroVector3 *destination,
                                      HeroVector3 *source,
                                      f32 parameter)
{
    u8 first[16];
    u8 second[16];

    switch (g_hero_mode_transform_fields.mode) {
    case 0:
        destination->z = source->z - parameter;
        return;
    case 1:
        func_00282F20_6(first, (u8 *)&g_hero_mode_transform_fields + 672, -parameter);
        cam_set_view_space_vector_length(second, source, 0.0f);
        cam_set_view_space_height(destination, destination, 0.0f);
        func_00282CC0_16(destination, destination, second);
        func_00282CC0_16(destination, destination, first);
        return;
    case 2:
        if (g_hero_mode_transform_fields.state == 58 && g_hero_mode_transform_fields.gate == 0) {
            func_00282F20_6(first, (u8 *)&g_hero_mode_transform_fields + 672, -parameter);
        } else {
            func_00282F20_6(first, g_hero_state_block, parameter);
        }
        cam_set_view_space_vector_length(second, source, 0.0f);
        cam_set_view_space_height(destination, destination, 0.0f);
        func_00282CC0_16(destination, destination, second);
        func_00282CC0_16(destination, destination, first);
        return;
    default:
        return;
    }
}

/* Fills a three-float record from two helper results scaled by a factor and a third float argument, then runs a setup routine on the record with a bound data root and, when the flag argument is non-zero, a second routine with that root plus 128. */
void hero_build_relative_offset(float *p, int flag, float scale, float value, float height)
{
    p[0] = func_00283180_1(value) * scale;
    p[1] = func_00283198_1(value) * scale;
    p[2] = height;
    func_002830C0_2(p, p, g_hero_state_aim_view);
    if (flag != 0)
        func_00282CC0_2(p, p, g_hero_state_aim_view + 128);
}

extern void func_2EE0D0(void *dst);

extern void func_2EE5D8(void *p, void *q, char *data);

extern void func_2EE108(void *p, void *q, char *data);

/* Runs the record setup on the three-float destination, fills it from the three float arguments, then binds it to the resident root and, when the flag argument is non-zero, to that root plus 128. */
void hero_build_relative_point(float *p, int flag, float x, float y, float z)
{
    func_2EE0D0(p);
    p[0] = x;
    p[1] = y;
    p[2] = z;
    func_2EE5D8(p, p, g_hero_state_aim_view);
    if (flag != 0)
        func_2EE108(p, p, g_hero_state_aim_view + 128);
}

/* Applies the shared destination/source transform with the opposite amount. */
void hero_apply_mode_transform_reversed(HeroVector3 *destination,
                      HeroVector3 *source,
                      f32 amount) {
    hero_apply_mode_transform(destination, source, -amount);
}
