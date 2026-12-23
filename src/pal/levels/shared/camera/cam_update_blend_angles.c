/* func_PAL_L00_002AB0C0, the PAL copy of func_L00_002AB1D8: the same C, where 0.05f becomes
   0.072000004f; 0.3f becomes 0.43200004f. */
#include "include_asm.h"
#include "names.h"

typedef unsigned char u8;

#ifndef RAC2_T_RESIDENTSTATE_FD160FB9C
typedef struct {
    u8 pad000[0x1b8];
    int f1B8;
    u8 pad1bc[0x222 - 0x1bc];
    short s222;
    u8 pad224[0xc2c - 0x224];
    int fC2C;
    u8 padc30[0x149d - 0xc30];
    u8 b149D;
    u8 pad149e[0x2290 - 0x149e];
    u8 *p2290;
    int f2294;
    u8 pad2298[0x22b8 - 0x2298];
    u8 b22B8;
    u8 pad22b9[0x22bb - 0x22b9];
    u8 b22BB;
    u8 pad22bc[0x22bf - 0x22bc];
    u8 b22BF;
    u8 pad22c0[0x24ec - 0x22c0];
    short s24EC;
} ResidentState;
#endif

extern ResidentState g_hero_state_fields;

extern float fast_vec_dist(void *source, void *table);

extern int moby_is_in_special_class_range(void *object);

extern int hero_slot_item_id(int index);

extern void *g_hit_l00_result;

#ifndef RAC2_T_HEROBLOCK_2AB1D8
typedef struct {
    u8 pad000[0x1e4];
    float f1E4;
} HeroBlock;
#endif

extern HeroBlock g_hero_position;

extern short D_L00_001BF220_2[];

#ifndef RAC2_T_FLOATBLOCK_2AB1D8
typedef struct {
    u8 pad000[0x5e0];
    float f5E0;
    float f5E4;
    u8 pad5e8[0x624 - 0x5e8];
    float f624;
    float f628;
    u8 pad62c[0x690 - 0x62c];
    float f690;
    float f694;
    u8 pad698[0x6d4 - 0x698];
    float f6D4;
    float f6D8;
} FloatBlock;
#endif

extern FloatBlock D_L00_0025BE10_1;

extern int hero_test_reach_blend(float *out, float scale, float amount);
/* Blends the camera angle pair toward the hero's reach and writes the clamped angles into the level's float block (PAL: 50 Hz timings). */
void cam_update_blend_angles_pal(void)
{
    float distance;
    float reach_gap, pitch_angle, yaw_angle, reach_scale;
    int item_id;

    g_hero_state_fields.s24EC = 0;

    if (g_hero_state_fields.b22BB == 0)
        return;

    if (g_hero_state_fields.s222 != 0)
        return;

    if (g_hero_state_fields.b22BF != 0)
        return;

    if (hero_test_reach_blend(0, g_hero_state_fields.b22B8 != 0 ? 0.7f : 0.57f, 1.3f) == 0)
        return;

    if (g_hero_state_fields.b22B8 != 0 && g_hit_l00_result != 0) {
        if (moby_is_in_special_class_range(g_hit_l00_result) != 0)
            return;
    }

    D_L00_0025BE10_1.f6D4 = 0.072000004f;
    D_L00_0025BE10_1.f6D8 = 0.43200004f;

    distance = fast_vec_dist(&g_hero_position, D_L00_001BF220_2);
    reach_gap = 1.3f - (distance - g_hero_position.f1E4);
    reach_scale = reach_gap * 0.9615385f;
    pitch_angle = reach_scale * (-70.0f * 0.017453294f);
    if (-30.0f * 0.017453294f < pitch_angle)
        pitch_angle = -30.0f * 0.017453294f;
    if (pitch_angle < (-70.0f * 0.017453294f))
        pitch_angle = -70.0f * 0.017453294f;

    yaw_angle = 0.0f;
    item_id = hero_slot_item_id(0);
    if (item_id == 27 || item_id == 44) {
        float max_yaw = 40.0f * 0.017453294f;

        yaw_angle = reach_scale * max_yaw;
        if (max_yaw < yaw_angle)
            yaw_angle = max_yaw;
    }

    D_L00_0025BE10_1.f694 = pitch_angle;
    D_L00_0025BE10_1.f690 = yaw_angle;

    if (g_hero_state_fields.b22BB == 2) {
        D_L00_0025BE10_1.f624 = D_L00_0025BE10_1.f6D4;
        D_L00_0025BE10_1.f628 = D_L00_0025BE10_1.f6D8;
        D_L00_0025BE10_1.f5E4 = pitch_angle;
        D_L00_0025BE10_1.f5E0 = yaw_angle;
    }

    g_hero_state_fields.s24EC = 1;
}
