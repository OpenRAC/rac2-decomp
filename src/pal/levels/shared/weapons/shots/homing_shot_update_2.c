#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/vector.h"
#include "structs/particle.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/homing_shot.h"
#include "structs/collision.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/moby.h"

extern void *part_spawn_gravity_fade(void *, void *, int, unsigned int, int, int, int, float, float, float, int);

/* homing_l00_shot_update_2 with 50 Hz timers. Homing shot. The short-lived t and the int reused for the trail delta are what keep retail's copies past cprop: it is reassigned in the loop. */
extern int weapon_can_target_object(char *);
extern void moby_pulse_axis_scale(char *);
extern void part_l00_spawn_impact_spark_burst(void *, int, int);
extern void part_spawn_small_spark_burst(void *);
extern void ref_PAL_L00_003F1518_00(void *, void *);
extern CollisionHit g_collision_hit_l00;
extern Vec4 g_zero_vector_l00 __attribute__((sda));
extern unsigned char *g_part_tex_ground_effect_l00;
extern unsigned char *g_part_tex_drifting_l00;
extern int g_level_frame_count_l00 __attribute__((sda));
extern char homing_shot_draw_trail[];

/* Updates the homing shot: it steers toward its target, hits things, leaves a trail and explodes (PAL: 50 Hz timers). */
void homing_l00_shot_update_2_pal(Moby *obj)
{
    float old[4], scratch[4], previous[4], delta[4], temp[4];
    unsigned char hit[48];
    float particle[4];
    HomingShotVars *state = obj->pvars;
    Moby *target;
    TargetInfo *info;
    Particle *spawned;
    float *tracking_delta;
    float length, speed, scale;
    int work, i;

    qcopy(old, obj->position);
    gravity_get_up_direction(obj->position, scratch, 1);
    qcopy(previous, obj->position);
    target = state->target;
    if (target) {
        if (target->state == MOBY_FREE) goto clear_target;
        if (target->state == MOBY_DELETED || weapon_can_target_object(target)) goto clear_target;
        {
            { float *t = delta;
            FastVecSub(t, state->target->position, obj->position);
            tracking_delta = t; }
            info = moby_get_target_info(state->target);
            if (info) {
                FastVecScale(temp, state->target->rot_rows[2], info->aim_height);
                FastVecAdd(tracking_delta, tracking_delta, temp);
            }
            length = FastVecLength(tracking_delta);
            if (length == 0.0f) goto clear_target;
            {
                speed = state->velocity[3];
                FastVecScale(state->velocity, tracking_delta, speed / length);
                state->velocity[3] = speed;
            }
        }
    }
    goto target_done;
clear_target:
    state->target = 0;
target_done:
    switch (obj->state) {
    case 0:
        FastVecAdd(obj->position, obj->position, state->velocity);
        vec_transform_or_copy(obj->position, obj->position);
        obj->rot[0] = FastAddRotations(obj->rot[0], state->roll_speed);
        obj->rot[1] = FastAddRotations(obj->rot[1], state->pitch_speed);
        obj->rot[2] = FastAddRotations(obj->rot[2], state->yaw_speed);
        moby_pulse_axis_scale(obj);
        *(char **)(hit + 0x10) = obj;
        *(int *)(hit + 0x14) = 0x10000;
        *(float *)(hit + 0x1C) = (&g_weapon_table_l00[(unsigned char)(char)g_item_slot_to_record[ITEM_SYNTHENOID]])->damage;
        *(int *)(hit + 0x20) = 1;
        qcopy(hit, state->velocity);
        vec_scale_to_length(hit, hit, 1.0f);
        *(float *)(hit + 0xC) = HIT_PUSH_MARK;
        *(short *)(hit + 0x1A) = (u16)obj->oclass;
        hit[0x18] = 1;
        hit[0x19] = 1;
        if (CollLine(previous, obj->position, 0, g_hero.moby, hit)) {
            if (!g_collision_hit_l00.moby) part_l00_spawn_impact_spark_burst(g_collision_hit_l00.point.f, 15, 0);
            else if (*(int *)((char *)g_collision_hit_l00.moby + 0x98)) {
                part_l00_spawn_impact_spark_burst(g_collision_hit_l00.point.f, 10, 1);
                if ((&g_weapon_table_l00[(unsigned char)(char)g_item_slot_to_record[ITEM_SYNTHENOID]])->level)
                    weapon_start_health_drain(g_collision_hit_l00.moby, 0x3D, (int)obj->parent);
                else
                    weapon_start_health_drain(g_collision_hit_l00.moby, 0x1F, (int)obj->parent);
            }
            obj->state = 1;
            state->target = 0;
            obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            state->timer = 5;
        } else if (fast_dec_word_timer(&state->timer)) {
            part_spawn_small_spark_burst(obj->position);
            obj->state = 1;
            state->target = 0;
            obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            state->timer = 5;
        }
        work = math_random_int_below(255);
        spawned = part_spawn_gravity_fade(obj->position, &g_zero_vector_l00, 2, 0x202080, work, 64, 16, 420000.0f, 420000.0f, 0.0f, 1);
        if (spawned) spawned->texture = *g_part_tex_ground_effect_l00;
        spawned = part_spawn_gravity_fade(obj->position, &g_zero_vector_l00, 2, 0x202080, (work + 128) % 255, 64, 16, 420000.0f, 420000.0f, 0.0f, 1);
        if (spawned) spawned->texture = *g_part_tex_ground_effect_l00;
        work = (int)delta;
        FastVecSub((void *)work, obj->position, previous);
        FastVecScale((char *)work, (char *)work, 0.1f);
        qcopy(temp, previous);
        tracking_delta = (float *)work;
        for (i = 4; i >= 0; i--) {
            work = math_random_int_below(255);
            scale = math_random_float_range(0.1f, 0.3f);
            particle[0] = temp[0] + math_random_signed_float_range(0.0f, 0.05f);
            particle[1] = temp[1] + math_random_signed_float_range(0.0f, 0.05f);
            particle[2] = temp[2] + math_random_signed_float_range(0.0f, 0.05f);
            part_spawn_gravity_fade(particle, &g_zero_vector_l00, 12, 0x808080, work, 32, 0, scale * 210000.0f, scale * 42000.0f, 0.0f, 1);
            FastVecAdd(temp, temp, tracking_delta);
        }
        if (g_level_frame_count_l00 % 10 == 0) {
            spawned = part_spawn_gravity_fade(obj->position, &g_zero_vector_l00, 25, 0x202080, 0, 32, 0, 2100.0f, 420000.0f, 0.0f, 1);
            if (spawned) spawned->texture = *g_part_tex_drifting_l00;
        }
        ref_PAL_L00_003F1518_00(homing_shot_draw_trail, obj);
        break;
    case 1:
        if (fast_dec_word_timer(&state->timer)) {
            DeleteMoby(obj);
            return;
        }
        ref_PAL_L00_003F1518_00(homing_shot_draw_trail, obj);
        break;
    }
    if (obj->position[0] < 2.0f || obj->position[0] > 1021.0f ||
        obj->position[1] < 2.0f || obj->position[1] > 1021.0f ||
        obj->position[2] < 2.0f || obj->position[2] > 1021.0f)
        DeleteMoby(obj);
}
