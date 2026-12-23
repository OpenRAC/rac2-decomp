#include "common.h"

/* Built with -g (config/cflags.txt): the line boundary before the ratio
   division supplies retail's two padding nops in front of its div.s. */

extern int FloatToInt(float);
extern float IntToFloat(int);
extern u8 *CreateMoby(int);
extern void func_002A0F48(u8 *);
extern void moby_transform_joint_to_world(int, int, void *);
extern void moby_mark_spawned(void *);
extern void vec_random_direction(void *, float, float);
extern int math_random_int_below(int);
extern int path_build_route_nodes(u8 *, int, u8 *, int);
extern void moby_set_state(u8 *, int, int);

/* Sixteen floats copied as a block with unaligned doubleword moves. */
typedef struct { float value[16]; } __attribute__((packed)) InitValues;
extern InitValues g_extermibot_part_init_values;

#define W(p, o) (*(int *)((p) + (o)))
#define H(p, o) (*(short *)((p) + (o)))
#define U(p, o) (*(unsigned short *)((p) + (o)))
#define F(p, o) (*(float *)((p) + (o)))
#define CHILD(o) (*(u8 **)(s + (o)))

/* Sets up an Extermibot when it is created: it fills in the robot's health and speeds, then spawns its torso and arm parts and attaches them. If a part cannot be created, the robot is removed. */
void extermibot_init_parts(u8 *moby) {
    float pos[4] __attribute__((aligned(16)));
    InitValues values;
    u8 *s = *(u8 **)(moby + 0x68);
    int i;

    s[0x48] = FloatToInt(15);
    s[0x4A] = FloatToInt(16);
    s[0x60] = 13;
    W(s, 0x98) = 2;
    F(s, 0x84) = F(s, 0x80) = 1.5f;
    F(s, 0xA8) = 0.1f;
    F(s, 0xAC) = 0.33f;
    W(s, 0xCC) = W(s, 0x798);
    F(s, 0x8C) = 0.4f;
    if (!H(s, 0x24)) {
        F(s, 0x20) = 16;
        H(s, 0x24) = 16;
    }
    s[0x28] = 3;
    F(s, 0x30) = 1;
    s[0x2E] = 1;
    F(s, 0x104) = 0.4f;
    F(s, 0x100) = 1.25f;
    F(s, 0x12C) = 0.0027777778f;
    F(s, 0x10C) = F(s, 0x108) = 0.375f;
    F(s, 0x110) = 1.5707965f;
    if (W(s, 0x798) != -1) W(s, 0x13C) = W(s, 0x798);

    CHILD(0x7C0) = CreateMoby(MOBY_CLASS_EXTERMIBOT_TORSO);
    if (CHILD(0x7C0) == 0) goto fail;
    CHILD(0x7C0)[0x30] = moby[0x30];
    U(CHILD(0x7C0), 0x32) = U(moby, 0x32);
    *(u64 *)(CHILD(0x7C0) + 0x38) = *(u64 *)(moby + 0x38);
    func_002A0F48(CHILD(0x7C0));
    W(CHILD(0x7C0), 0x98) = 0;
    moby_transform_joint_to_world((int)moby, 0, pos);
    qcopy_nc(CHILD(0x7C0) + 0x10, pos);
    qcopy_nc(CHILD(0x7C0) + 0xF0, moby + 0xF0);
    values = g_extermibot_part_init_values;
    {
        float *next_value;
        i = 0;
        next_value = values.value;
        for (; i < 15; i++) {
            float max_health = IntToFloat(H(s, 0x24));
            float value = *next_value++;
            float ratio = value / max_health;
            *((u8 *)*(int *)(CHILD(0x7C0) + 0x68) + i + 0x20) = FloatToInt(ratio * 255.0f);
        }
    }

    if (H(s, 0x7FC)) CHILD(0x7C8) = CreateMoby(0xF0D /* moby class 3853 */);
    else CHILD(0x7C8) = CreateMoby(0xF0E /* moby class 3854 */);
    if (CHILD(0x7C8) == 0) goto fail;
    CHILD(0x7C8)[0x30] = moby[0x30];
    U(CHILD(0x7C8), 0x32) = U(moby, 0x32);
    *(u64 *)(CHILD(0x7C8) + 0x38) = *(u64 *)(moby + 0x38);
    func_002A0F48(CHILD(0x7C8));
    W(CHILD(0x7C8), 0x98) = 0;

    /* Random starting angles, turn rates and sizes for the two lightning arcs of the beam. */
    if (!H(s, 0x7FC)) {
        int j;
        u8 *amplitudes_b, *amplitudes_a, *angle_speeds_b, *angle_speeds_a, *angles_b, *angles_a;

        amplitudes_b = s + 0x6A0;
        amplitudes_a = s + 0x690;
        angle_speeds_b = s + 0x680;
        angle_speeds_a = s + 0x670;
        angles_b = s + 0x660;
        angles_a = s + 0x650;
        for (j = 1; j >= 0; j--) {
            vec_random_direction(angles_a, -3.1415927f, 3.1415927f); angles_a += 0xA0;
            vec_random_direction(angles_b, -3.1415927f, 3.1415927f); angles_b += 0xA0;
            vec_random_direction(angle_speeds_a, 0.2327106f, 0.290888249874115f); angle_speeds_a += 0xA0;
            vec_random_direction(angle_speeds_b, 0.2327106f, 0.290888249874115f); angle_speeds_b += 0xA0;
            vec_random_direction(amplitudes_a, 1, 1.7f); amplitudes_a += 0xA0;
            vec_random_direction(amplitudes_b, 1, 1.7f); amplitudes_b += 0xA0;
        }
    }
    goto spawned;

fail:
    /* One release path for both failed spawns. */
    moby_mark_spawned(moby);
    return;

spawned:
    if (!math_random_int_below(2)) {
        U(moby, 0x34) |= 0x8000;
        U(CHILD(0x7C0), 0x34) |= 0x8000;
    }
    if (W(s, 0x7D4) != -1)
        W(s, 0x780) = path_build_route_nodes(moby, W(s, 0x7D4), s + 0x210, 0x20);
    if (H(s, 0x7FC)) H(s, 0x804) = math_random_int_below(150);
    U(s, 0x7F6) = U(s, 0x7F4);
    if (H(s, 0x7F8)) {
        moby_set_state(moby, 1, 0);
        W(moby, 0x98) = 0;
        U(moby, 0x34) = (U(moby, 0x34) & 0xEFFF) | 0x43;
        if (CHILD(0x7C0)) {
            U(CHILD(0x7C0), 0x34) |= 0x41;
            U(CHILD(0x7C0), 0x34) &= 0xEFFF;
            W(CHILD(0x7C0), 0x98) = 0;
            U(CHILD(0x7C0), 0x34) |= 2;
        }
        if (CHILD(0x7C4)) {
            U(CHILD(0x7C4), 0x34) |= 0x41;
            U(CHILD(0x7C4), 0x34) &= 0xEFFF;
            W(CHILD(0x7C4), 0x98) = 0;
            U(CHILD(0x7C4), 0x34) |= 2;
        }
        if (CHILD(0x7C8)) {
            U(CHILD(0x7C8), 0x34) |= 0x41;
            U(CHILD(0x7C8), 0x34) &= 0xEFFF;
            W(CHILD(0x7C8), 0x98) = 0;
            U(CHILD(0x7C8), 0x34) |= 2;
        }
        F(s, 0x7E8) = 1;
    } else {
        moby_set_state(moby, 4, 1);
        F(s, 0x7E8) = 1.5f;
    }
    F(moby, 0x2C) = F(*(u8 **)(moby + 0x24), 0x24) * F(s, 0x7E8);
    if (CHILD(0x7C0))
        F(CHILD(0x7C0), 0x2C) = F(*(u8 **)(CHILD(0x7C0) + 0x24), 0x24) * F(s, 0x7E8);
    if (CHILD(0x7C8))
        F(CHILD(0x7C8), 0x2C) = F(*(u8 **)(CHILD(0x7C8) + 0x24), 0x24) * F(s, 0x7E8);
    if (CHILD(0x7C4))
        F(CHILD(0x7C4), 0x2C) = F(*(u8 **)(CHILD(0x7C4) + 0x24), 0x24) * F(s, 0x7E8);
}
