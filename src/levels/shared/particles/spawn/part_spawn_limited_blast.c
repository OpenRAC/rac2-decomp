#include "common.h"

typedef int TI128 __attribute__((mode(TI)));

/* number of live effects of this kind, and the five slots they occupy */
extern float g_limited_blast_count __attribute__((sda));
extern s32 g_blast_slot_used[5] MACRO_ADDR;
extern u8 g_hero_l05_state[];

extern void *CreateMoby(s32);
extern float math_random_signed_float_range(float, float);
extern s32 math_fast_helper_a(void *, float);
extern float fast_vec_dist(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float FastVecDot(void *, void *);
extern float math_fast_angle_helper(float);
extern void part_spawn_fire_explosion(void *);

/* Spawns a blast (moby class 0x1193) at pos with parent's orientation if one of five slots is
   free, stores the particle counts and switches in its pvars and spawns its fire explosion. A
   visible blast within 48 units shakes the camera when shake_camera is set. Returns the moby, or
   zero if all slots are taken or none could be created. */
void *part_spawn_limited_blast(u8 *pos, u8 *parent, s32 shake_camera, float scale, s32 puff_count_a, s32 puff_count_b, s32 puff_count_c,
                        s32 spark_count, s32 trail_count, s32 screen_effect_enabled, s32 shockwave_enabled, s32 screen_flash_enabled, s32 lens_glow_enabled, s32 texture) {
    TI128 sphere;
    TI128 dir;
    s32 i;
    u8 *obj;
    u8 *vars;
    float angle;

    if (g_limited_blast_count == -1.0f) {
        for (i = 0; i < 5; i++) {
            g_blast_slot_used[i] = 0;
        }
        g_limited_blast_count = 0.0f;
    }
    if (g_limited_blast_count >= 5.0f) {
        return 0;
    }
    for (i = 0; i < 5; i++) {
        if (g_blast_slot_used[i] == 0) {
            break;
        }
    }
    g_limited_blast_count += 1.0f;
    g_blast_slot_used[i] = 1;
    obj = CreateMoby(0x1193);
    if (obj != 0) {
        vars = *(u8 **)(obj + 0x68);
        obj[0x30] = 0xFF;
        *(s16 *)(obj + 0x32) = 0xFF;
        obj[0x20] = 0;
        *(s32 *)(vars + 0x3C) = i;
        qcopy(obj + 0x10, pos);
        *(float *)(obj + 0x1C) = 1.0f;
        qcopy(obj + 0xC0, parent + 0xC0);
        qcopy(obj + 0xD0, parent + 0xD0);
        qcopy(obj + 0xE0, parent + 0xE0);
        *(float *)(obj + 0xCC) = *(float *)(obj + 0xDC) = *(float *)(obj + 0xEC) = 0.0f;
        *(s32 *)(vars + 0x20) = puff_count_a;
        *(s32 *)(vars + 0x24) = puff_count_b;
        *(s32 *)(vars + 0x28) = puff_count_c;
        *(s32 *)(vars + 0x2C) = spark_count;
        *(float *)(vars + 0x14) = scale;
        *(s32 *)(vars + 0x30) = trail_count;
        *(s32 *)(vars + 0x34) = shockwave_enabled;
        *(s32 *)(vars + 0x48) = texture;
        *(s16 *)vars = 0x3C;
        *(s16 *)(vars + 2) = 0x3C;
        *(float *)(vars + 8) = scale + scale;
        *(float *)(vars + 0xC) = scale * 4.0f;
        *(s32 *)(vars + 0x1C) = screen_flash_enabled;
        *(s32 *)(vars + 0x38) = lens_glow_enabled;
        *(s32 *)(vars + 0x18) = screen_effect_enabled;
        *(float *)(vars + 0x44) = math_random_signed_float_range(65.0f, 80.0f);
        qcopy(&sphere, obj + 0x10);
        ((float *)&sphere)[3] = scale * 3.0f;
        if (math_fast_helper_a(&sphere, 128.0f) == 1) {
            *(s16 *)(vars + 4) = 0x19;
            *(float *)(vars + 0x10) = 0.04f;
            if (fast_vec_dist(pos, g_hero_l05_state + 0x140) < 48.0f && shake_camera != 0) {
                u8 *ref = g_hero_l05_state;
                *(s32 *)(ref + 0x16C) = 0;
                *(s32 *)(ref + 0x168) = 0x28;
                *(float *)(ref + 0x160) = 0.075f;
            }
            if (*(s32 *)(vars + 0x18) != 0) {
                FastVecSub(&dir, obj + 0x10, g_hero_l05_state + 0x140);
                vec_scale_to_length(&dir, &dir, 1.0f);
                angle = math_fast_angle_helper(FastVecDot(&dir, g_hero_l05_state + 0x370));
                if (1.5707964f - angle < 0.45378566f) {
                    *(s32 *)(vars + 0x18) = 1;
                } else {
                    *(s32 *)(vars + 0x18) = 0;
                }
            }
        } else {
            *(s16 *)(vars + 4) = 0;
            *(s32 *)(vars + 0x18) = 0;
        }
        part_spawn_fire_explosion(obj);
    }
    return obj;
}
