#include "common.h"

typedef int TI128 __attribute__((mode(TI)));

/* number of live effects of this kind, and the five slots they occupy */
extern float g_active_slot_effect_count __attribute__((sda));
extern s32 g_slot_effect_in_use[5] MACRO_ADDR;
extern u8 g_hero_l23_state_block[];

extern void *CreateMoby(s32);
extern float math_random_signed_float_range(float, float);
extern s32 math_fast_helper_a(void *, float);
extern float fast_vec_dist(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float FastVecDot(void *, void *);
extern float math_fast_angle_helper(float);
extern void part_spawn_fire_explosion(void *);

/* spawns object 0x11DF at pos with parent's orientation, when one of the five slots is free:
   fills its vars from the arguments and, if it is in view, grades it against the reference
   point at D_L23_001BA500 + 0x140 */
/* Creates an effect object in one of five free slots, if any is free. It also shakes the
   camera when the hero is close. */
void *slot_effect_create(u8 *pos, u8 *parent, s32 shake_camera, float scale, s32 a3, s32 a4, s32 a5,
                        s32 a6, s32 a7, s32 aim_check, s32 a9, s32 a10, s32 a11, s32 a12) {
    TI128 sphere;
    TI128 from_hero;
    s32 i;
    u8 *moby;
    u8 *pvars;
    float angle;

    if (g_active_slot_effect_count == -1.0f) {
        for (i = 0; i < 5; i++) {
            g_slot_effect_in_use[i] = 0;
        }
        g_active_slot_effect_count = 0.0f;
    }
    if (g_active_slot_effect_count >= 5.0f) {
        return 0;
    }
    for (i = 0; i < 5; i++) {
        if (g_slot_effect_in_use[i] == 0) {
            break;
        }
    }
    g_active_slot_effect_count += 1.0f;
    g_slot_effect_in_use[i] = 1;
    moby = CreateMoby(0x11DF /* moby class 4575 */);
    if (moby != 0) {
        pvars = *(u8 **)(moby + 0x68);
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x20] = 0;
        *(s32 *)(pvars + 0x3C) = i;
        qcopy(moby + 0x10, pos);
        *(float *)(moby + 0x1C) = 1.0f;
        qcopy(moby + 0xC0, parent + 0xC0);
        qcopy(moby + 0xD0, parent + 0xD0);
        qcopy(moby + 0xE0, parent + 0xE0);
        *(float *)(moby + 0xCC) = *(float *)(moby + 0xDC) = *(float *)(moby + 0xEC) = 0.0f;
        *(s32 *)(pvars + 0x20) = a3;
        *(s32 *)(pvars + 0x24) = a4;
        *(s32 *)(pvars + 0x28) = a5;
        *(s32 *)(pvars + 0x2C) = a6;
        *(float *)(pvars + 0x14) = scale;
        *(s32 *)(pvars + 0x30) = a7;
        *(s32 *)(pvars + 0x34) = a9;
        *(s32 *)(pvars + 0x48) = a12;
        *(s16 *)pvars = 0x3C;
        *(s16 *)(pvars + 2) = 0x3C;
        *(float *)(pvars + 8) = scale + scale;
        *(float *)(pvars + 0xC) = scale * 4.0f;
        *(s32 *)(pvars + 0x1C) = a10;
        *(s32 *)(pvars + 0x38) = a11;
        *(s32 *)(pvars + 0x18) = aim_check;
        *(float *)(pvars + 0x44) = math_random_signed_float_range(65.0f, 80.0f);
        qcopy(&sphere, moby + 0x10);
        ((float *)&sphere)[3] = scale * 3.0f;
        if (math_fast_helper_a(&sphere, 128.0f) == 1) {
            *(s16 *)(pvars + 4) = 0x19;
            *(float *)(pvars + 0x10) = 0.04f;
            if (fast_vec_dist(pos, g_hero_l23_state_block + 0x140) < 48.0f && shake_camera != 0) {
                u8 *hero_block = g_hero_l23_state_block;
                *(s32 *)(hero_block + 0x16C) = 0;
                *(s32 *)(hero_block + 0x168) = 0x28;
                *(float *)(hero_block + 0x160) = 0.075f;
            }
            if (*(s32 *)(pvars + 0x18) != 0) {
                FastVecSub(&from_hero, moby + 0x10, g_hero_l23_state_block + 0x140);
                vec_scale_to_length(&from_hero, &from_hero, 1.0f);
                angle = math_fast_angle_helper(FastVecDot(&from_hero, g_hero_l23_state_block + 0x370));
                if (1.5707964f - angle < 0.45378566f) {
                    *(s32 *)(pvars + 0x18) = 1;
                } else {
                    *(s32 *)(pvars + 0x18) = 0;
                }
            }
        } else {
            *(s16 *)(pvars + 4) = 0;
            *(s32 *)(pvars + 0x18) = 0;
        }
        part_spawn_fire_explosion(moby);
    }
    return moby;
}
