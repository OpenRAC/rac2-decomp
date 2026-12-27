#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/vector.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/save.h"

extern void *part_spawn_gravity_fade(void *, void *, int, unsigned int, int, int, int, float, float, float, int);
extern void part_steer_effect_direction(int, void *, int);
/* homing_l00_shot_update_4_pal, the PAL copy of homing_l00_shot_update_4: the same C, where rename part_l00_spawn_impact_spark_burst_2 becomes part_l00_spawn_impact_spark_burst_2_pal; rename weapon_start_health_drain becomes weapon_start_health_drain_pal; rename rocket_spawn_smoke_burst becomes rocket_spawn_smoke_burst_pal. */
#include "pvars/homing_shot3209.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/collision.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"

/* Homing shot, the twin of UpdateHomingMissile (update_homing_missile.c), with the same shape: the
 * lead correction and the length call share a tail that jump2 cross-jumps, and the store to t on
 * the other arm stops gcse propagating t over tracking_delta past the join. */
extern int moby_is_target_dead(char *);
extern void part_l00_spawn_impact_spark_burst_2_pal(void *, int, int);
extern int weapon_start_health_drain_pal(void *, int, int);
extern void rocket_spawn_smoke_burst_pal(void *);
/* gfx_add_draw_callback_third in 23 programs, its twin in levels 08, 09, 19 and 30. */
extern void ref_L00_0041EE58_00(void (*)(void *), void *);
extern CollisionHit g_collision_hit_l00;
extern Vec4 g_zero_vector_l00 __attribute__((sda));
extern unsigned char *g_part_tex_ground_effect_l00;
extern unsigned char *g_part_tex_drifting_l00;
extern int g_level_frame_count_l00 MACRO_ADDR;
extern void shot_update_and_draw_trail(void *);

/* Updates the homing shot: steers it at its target, tests the step for a hit, spawns the impact
   or smoke effects and the particle trail, and ends it when it hits or leaves the world. */
void homing_l00_shot_update_4_pal(Moby *obj)
{
    float previous[4], scratch[4], delta[4], temp[4];
    unsigned char hit[48];
    float particle[4];
    HomingShot3209Vars *state = obj->pvars;
    Moby *target;
    TargetInfo *info;
    Particle *part;
    float *tracking_delta;
    float length, speed, scale;
    int work, i;

    if (!save_is_record_value((s32)state->save_record, state->shot_age)) {
        DeleteMoby(obj);
        effect_slot_free(state->effect_slot);
        return;
    }
    vec_transform_or_copy(obj->position, obj->position);
    qcopy(previous, obj->position);
    gravity_get_up_direction(obj->position, scratch, 1);
    target = state->target;
    if (target) {
        if (target->state == MOBY_FREE) goto clear_target;
        if (target->state == MOBY_DELETED || moby_is_target_dead(target)) goto clear_target;
        {
            { float *t = delta;
            FastVecSub(t, state->target->position, obj->position);
            tracking_delta = t;
            info = moby_get_target_info(state->target);
            if (info) {
                FastVecScale(temp, state->target->rot_rows[2], info->aim_height);
                FastVecAdd(tracking_delta, tracking_delta, temp);
                length = FastVecLength(tracking_delta);
            } else {
                t = 0;
                length = FastVecLength(tracking_delta);
            } }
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
        part_steer_effect_direction(state->effect_slot, state->velocity, 0);
        FastVecAdd(obj->position, obj->position, state->velocity);
        *(char **)(hit + 0x10) = obj;
        *(int *)(hit + 0x14) = 0x10000;
        *(float *)(hit + 0x1C) = (&g_weapon_table_l00[(unsigned char)(char)g_item_slot_to_record[ITEM_LANCER]])->damage;
        *(int *)(hit + 0x20) = 1;
        qcopy(hit, state->velocity);
        vec_scale_to_length(hit, hit, 1.0f);
        *(float *)(hit + 0xC) = HIT_PUSH_MARK;
        *(short *)(hit + 0x1A) = (u16)obj->oclass;
        hit[0x18] = 1;
        hit[0x19] = 1;
        if (CollLine(previous, obj->position, 0, g_hero.moby, hit)) {
            qcopy(obj->position, g_collision_hit_l00.point.f);
            if (!g_collision_hit_l00.moby) part_l00_spawn_impact_spark_burst_2_pal(g_collision_hit_l00.point.f, 15, 0);
            else if (*(int *)((char *)g_collision_hit_l00.moby + 0x98)) {
                part_l00_spawn_impact_spark_burst_2_pal(g_collision_hit_l00.point.f, 10, 1);
                weapon_start_health_drain_pal((char *)g_collision_hit_l00.moby, 0x3C, (int)obj->parent);
            }
            PlayMobySound(0, 0, obj);
            obj->state = 1;
            state->target = 0;
            obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            state->timer = 5;
        } else if (fast_dec_word_timer(&state->timer)) {
            rocket_spawn_smoke_burst_pal(obj->position);
            obj->state = 1;
            state->target = 0;
            obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            state->timer = 5;
        }
        work = math_random_int_below(255);
        part = part_spawn_gravity_fade(obj->position, &g_zero_vector_l00, 2, 0x205080, work, 64, 16, 420000.0f, 420000.0f, 0.0f, 1);
        if (part) part->texture = *g_part_tex_ground_effect_l00;
        work = (work + 128) % 255;
        part = part_spawn_gravity_fade(obj->position, &g_zero_vector_l00, 2, 0x205080, work, 64, 16, 420000.0f, 420000.0f, 0.0f, 1);
        if (part) part->texture = *g_part_tex_ground_effect_l00;
        part = part_spawn_gravity_fade(obj->position, &g_zero_vector_l00, 2, 0xFFFFFF, (work + 64) % 255, 48, 16, PAL_SPEED(210000.0f), PAL_SPEED(210000.0f), 0.0f, 1);
        if (part) part->texture = *g_part_tex_ground_effect_l00;
        work = (int)delta;
        FastVecSub((void *)work, obj->position, previous);
        FastVecScale((char *)work, (char *)work, 0.4f);
        qcopy(temp, previous);
        tracking_delta = (float *)work;
        for (i = 4; i >= 0; i--) {
            work = math_random_int_below(255);
            scale = math_random_float_range(0.2f, 0.6f);
            particle[0] = temp[0] + math_random_signed_float_range(0.0f, 0.1f);
            particle[1] = temp[1] + math_random_signed_float_range(0.0f, 0.1f);
            particle[2] = temp[2] + math_random_signed_float_range(0.0f, 0.1f);
            part_spawn_gravity_fade(particle, &g_zero_vector_l00, 12, 0x808080, work, 32, 0, scale * 210000.0f, scale * 42000.0f, 0.0f, 1);
            FastVecAdd(temp, temp, tracking_delta);
        }
        if (g_level_frame_count_l00 % 10 == 0) {
            part = part_spawn_gravity_fade(obj->position, &g_zero_vector_l00, 25, 0x202080, 0, 32, 0, 2100.0f, 420000.0f, 0.0f, 1);
            if (part) part->texture = *g_part_tex_drifting_l00;
        }
        ref_L00_0041EE58_00(shot_update_and_draw_trail, obj);
        break;
    case 1:
        if (fast_dec_word_timer(&state->timer)) {
            effect_slot_free(state->effect_slot);
            DeleteMoby(obj);
            return;
        }
        ref_L00_0041EE58_00(shot_update_and_draw_trail, obj);
        break;
    }
    if (obj->position[0] < 2.0f || obj->position[0] > 1021.0f ||
        obj->position[1] < 2.0f || obj->position[1] > 1021.0f ||
        obj->position[2] < 2.0f || obj->position[2] > 1021.0f) {
        effect_slot_free(state->effect_slot);
        DeleteMoby(obj);
    }
}
