#include "names.h"
/* func_PAL_0031D2E8, the PAL copy of func_0031BCC8: the same C, where rename func_002A7470 becomes func_PAL_002A7E68; rename func_002B0ED8 becomes func_PAL_002B1A50. */
#include "common.h"
#include "pvars/three_part_turret.h"
#include "structs/moby.h"

/* -G8 unit for func_PAL_0031D2E8, which reads D_001B1B5C absolutely
   (003173B0-g8.c declares it sda). */

/* Notes for this match (USA v1.01 and v2.00, boot and level 00):
   - The tuning stores are written so sched1 keeps retail's order: stores whose
     constant dies issue first, so the shared-constant uses that must come later
     (0x84, 0x9C, 0xCC..0xD2, 0x118) are written before their last use, and
     0x77 = 24 is written last among the bytes so it gets $v1.
   - Retail keeps a copy of data + 0x350 for both qcopy targets: written as an
     expression each time, gcse's reaching register survives because cse does
     not rewrite the qcopy asm inputs.
   - old_position/origin/route are set before the event code; written as expressions,
     gcse would insert them on the group loop's entry edges, and loop.c would no
     longer move the 0x264 exit block out of the loop.
   - The child's 0x38 field is stored as an array element (an in-struct store),
     so the sda scalar D_001AFAF8 is read ahead of it. */

extern void three_part_turret_alert_group(char *);
extern unsigned short *g_moby_group_lists[];
extern char *g_moby_pool_start;
extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern int CollLine(void *, void *, int, void *, int);
extern char g_coll_hit_position[];
extern float coll_probe_ground_height_below(void *, int, float);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern char *g_vec_record_table;
extern float g_turret_part_scale __attribute__((sda));
extern void func_002A0F48(void *);
extern void moby_copy_joint_transform_to_object(void *, void *, int, int);
extern void moby_transform_joint_point(void *, int, void *);
extern void vec_clear_128(void *);
extern void transform_vector(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern int g_moby_group_count __attribute__((sda));
extern int moby_count_group_not_in_state(int, int);
extern int hero_check_distance_zones(void *, int *, int, int, void *, float, float);

/* Per-frame setup and upkeep of the three-part turret: first-frame setup, part transforms, health and group alerts (PAL: 50 Hz timings). */
void three_part_turret_init_update_pal(Moby *self)
{
    char local[0x40] __attribute__((aligned(16)));
    ThreePartTurretVars *data = self->pvars;
    char *position;
    char *old_position;
    int *route;
    char *origin;
    int state;
    unsigned short *member;
    Moby *other;
    char *other_data;
    if ((unsigned char)self->state == 0) {
        data->unk_018 = ((char *)&data->unk_110);
        data->sound = 1;
        *(int *)&data->angle = 0;
        data->unk_28C = 0;
        data->unk_254 *= 0.01745329424738884f;
        {
            char *spawn = (char *)data + 0x5A0;
            position = ((unsigned char *)self->position);
            qcopy(spawn, position);
        }
        data->unk_294 = 0;
        data->unk_298 = 0;
        data->unk_090 = 0.5f;
        data->unk_094 = 0.5f;
        data->unk_114 = 0.5f;
        data->unk_084 = 0.006f;
        data->unk_09C = 0.4000000059604645f;
        data->unk_0CC = -1;
        data->unk_0CD = -1;
        data->unk_0CE = -1;
        data->unk_0CF = -1;
        data->unk_0D2 = -1;
        data->unk_118 = 0.4000000059604645f;
        data->unk_070 = 15;
        data->unk_0A8 = 5;
        data->unk_071 = 19;
        data->unk_072 = 21;
        data->unk_076 = 23;
        data->unk_077 = 24;
        data->unk_07C = 0.120000005f;
        data->unk_080 = 0.080000006f;
        data->unk_088 = 0.012f;
        data->unk_08C = 0.006f;
        data->unk_0D3 = -1;
        data->unk_110 = 0.800000011920929f;
        data->unk_11C = 0.4000000059604645f;
        data->unk_120 = 1.134464144706726f;
        data->unk_140 = 0.523598849773407f;
        data->unk_13C = 0.008f;
        moby_set_controller_speed_limits(self, 0.0064000003f, 0.16000001f, 0.0016755164f, 0.12566373f);
        qcopy(data->unk_200, position);
        data->unk_250 = 0;
        data->unk_210 = 1.0f;
        data->unk_21C = 5.0f;
        data->unk_220 = 10.0f;
        data->unk_028 = 3;
        moby_transform_joint_to_world(self, 3, data->unk_350);
        data->unk_350[2] += 20.0f;
        moby_transform_joint_to_world(self, 3, data->unk_360);
        if (CollLine(data->unk_360, data->unk_350, 0, self, 0))
            qcopy(data->unk_350, g_coll_hit_position);
        if (data->unk_24C == 0 && data->unk_258 == -1) {
            self->position[2] = coll_probe_ground_height_below(position, 0, 0.5f);
            moby_set_state(self, 1, 0);
            if ((unsigned char)self->next_seq != 0) anim_start_blended_pal(self, 0, 0, 0);
        } else {
            moby_set_state(self, 3, 2);
            if ((unsigned char)self->next_seq != 12) anim_start_blended_pal(self, 12, 0, 0);
        }
        if (data->unk_258 != -1) {
            moby_set_state(self, 2, 0);
            qcopy(data->unk_350, g_vec_record_table + (data->unk_258 << 7) + 0x30);
            self->update_dist = 0x80;
        }
        data->target_270 = CreateMoby(0xAA2);
        ((char *)data->target_270)[0x30] = self->update_dist;
        *(short *)((char *)data->target_270 + 0x32) = self->draw_dist;
        ((char *)data->target_270)[0x31] = 1;
        ((long long *)(char *)data->target_270)[7] = (long long)self->light;
        *(float *)((char *)data->target_270 + 0x2C) *= g_turret_part_scale;
        func_002A0F48((char *)data->target_270);
        moby_copy_joint_transform_to_object(self, (char *)data->target_270, 0, 0);
        data->target_274 = CreateMoby(0xAA2);
        ((char *)data->target_274)[0x30] = self->update_dist;
        *(short *)((char *)data->target_274 + 0x32) = self->draw_dist;
        ((char *)data->target_274)[0x31] = 1;
        ((long long *)(char *)data->target_274)[7] = (long long)self->light;
        *(float *)((char *)data->target_274 + 0x2C) *= g_turret_part_scale;
        func_002A0F48((char *)data->target_274);
        moby_copy_joint_transform_to_object(self, (char *)data->target_274, 1, 0);
        data->target_278 = CreateMoby(0xAA2);
        ((char *)data->target_278)[0x30] = self->update_dist;
        *(short *)((char *)data->target_278 + 0x32) = self->draw_dist;
        ((char *)data->target_278)[0x31] = 1;
        ((long long *)(char *)data->target_278)[7] = (long long)self->light;
        *(float *)((char *)data->target_278 + 0x2C) *= g_turret_part_scale;
        func_002A0F48((char *)data->target_278);
        moby_copy_joint_transform_to_object(self, (char *)data->target_278, 2, 0);
    }
    old_position = (char *)data + 0x5A0;
    origin = ((unsigned char *)self->position);
    route = (int *)((char *)data + 0x248);
    moby_transform_joint_to_world(self, 3, data->unk_360);
    moby_transform_joint_to_world(self, 4, (char *)data + 0x370);
    moby_transform_joint_to_world(self, 5, (char *)data + 0x380);
    moby_transform_joint_point(self, 6, local);
    vec_clear_128(&data->unk_390);
    data->unk_398 = 0;
    data->unk_390 = 0.25f;
    transform_vector(&data->unk_390, &data->unk_390, local);
    FastVecAdd(&data->unk_390, &data->unk_390, local + 0x30);
    moby_copy_joint_transform_to_object(self, (char *)data->target_270, 0, 0);
    moby_copy_joint_transform_to_object(self, (char *)data->target_274, 1, 0);
    moby_copy_joint_transform_to_object(self, (char *)data->target_278, 2, 0);
    state = moby_apply_damage_to_object_pal(self, (char *)data + 0x60, 0);
    if (state) {
        if (state == 5) {
            data->unk_0F0 = 0;
            data->unk_0F4 = 1.0053098f;
        }
        three_part_turret_alert_group(self);
        if ((unsigned)(state - 4) < 2 && g_moby_group_count >= (unsigned char)self->group && moby_count_group_not_in_state((unsigned char)self->group, -1) >= 2) {
            member = g_moby_group_lists[(unsigned char)self->group];
            for (;;) {
                other = g_moby_pool_start + ((*member & 0x7FFF) << 8);
                if (other->oclass == 0x9B4) {
                    other_data = other->pvars;
                    if (*(int *)(other_data + 0x2A4) == 0) {
                        *(int *)(other_data + 0x2A4) = 1;
                        break;
                    }
                } else if (other->oclass == 0x9B5) {
                    other_data = other->pvars;
                    if (*(int *)(other_data + 0x264) == 0) {
                        *(int *)(other_data + 0x264) = 1;
                        goto group_done_0;
                    }
                }
                if (*(short *)member++ < 0) goto group_done_0;
            }
        group_done_0:;
        }
    }
    if (self->position[2] - coll_probe_ground_height_below(origin, 0, 0.5f) > 20.0f && g_moby_group_count >= (unsigned char)self->group && !data->unk_298) {
        data->unk_298 = 1;
        if (moby_count_group_not_in_state((unsigned char)self->group, -1) >= 2) {
            member = g_moby_group_lists[(unsigned char)self->group];
            for (;;) {
                other = g_moby_pool_start + ((*member & 0x7FFF) << 8);
                if (other->oclass == 0x9B4) {
                    other_data = other->pvars;
                    if (*(int *)(other_data + 0x2A4) == 0) {
                        *(int *)(other_data + 0x2A4) = 1;
                        break;
                    }
                } else if (other->oclass == 0x9B5) {
                    other_data = other->pvars;
                    if (*(int *)(other_data + 0x264) == 0) {
                        *(int *)(other_data + 0x264) = 1;
                        goto group_done_1;
                    }
                }
                if (*(short *)member++ < 0) goto group_done_1;
            }
        group_done_1:;
        }
    }
    data->unk_244 = hero_check_distance_zones(self, route, data->unk_230, data->unk_234, old_position, data->near_distance, data->far_distance);
}
