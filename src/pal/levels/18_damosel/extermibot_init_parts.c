#include "include_asm.h"

#include "common.h"
#include "pvars/extermibot.h"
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
    ExtermibotVars *s = moby->pvars;
    int i;

    s->info.look_range = FloatToInt(15);
    s->info.look_height = FloatToInt(16);
    s->reaction.state = 13;
    s->reaction.behavior = 2;
    s->reaction.height = s->reaction.radius = 1.5f;
    s->reaction.small_hit = 0.1f;
    s->reaction.big_hit = 0.33f;
    s->reaction.area_path = s->unk_798;
    s->reaction.bounce = 0.4f;
    if (!s->info.max_health) {
        s->info.health = 16;
        s->info.max_health = 16;
    }
    s->info.weight = 3;
    s->info.aim_height = 1;
    s->info.morph = 1;
    s->move.clearance = 0.4f;
    s->move.radius = 1.25f;
    s->move.gravity = 0.004f;
    s->move.max_step_down = s->move.max_step_up = 0.375f;
    s->move.max_slope = 1.5707965f;
    if (s->unk_798 != -1) s->move.area_path = s->unk_798;

    s->target_7C0 = CreateMoby(MOBY_CLASS_EXTERMIBOT_TORSO);
    if ((u8 *)s->target_7C0 == 0) goto fail;
    ((u8 *)s->target_7C0)[0x30] = moby->update_dist;
    *(unsigned short *)((u8 *)s->target_7C0 + 0x32) = (unsigned short)moby->draw_dist;
    *(u64 *)((u8 *)s->target_7C0 + 0x38) = moby->light;
    func_002A0F48((u8 *)s->target_7C0);
    *(int *)((u8 *)s->target_7C0 + 0x98) = 0;
    moby_transform_joint_to_world((int)moby, 0, pos);
    qcopy_nc((u8 *)s->target_7C0 + 0x10, pos);
    qcopy_nc((u8 *)s->target_7C0 + 0xF0, moby->rot);
    values = g_extermibot_part_init_values;
    {
        float *v;
        i = 0;
        v = values.value;
        for (; i < 15; i++) {
            float divisor = IntToFloat(s->info.max_health);
            float n = *v++;
            float ratio = n / divisor;
            *((u8 *)*(int *)((u8 *)s->target_7C0 + 0x68) + i + 0x20) = FloatToInt(ratio * 255.0f);
        }
    }

    if (s->unk_7FC) s->child_7C8 = CreateMoby(0xF0D);
    else s->child_7C8 = CreateMoby(0xF0E);
    if ((u8 *)s->child_7C8 == 0) goto fail;
    ((u8 *)s->child_7C8)[0x30] = moby->update_dist;
    *(unsigned short *)((u8 *)s->child_7C8 + 0x32) = (unsigned short)moby->draw_dist;
    *(u64 *)((u8 *)s->child_7C8 + 0x38) = moby->light;
    func_002A0F48((u8 *)s->child_7C8);
    *(int *)((u8 *)s->child_7C8 + 0x98) = 0;

    if (!s->unk_7FC) {
        int j;
        u8 *p6, *p5, *p4, *p3, *p2, *p1;

        p6 = (u8 *)s + 0x6A0;
        p5 = (u8 *)s + 0x690;
        p4 = (u8 *)s + 0x680;
        p3 = (u8 *)s + 0x670;
        p2 = (u8 *)s + 0x660;
        p1 = (u8 *)s + 0x650;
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
        *(unsigned short *)((u8 *)s->target_7C0 + 0x34) |= 0x8000;
    }
    if (s->unk_7D4 != -1)
        s->unk_780 = path_build_route_nodes(moby, s->unk_7D4, (u8 *)s + 0x210, 0x20);
    if (s->unk_7FC) s->unk_804 = math_random_int_below(150);
    s->unk_7F6 = *(unsigned short *)&s->unk_7F4;
    if (s->unk_7F8) {
        moby_set_state(moby, 1, 0);
        moby->collision = 0;
        moby->flags = (moby->flags & 0xEFFF) | 0x43;
        if ((u8 *)s->target_7C0) {
            *(unsigned short *)((u8 *)s->target_7C0 + 0x34) |= 0x41;
            *(unsigned short *)((u8 *)s->target_7C0 + 0x34) &= 0xEFFF;
            *(int *)((u8 *)s->target_7C0 + 0x98) = 0;
            *(unsigned short *)((u8 *)s->target_7C0 + 0x34) |= 2;
        }
        if ((u8 *)s->child_7C4) {
            *(unsigned short *)((u8 *)s->child_7C4 + 0x34) |= 0x41;
            *(unsigned short *)((u8 *)s->child_7C4 + 0x34) &= 0xEFFF;
            *(int *)((u8 *)s->child_7C4 + 0x98) = 0;
            *(unsigned short *)((u8 *)s->child_7C4 + 0x34) |= 2;
        }
        if ((u8 *)s->child_7C8) {
            *(unsigned short *)((u8 *)s->child_7C8 + 0x34) |= 0x41;
            *(unsigned short *)((u8 *)s->child_7C8 + 0x34) &= 0xEFFF;
            *(int *)((u8 *)s->child_7C8 + 0x98) = 0;
            *(unsigned short *)((u8 *)s->child_7C8 + 0x34) |= 2;
        }
        s->unk_7E8 = 1;
    } else {
        moby_set_state(moby, 4, 1);
        s->unk_7E8 = 1.5f;
    }
    moby->scale = *(float *)((u8 *)moby->pclass + 0x24) * s->unk_7E8;
    if ((u8 *)s->target_7C0)
        *(float *)((u8 *)s->target_7C0 + 0x2C) = *(float *)(*(u8 **)((u8 *)s->target_7C0 + 0x24) + 0x24) * s->unk_7E8;
    if ((u8 *)s->child_7C8)
        *(float *)((u8 *)s->child_7C8 + 0x2C) = *(float *)(*(u8 **)((u8 *)s->child_7C8 + 0x24) + 0x24) * s->unk_7E8;
    if ((u8 *)s->child_7C4)
        *(float *)((u8 *)s->child_7C4 + 0x2C) = *(float *)(*(u8 **)((u8 *)s->child_7C4 + 0x24) + 0x24) * s->unk_7E8;
}
