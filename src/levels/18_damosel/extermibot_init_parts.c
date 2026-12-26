#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselExtermibotVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0xA];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x4C];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 pad_88[0x4];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ u8 pad_90[0x8];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0xC];
    /* 0xA8 */ f32 unk_A8;
    /* 0xAC */ f32 unk_AC;
    /* 0xB0 */ u8 pad_B0[0x1C];
    /* 0xCC */ s32 unk_CC;
    /* 0xD0 */ u8 pad_D0[0x30];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ u8 pad_114[0x18];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ u8 pad_130[0xC];
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ u8 pad_140[0x640];
    /* 0x780 */ s32 unk_780;
    /* 0x784 */ u8 pad_784[0x14];
    /* 0x798 */ s32 unk_798;
    /* 0x79C */ u8 pad_79C[0x24];
    /* 0x7C0 */ void *child_7C0;
    /* 0x7C4 */ void *unk_7C4;
    /* 0x7C8 */ void *child_7C8;
    /* 0x7CC */ u8 pad_7CC[0x8];
    /* 0x7D4 */ s32 unk_7D4;
    /* 0x7D8 */ u8 pad_7D8[0x10];
    /* 0x7E8 */ f32 unk_7E8;
    /* 0x7EC */ u8 pad_7EC[0x8];
    /* 0x7F4 */ u16 unk_7F4;
    /* 0x7F6 */ u16 unk_7F6;
    /* 0x7F8 */ s16 unk_7F8;
    /* 0x7FA */ u8 pad_7FA[0x2];
    /* 0x7FC */ s16 unk_7FC;
    /* 0x7FE */ u8 pad_7FE[0x6];
    /* 0x804 */ s16 unk_804;
} DamoselExtermibotVars;

/* Built with -g (config/cflags.txt): the line boundary before the ratio
   division supplies retail's two padding nops in front of its div.s. */

extern int FloatToInt(float);
extern float IntToFloat(int);
extern void func_002A0F48(u8 *);
extern void DeleteMoby(void *);
extern void vec_random_direction(void *, float, float);
extern int math_random_int_below(int);
extern int path_build_route_nodes(u8 *, int, u8 *, int);
extern void moby_set_state(u8 *, int, int);

/* Sixteen floats copied as a block with unaligned doubleword moves. */
typedef struct { float value[16]; } __attribute__((packed)) InitValues;
extern InitValues g_extermibot_part_init_values;


/* Sets up an Extermibot when it is created: it fills in the robot's health and speeds, then spawns its torso and arm parts and attaches them. If a part cannot be created, the robot is removed. */
void extermibot_init_parts(Moby *moby) {
    float pos[4] __attribute__((aligned(16)));
    InitValues values;
    DamoselExtermibotVars *s = moby->pvars;
    int i;

    ((u8 *)s)[0x48] = FloatToInt(15);
    ((u8 *)s)[0x4A] = FloatToInt(16);
    ((u8 *)s)[0x60] = 13;
    s->unk_98 = 2;
    s->unk_84 = s->unk_80 = 1.5f;
    s->unk_A8 = 0.1f;
    s->unk_AC = 0.33f;
    s->unk_CC = s->unk_798;
    s->unk_8C = 0.4f;
    if (!s->unk_24) {
        s->unk_20 = 16;
        s->unk_24 = 16;
    }
    ((u8 *)s)[0x28] = 3;
    s->unk_30 = 1;
    ((u8 *)s)[0x2E] = 1;
    s->unk_104 = 0.4f;
    s->unk_100 = 1.25f;
    s->unk_12C = 0.0027777778f;
    s->unk_10C = s->unk_108 = 0.375f;
    s->unk_110 = 1.5707965f;
    if (s->unk_798 != -1) s->unk_13C = s->unk_798;

    s->child_7C0 = CreateMoby(MOBY_CLASS_EXTERMIBOT_TORSO);
    if (s->child_7C0 == 0) goto fail;
    (((u8 *)s->child_7C0))[0x30] = moby->update_dist;
    *(unsigned short *)(((u8 *)s->child_7C0) + 0x32) = (unsigned short)moby->draw_dist;
    *(u64 *)(((u8 *)s->child_7C0) + 0x38) = moby->light;
    func_002A0F48(s->child_7C0);
    *(int *)(((u8 *)s->child_7C0) + 0x98) = 0;
    moby_transform_joint_to_world((int)moby, 0, pos);
    qcopy_nc(((u8 *)s->child_7C0) + 0x10, pos);
    qcopy_nc(((u8 *)s->child_7C0) + 0xF0, moby->rot);
    values = g_extermibot_part_init_values;
    {
        float *next_value;
        i = 0;
        next_value = values.value;
        for (; i < 15; i++) {
            float max_health = IntToFloat(s->unk_24);
            float value = *next_value++;
            float ratio = value / max_health;
            *((u8 *)*(int *)(((u8 *)s->child_7C0) + 0x68) + i + 0x20) = FloatToInt(ratio * 255.0f);
        }
    }

    if (s->unk_7FC) s->child_7C8 = CreateMoby(0xF0D /* moby class 3853 */);
    else s->child_7C8 = CreateMoby(0xF0E /* moby class 3854 */);
    if (s->child_7C8 == 0) goto fail;
    (((u8 *)s->child_7C8))[0x30] = moby->update_dist;
    *(unsigned short *)(((u8 *)s->child_7C8) + 0x32) = (unsigned short)moby->draw_dist;
    *(u64 *)(((u8 *)s->child_7C8) + 0x38) = moby->light;
    func_002A0F48(s->child_7C8);
    *(int *)(((u8 *)s->child_7C8) + 0x98) = 0;

    /* Random starting angles, turn rates and sizes for the two lightning arcs of the beam. */
    if (!s->unk_7FC) {
        int j;
        u8 *amplitudes_b, *amplitudes_a, *angle_speeds_b, *angle_speeds_a, *angles_b, *angles_a;

        amplitudes_b = (u8 *)s + 0x6A0;
        amplitudes_a = (u8 *)s + 0x690;
        angle_speeds_b = (u8 *)s + 0x680;
        angle_speeds_a = (u8 *)s + 0x670;
        angles_b = (u8 *)s + 0x660;
        angles_a = (u8 *)s + 0x650;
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
    DeleteMoby(moby);
    return;

spawned:
    if (!math_random_int_below(2)) {
        moby->flags |= MOBY_MIRRORED;
        *(unsigned short *)(((u8 *)s->child_7C0) + 0x34) |= 0x8000;
    }
    if (s->unk_7D4 != -1)
        s->unk_780 = path_build_route_nodes(moby, s->unk_7D4, (u8 *)s + 0x210, 0x20);
    if (s->unk_7FC) s->unk_804 = math_random_int_below(150);
    s->unk_7F6 = s->unk_7F4;
    if (s->unk_7F8) {
        moby_set_state(moby, 1, 0);
        moby->collision = 0;
        moby->flags = (moby->flags & ~MOBY_IS_TARGET) | MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_ANIM;
        if (s->child_7C0) {
            *(unsigned short *)(((u8 *)s->child_7C0) + 0x34) |= 0x41;
            *(unsigned short *)(((u8 *)s->child_7C0) + 0x34) &= 0xEFFF;
            *(int *)(((u8 *)s->child_7C0) + 0x98) = 0;
            *(unsigned short *)(((u8 *)s->child_7C0) + 0x34) |= 2;
        }
        if (s->unk_7C4) {
            *(unsigned short *)(((u8 *)s->unk_7C4) + 0x34) |= 0x41;
            *(unsigned short *)(((u8 *)s->unk_7C4) + 0x34) &= 0xEFFF;
            *(int *)(((u8 *)s->unk_7C4) + 0x98) = 0;
            *(unsigned short *)(((u8 *)s->unk_7C4) + 0x34) |= 2;
        }
        if (s->child_7C8) {
            *(unsigned short *)(((u8 *)s->child_7C8) + 0x34) |= 0x41;
            *(unsigned short *)(((u8 *)s->child_7C8) + 0x34) &= 0xEFFF;
            *(int *)(((u8 *)s->child_7C8) + 0x98) = 0;
            *(unsigned short *)(((u8 *)s->child_7C8) + 0x34) |= 2;
        }
        s->unk_7E8 = 1;
    } else {
        moby_set_state(moby, 4, 1);
        s->unk_7E8 = 1.5f;
    }
    moby->scale = moby->pclass->scale * s->unk_7E8;
    if (s->child_7C0)
        *(float *)(((u8 *)s->child_7C0) + 0x2C) = *(float *)(*(u8 **)(((u8 *)s->child_7C0) + 0x24) + 0x24) * s->unk_7E8;
    if (s->child_7C8)
        *(float *)(((u8 *)s->child_7C8) + 0x2C) = *(float *)(*(u8 **)(((u8 *)s->child_7C8) + 0x24) + 0x24) * s->unk_7E8;
    if (s->unk_7C4)
        *(float *)(((u8 *)s->unk_7C4) + 0x2C) = *(float *)(*(u8 **)(((u8 *)s->unk_7C4) + 0x24) + 0x24) * s->unk_7E8;
}
