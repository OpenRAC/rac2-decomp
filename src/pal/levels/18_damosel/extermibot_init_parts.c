#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern int FloatToInt(float);
extern float IntToFloat(int);
extern void func_002A0F48(u8 *);
extern void DeleteMoby(void *);
extern void vec_random_direction(void *, float, float);
extern int math_random_int_below(int);
extern int path_build_route_nodes(u8 *, int, u8 *, int);
extern void moby_set_state(u8 *, int, int);
typedef struct { float value[16]; } __attribute__((packed)) InitValues;
extern InitValues g_extermibot_part_init_values;

/* Sets up an Extermibot when it is created: it fills in the robot's health and speeds, then spawns its torso and arm parts and attaches them. If a part cannot be created, the robot is removed. (PAL: 50 Hz timings) */
void extermibot_init_parts_pal(Moby *moby) {
    float pos[4] __attribute__((aligned(16)));
    InitValues values;
    u8 *s = moby->pvars;
    int i;

    s[0x48] = FloatToInt(15);
    s[0x4A] = FloatToInt(16);
    s[0x60] = 13;
    *(int *)(s + 0x98) = 2;
    *(float *)(s + 0x84) = *(float *)(s + 0x80) = 1.5f;
    *(float *)(s + 0xA8) = 0.1f;
    *(float *)(s + 0xAC) = 0.33f;
    *(int *)(s + 0xCC) = *(int *)(s + 0x798);
    *(float *)(s + 0x8C) = 0.4f;
    if (!*(short *)(s + 0x24)) {
        *(float *)(s + 0x20) = 16;
        *(short *)(s + 0x24) = 16;
    }
    s[0x28] = 3;
    *(float *)(s + 0x30) = 1;
    s[0x2E] = 1;
    *(float *)(s + 0x104) = 0.4f;
    *(float *)(s + 0x100) = 1.25f;
    *(float *)(s + 0x12C) = 0.004f;
    *(float *)(s + 0x10C) = *(float *)(s + 0x108) = 0.375f;
    *(float *)(s + 0x110) = 1.5707965f;
    if (*(int *)(s + 0x798) != -1) *(int *)(s + 0x13C) = *(int *)(s + 0x798);

    *(u8 **)(s + 0x7C0) = CreateMoby(MOBY_CLASS_EXTERMIBOT_TORSO);
    if (*(u8 **)(s + 0x7C0) == 0) goto fail;
    (*(u8 **)(s + 0x7C0))[0x30] = moby->update_dist;
    *(unsigned short *)(*(u8 **)(s + 0x7C0) + 0x32) = (unsigned short)moby->draw_dist;
    *(u64 *)(*(u8 **)(s + 0x7C0) + 0x38) = moby->light;
    func_002A0F48(*(u8 **)(s + 0x7C0));
    *(int *)(*(u8 **)(s + 0x7C0) + 0x98) = 0;
    moby_transform_joint_to_world((int)moby, 0, pos);
    qcopy_nc(*(u8 **)(s + 0x7C0) + 0x10, pos);
    qcopy_nc(*(u8 **)(s + 0x7C0) + 0xF0, moby->rot);
    values = g_extermibot_part_init_values;
    {
        float *v;
        i = 0;
        v = values.value;
        for (; i < 15; i++) {
            float divisor = IntToFloat(*(short *)(s + 0x24));
            float n = *v++;
            float ratio = n / divisor;
            *((u8 *)*(int *)(*(u8 **)(s + 0x7C0) + 0x68) + i + 0x20) = FloatToInt(ratio * 255.0f);
        }
    }

    if (*(short *)(s + 0x7FC)) *(u8 **)(s + 0x7C8) = CreateMoby(0xF0D);
    else *(u8 **)(s + 0x7C8) = CreateMoby(0xF0E);
    if (*(u8 **)(s + 0x7C8) == 0) goto fail;
    (*(u8 **)(s + 0x7C8))[0x30] = moby->update_dist;
    *(unsigned short *)(*(u8 **)(s + 0x7C8) + 0x32) = (unsigned short)moby->draw_dist;
    *(u64 *)(*(u8 **)(s + 0x7C8) + 0x38) = moby->light;
    func_002A0F48(*(u8 **)(s + 0x7C8));
    *(int *)(*(u8 **)(s + 0x7C8) + 0x98) = 0;

    if (!*(short *)(s + 0x7FC)) {
        int j;
        u8 *p6, *p5, *p4, *p3, *p2, *p1;

        p6 = s + 0x6A0;
        p5 = s + 0x690;
        p4 = s + 0x680;
        p3 = s + 0x670;
        p2 = s + 0x660;
        p1 = s + 0x650;
        for (j = 1; j >= 0; j--) {
            vec_random_direction(p1, -3.1415927f, 3.1415927f); p1 += 0xA0;
            vec_random_direction(p2, -3.1415927f, 3.1415927f); p2 += 0xA0;
            vec_random_direction(p3, 0.2792527f, 0.34906593f); p3 += 0xA0;
            vec_random_direction(p4, 0.2792527f, 0.34906593f); p4 += 0xA0;
            vec_random_direction(p5, 1, 1.7f); p5 += 0xA0;
            vec_random_direction(p6, 1, 1.7f); p6 += 0xA0;
        }
    }
    goto spawned;

fail:
    /* One release path for both failed spawns. */
    DeleteMoby(moby);
    return;

spawned:
    if (!math_random_int_below(2)) {
        moby->flags |= 0x8000;
        *(unsigned short *)(*(u8 **)(s + 0x7C0) + 0x34) |= 0x8000;
    }
    if (*(int *)(s + 0x7D4) != -1)
        *(int *)(s + 0x780) = path_build_route_nodes(moby, *(int *)(s + 0x7D4), s + 0x210, 0x20);
    if (*(short *)(s + 0x7FC)) *(short *)(s + 0x804) = math_random_int_below(150);
    *(unsigned short *)(s + 0x7F6) = *(unsigned short *)(s + 0x7F4);
    if (*(short *)(s + 0x7F8)) {
        moby_set_state(moby, 1, 0);
        moby->collision = 0;
        moby->flags = (moby->flags & 0xEFFF) | 0x43;
        if (*(u8 **)(s + 0x7C0)) {
            *(unsigned short *)(*(u8 **)(s + 0x7C0) + 0x34) |= 0x41;
            *(unsigned short *)(*(u8 **)(s + 0x7C0) + 0x34) &= 0xEFFF;
            *(int *)(*(u8 **)(s + 0x7C0) + 0x98) = 0;
            *(unsigned short *)(*(u8 **)(s + 0x7C0) + 0x34) |= 2;
        }
        if (*(u8 **)(s + 0x7C4)) {
            *(unsigned short *)(*(u8 **)(s + 0x7C4) + 0x34) |= 0x41;
            *(unsigned short *)(*(u8 **)(s + 0x7C4) + 0x34) &= 0xEFFF;
            *(int *)(*(u8 **)(s + 0x7C4) + 0x98) = 0;
            *(unsigned short *)(*(u8 **)(s + 0x7C4) + 0x34) |= 2;
        }
        if (*(u8 **)(s + 0x7C8)) {
            *(unsigned short *)(*(u8 **)(s + 0x7C8) + 0x34) |= 0x41;
            *(unsigned short *)(*(u8 **)(s + 0x7C8) + 0x34) &= 0xEFFF;
            *(int *)(*(u8 **)(s + 0x7C8) + 0x98) = 0;
            *(unsigned short *)(*(u8 **)(s + 0x7C8) + 0x34) |= 2;
        }
        *(float *)(s + 0x7E8) = 1;
    } else {
        moby_set_state(moby, 4, 1);
        *(float *)(s + 0x7E8) = 1.5f;
    }
    moby->scale = *(float *)((u8 *)moby->pclass + 0x24) * *(float *)(s + 0x7E8);
    if (*(u8 **)(s + 0x7C0))
        *(float *)(*(u8 **)(s + 0x7C0) + 0x2C) = *(float *)(*(u8 **)(*(u8 **)(s + 0x7C0) + 0x24) + 0x24) * *(float *)(s + 0x7E8);
    if (*(u8 **)(s + 0x7C8))
        *(float *)(*(u8 **)(s + 0x7C8) + 0x2C) = *(float *)(*(u8 **)(*(u8 **)(s + 0x7C8) + 0x24) + 0x24) * *(float *)(s + 0x7E8);
    if (*(u8 **)(s + 0x7C4))
        *(float *)(*(u8 **)(s + 0x7C4) + 0x2C) = *(float *)(*(u8 **)(*(u8 **)(s + 0x7C4) + 0x24) + 0x24) * *(float *)(s + 0x7E8);
}
