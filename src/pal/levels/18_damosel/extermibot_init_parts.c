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
    s->reaction.area_path = s->area;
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
    if (s->area != -1) s->move.area_path = s->area;

    s->target_7C0 = CreateMoby(MOBY_CLASS_EXTERMIBOT_TORSO);
    if ((u8 *)s->target_7C0 != 0) {
        ((u8 *)s->target_7C0)[0x30] = moby->update_dist;
        s->target_7C0->draw_dist = (unsigned short)moby->draw_dist;
        s->target_7C0->light = moby->light;
        func_002A0F48((u8 *)s->target_7C0);
        s->target_7C0->collision = 0;
        moby_transform_joint_to_world((int)moby, 0, pos);
        qcopy_nc(s->target_7C0->position, pos);
        qcopy_nc(s->target_7C0->rot, moby->rot);
        values = g_extermibot_part_init_values;
        {
            float *v;
            i = 0;
            v = values.value;
            for (; i < 15; i++) {
                float divisor = IntToFloat(s->info.max_health);
                float n = *v++;
                float ratio = n / divisor;
                *((u8 *)((int)s->target_7C0->pvars) + i + 0x20) = FloatToInt(ratio * 255.0f);
            }
        }

        if (s->cable_state) s->child_7C8 = CreateMoby(0xF0D);
        else s->child_7C8 = CreateMoby(0xF0E);
        if ((u8 *)s->child_7C8 != 0) {
            ((u8 *)s->child_7C8)[0x30] = moby->update_dist;
            s->child_7C8->draw_dist = (unsigned short)moby->draw_dist;
            s->child_7C8->light = moby->light;
            func_002A0F48((u8 *)s->child_7C8);
            s->child_7C8->collision = 0;

            if (!s->cable_state) {
                int j;
                u8 *p6, *p5, *p4, *p3, *p2, *p1;

                p6 = s->swing_sizes_b;
                p5 = s->swing_sizes_a;
                p4 = s->swing_speeds_b;
                p3 = s->swing_speeds_a;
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
        }
    }
    /* One release path for both failed spawns. */
    DeleteMoby(moby);
    return;

spawned:
    if (!math_random_int_below(2)) {
        moby->flags |= 0x8000;
        s->target_7C0->flags |= 0x8000;
    }
    if (s->route != -1)
        s->route_length = path_build_route_nodes(moby, s->route, s->route_nodes, 0x20);
    if (s->cable_state) s->cable_frames = math_random_int_below(150);
    s->burst_count = *(unsigned short *)&s->burst_limit;
    if (s->was_hit) {
        moby_set_state(moby, 1, 0);
        moby->collision = 0;
        moby->flags = (moby->flags & 0xEFFF) | 0x43;
        if ((u8 *)s->target_7C0) {
            s->target_7C0->flags |= 0x41;
            s->target_7C0->flags &= 0xEFFF;
            s->target_7C0->collision = 0;
            s->target_7C0->flags |= 2;
        }
        if ((u8 *)s->child_7C4) {
            s->child_7C4->flags |= 0x41;
            s->child_7C4->flags &= 0xEFFF;
            s->child_7C4->collision = 0;
            s->child_7C4->flags |= 2;
        }
        if ((u8 *)s->child_7C8) {
            s->child_7C8->flags |= 0x41;
            s->child_7C8->flags &= 0xEFFF;
            s->child_7C8->collision = 0;
            s->child_7C8->flags |= 2;
        }
        s->barrel_scale = 1;
    } else {
        moby_set_state(moby, 4, 1);
        s->barrel_scale = 1.5f;
    }
    moby->scale = moby->pclass->scale * s->barrel_scale;
    if ((u8 *)s->target_7C0)
        s->target_7C0->scale = *(float *)(*(u8 **)((u8 *)s->target_7C0 + 0x24) + 0x24) * s->barrel_scale;
    if ((u8 *)s->child_7C8)
        s->child_7C8->scale = *(float *)(*(u8 **)((u8 *)s->child_7C8 + 0x24) + 0x24) * s->barrel_scale;
    if ((u8 *)s->child_7C4)
        s->child_7C4->scale = *(float *)(*(u8 **)((u8 *)s->child_7C4 + 0x24) + 0x24) * s->barrel_scale;
}
