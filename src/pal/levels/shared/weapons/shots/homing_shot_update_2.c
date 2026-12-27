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
#include "game/particles.h"
#include "game/render.h"

/* homing_shot_update_2_l00 with 50 Hz timers. Homing shot. The short-lived t and the int reused for the trail delta are what keep retail's copies past cprop: it is reassigned in the loop. */
extern void part_spawn_impact_spark_burst_l00(void *, int, int);
extern CollisionHit g_collision_hit_l00;
extern Vec4 g_zero_vector_l00 __attribute__((sda));
extern unsigned char *g_part_tex_ground_effect_l00;
extern unsigned char *g_part_tex_drifting_l00;
extern int g_level_frame_count_l00 __attribute__((sda));
extern char gfx_draw_projectile_trail_l00[];

/* Updates the homing shot: it steers toward its target, hits things, leaves a trail and explodes (PAL: 50 Hz timers). */
void homing_shot_update_2_l00_pal(Moby *obj)
{
    float old[4], scratch[4], previous[4], delta[4], temp[4];
    HitInfo hit;
    float particle[4];
    HomingShotVars *state = obj->pvars;
    Moby *target;
    TargetInfo *info;
    Particle *spark;
    float *tracking_delta;
    float length, speed, scale;
    int temp_word, i;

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
        hit.source = obj;
        hit.flags = 0x10000;
        hit.damage = (&g_weapon_table_l00[(unsigned char)(char)g_item_slot_to_record[ITEM_SYNTHENOID]])->damage;
        hit.has_push = 1;
        qcopy(&hit, state->velocity);
        vec_scale_to_length(&hit, &hit, 1.0f);
        hit.push.f[3] = HIT_PUSH_MARK;
        hit.source_class = (u16)obj->oclass;
        hit.kind = 1;
        hit.strength = 1;
        if (CollLine(previous, obj->position, 0, g_hero.moby, &hit)) {
            if (!g_collision_hit_l00.moby) part_spawn_impact_spark_burst_l00(g_collision_hit_l00.point.f, 15, 0);
            else if (g_collision_hit_l00.moby->collision) {
                part_spawn_impact_spark_burst_l00(g_collision_hit_l00.point.f, 10, 1);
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
        temp_word = math_random_int_below(255);
        spark = part_spawn_gravity_fade(obj->position, &g_zero_vector_l00, 2, 0x202080, temp_word, 64, 16, 420000.0f, 420000.0f, 0.0f, 1);
        if (spark) spark->texture = *g_part_tex_ground_effect_l00;
        spark = part_spawn_gravity_fade(obj->position, &g_zero_vector_l00, 2, 0x202080, (temp_word + 128) % 255, 64, 16, 420000.0f, 420000.0f, 0.0f, 1);
        if (spark) spark->texture = *g_part_tex_ground_effect_l00;
        temp_word = (int)delta;
        FastVecSub((void *)temp_word, obj->position, previous);
        FastVecScale((char *)temp_word, (char *)temp_word, 0.1f);
        qcopy(temp, previous);
        tracking_delta = (float *)temp_word;
        for (i = 4; i >= 0; i--) {
            temp_word = math_random_int_below(255);
            scale = math_random_float_range(0.1f, 0.3f);
            particle[0] = temp[0] + math_random_signed_float_range(0.0f, 0.05f);
            particle[1] = temp[1] + math_random_signed_float_range(0.0f, 0.05f);
            particle[2] = temp[2] + math_random_signed_float_range(0.0f, 0.05f);
            part_spawn_gravity_fade(particle, &g_zero_vector_l00, 12, 0x808080, temp_word, 32, 0, scale * 210000.0f, scale * 42000.0f, 0.0f, 1);
            FastVecAdd(temp, temp, tracking_delta);
        }
        if (g_level_frame_count_l00 % 10 == 0) {
            spark = part_spawn_gravity_fade(obj->position, &g_zero_vector_l00, 25, 0x202080, 0, 32, 0, 2100.0f, 420000.0f, 0.0f, 1);
            if (spark) spark->texture = *g_part_tex_drifting_l00;
        }
        gfx_register_overlay_draw_callback(gfx_draw_projectile_trail_l00, obj);
        break;
    case 1:
        if (fast_dec_word_timer(&state->timer)) {
            DeleteMoby(obj);
            return;
        }
        gfx_register_overlay_draw_callback(gfx_draw_projectile_trail_l00, obj);
        break;
    }
    if (obj->position[0] < 2.0f || obj->position[0] > 1021.0f ||
        obj->position[1] < 2.0f || obj->position[1] > 1021.0f ||
        obj->position[2] < 2.0f || obj->position[2] > 1021.0f)
        DeleteMoby(obj);
}
