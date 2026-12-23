#include "include_asm.h"
#include "names.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern u8 *cam_alloc_override_slot(s32 a0);
extern f32 mat_fast_helper_a(f32 a, f32 b);
extern f32 FastAddRotations(f32 a, f32 b);
extern f32 fast_subtract_rotations(f32 a, f32 b);
extern f32 math_approach_target_with_direction_mode(void *a0, void *a1, f32 a3, f32 a4, f32 a5, f32 a6, void *a2);

/* The level's own two floats. */
extern f32 g_endako_boss_view_angle_x __attribute__((sda));
extern f32 g_endako_boss_view_angle_y __attribute__((sda));

/* The boot's block and its pointer word. */
typedef struct { u8 pad[0x80]; f32 x, y; } Hero;
extern Hero g_hero_state;
extern u8 *g_endako_boss_state_ptr __attribute__((nosda));

/* Eases a view angle toward the boss relative to the hero while the boss is awake. */
void endako_boss_ease_view_angle(u8 *moby) {
    u8 *vars;
    u8 *camera_override;
    u8 *s0;
    f32 angle;
    f32 f12;
    f32 f13;
    f32 f14;
    f32 f15;
    f32 hero_to_boss_angle;
    f32 angle_offset;

    vars = *(u8 **)(moby + 0x68);
    if (moby[0x95] < 2)
        return;
    if (*(u8 **)(vars + 0x2C8) == 0)
        *(u8 **)(vars + 0x2C8) = cam_alloc_override_slot(5);
    camera_override = *(u8 **)(vars + 0x2C8);
    { f32 x = g_endako_boss_view_angle_x; f32 y = g_endako_boss_view_angle_y;
    *(f32 *)camera_override = x;
    *(f32 *)(*(u8 **)(vars + 0x2C8) + 4) = y; }

    f12 = *(f32 *)(moby + 0x10) - g_hero_state.x;
    f13 = *(f32 *)(moby + 0x14) - g_hero_state.y;
    s0 = *(u8 **)(g_endako_boss_state_ptr + 0x70);
    hero_to_boss_angle = mat_fast_helper_a(f12, f13);
    /* The base moves on between the two reads: combine cannot then fold the
     * second read's address, so retail's addiu and based load remain. */
    { f32 *rot = (f32 *)(s0 + 0x160);
    f12 = rot[0];
    s0 += 0x1C0;
    f13 = rot[1]; }
    angle = mat_fast_helper_a(f12, f13);

    f13 = 3.14159274f;
    angle = FastAddRotations(angle, f13);
    angle = fast_subtract_rotations(hero_to_boss_angle, angle);

    f13 = 0.0034906589426100254f;
    f14 = f13;
    f15 = 0.20943954586982727f;
    angle_offset = angle;
    f12 = 0.0f;
    math_approach_target_with_direction_mode(&angle_offset, vars + 0xCC, f12, f13, f14, f15, 0);

    *(f32 *)(s0 + 0x1C) = 1.0f;
    *(f32 *)(s0 + 0x14) = -*(f32 *)(vars + 0xCC);
}
