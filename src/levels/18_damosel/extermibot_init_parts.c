#include "common.h"
#include "pvars/extermibot.h"
#include "structs/moby.h"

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
    s->move.gravity = 0.0027777778f;
    s->move.max_step_down = s->move.max_step_up = 0.375f;
    s->move.max_slope = 1.5707965f;
    if (s->area != -1) s->move.area_path = s->area;

    s->target_7C0 = CreateMoby(MOBY_CLASS_EXTERMIBOT_TORSO);
    if ((void *)s->target_7C0 != 0) {
        (((u8 *)(void *)s->target_7C0))[0x30] = moby->update_dist;
        s->target_7C0->draw_dist = (unsigned short)moby->draw_dist;
        s->target_7C0->light = moby->light;
        func_002A0F48((void *)s->target_7C0);
        s->target_7C0->collision = 0;
        moby_transform_joint_to_world((int)moby, 0, pos);
        qcopy_nc(s->target_7C0->position, pos);
        qcopy_nc(s->target_7C0->rot, moby->rot);
        values = g_extermibot_part_init_values;
        {
            float *next_value;
            i = 0;
            next_value = values.value;
            for (; i < 15; i++) {
                float max_health = IntToFloat(s->info.max_health);
                float value = *next_value++;
                float ratio = value / max_health;
                *((u8 *)((int)s->target_7C0->pvars) + i + 0x20) = FloatToInt(ratio * 255.0f);
            }
        }

        if (s->cable_state) s->child_7C8 = CreateMoby(0xF0D /* moby class 3853 */);
        else s->child_7C8 = CreateMoby(0xF0E /* moby class 3854 */);
        if ((void *)s->child_7C8 != 0) {
            (((u8 *)(void *)s->child_7C8))[0x30] = moby->update_dist;
            s->child_7C8->draw_dist = (unsigned short)moby->draw_dist;
            s->child_7C8->light = moby->light;
            func_002A0F48((void *)s->child_7C8);
            s->child_7C8->collision = 0;

            /* Random starting angles, turn rates and sizes for the two lightning arcs of the beam. */
            if (!s->cable_state) {
                int j;
                u8 *amplitudes_b, *amplitudes_a, *angle_speeds_b, *angle_speeds_a, *angles_b, *angles_a;

                amplitudes_b = s->swing_sizes_b;
                amplitudes_a = s->swing_sizes_a;
                angle_speeds_b = s->swing_speeds_b;
                angle_speeds_a = s->swing_speeds_a;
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
        }
    }
    /* One release path for both failed spawns. */
    DeleteMoby(moby);
    return;

spawned:
    if (!math_random_int_below(2)) {
        moby->flags |= MOBY_MIRRORED;
        s->target_7C0->flags |= 0x8000;
    }
    if (s->route != -1)
        s->route_length = path_build_route_nodes(moby, s->route, s->route_nodes, 0x20);
    if (s->cable_state) s->cable_frames = math_random_int_below(150);
    s->burst_count = *(u16 *)&s->burst_limit;
    if (s->was_hit) {
        moby_set_state(moby, 1, 0);
        moby->collision = 0;
        moby->flags = (moby->flags & ~MOBY_IS_TARGET) | MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_ANIM;
        if ((void *)s->target_7C0) {
            s->target_7C0->flags |= 0x41;
            s->target_7C0->flags &= 0xEFFF;
            s->target_7C0->collision = 0;
            s->target_7C0->flags |= 2;
        }
        if ((void *)s->child_7C4) {
            s->child_7C4->flags |= 0x41;
            s->child_7C4->flags &= 0xEFFF;
            s->child_7C4->collision = 0;
            s->child_7C4->flags |= 2;
        }
        if ((void *)s->child_7C8) {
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
    if ((void *)s->target_7C0)
        s->target_7C0->scale = *(float *)(*(u8 **)(((u8 *)(void *)s->target_7C0) + 0x24) + 0x24) * s->barrel_scale;
    if ((void *)s->child_7C8)
        s->child_7C8->scale = *(float *)(*(u8 **)(((u8 *)(void *)s->child_7C8) + 0x24) + 0x24) * s->barrel_scale;
    if ((void *)s->child_7C4)
        s->child_7C4->scale = *(float *)(*(u8 **)(((u8 *)(void *)s->child_7C4) + 0x24) + 0x24) * s->barrel_scale;
}
