#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/vector.h"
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
/* UpdateHomingMissile_pal, the PAL copy of UpdateHomingMissile: the same C, where rename part_l00_spawn_spark_burst_3 becomes part_l00_spawn_spark_burst_3_pal; rename weapon_start_health_drain becomes weapon_start_health_drain_pal; rename part_spawn_small_spark_spray becomes part_spawn_small_spark_spray_pal. */
#include "pvars/homing_missile.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/collision.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"

/* Homing missile, the sibling of homing_l00_shot_update_2 (homing_shot_update_2.c). The lead correction
 * and the length call share a tail that jump2 cross-jumps, so FastVecAdd is not the last call
 * of its block, which is what lets a1 be set before a0 for FastVecScale. The store to t on the
 * other arm is dead: it stops gcse propagating t over tracking_delta past the join, which would
 * keep t alive in a saved register. */
extern int moby_is_health_empty(char *);
extern void moby_update_pulsating_scale(char *);
extern void part_l00_spawn_spark_burst_3_pal(void *, int, int);
extern int weapon_start_health_drain_pal(void *, int, int);
extern void part_spawn_small_spark_spray_pal(void *);
/* gfx_add_draw_callback_third in 23 programs, its twin in levels 08, 09, 19 and 30. */
extern void ref_L00_003E2510_00(void *, void *);
extern CollisionHit g_collision_hit_l00;
extern Vec4 g_zero_vector_l00 __attribute__((sda));
extern unsigned char *g_part_tex_ground_effect_l00;
extern unsigned char *g_part_tex_drifting_l00;
extern int g_level_frame_count_l00 __attribute__((sda));
extern char glowing_trail_update[];

/* Per-frame update of the homing missile. It steers toward its target, flies forward, damages what it hits, leaves a smoke trail, then explodes and removes itself (PAL: 50 Hz timings). */
void UpdateHomingMissile_pal(Moby *missile)
{
    float scratch[4], previous[4], delta[4], temp[4];
    unsigned char hit[48];
    float particle[4];
    HomingMissileVars *state = missile->pvars;
    Moby *target;
    TargetInfo *info;
    Particle *p;
    float *tracking_delta;
    float length, speed, scale;
    int work, i;

    if (!save_is_record_value(state->save_record, state->save_index)) {
        effect_slot_free(state->effect_slot);
        DeleteMoby(missile);
        return;
    }
    gravity_get_up_direction(missile->position, scratch, 1);
    qcopy(previous, missile->position);
    target = state->target;
    if (target) {
        if (target->state == MOBY_FREE) goto clear_target;
        if (target->state == MOBY_DELETED || moby_is_health_empty(target)) goto clear_target;
        {
            { float *t = delta;
            FastVecSub(t, state->target->position, missile->position);
            tracking_delta = t;
            info = moby_get_target_info(state->target);
            if (info) {
                FastVecScale(temp, scratch, info->aim_height);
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
    switch (missile->state) {
    case 0:
        part_steer_effect_direction(state->effect_slot, state->velocity, 0);
        FastVecAdd(missile->position, missile->position, state->velocity);
        vec_transform_or_copy(missile->position, missile->position);
        missile->rot[0] = FastAddRotations(missile->rot[0], state->roll_speed);
        missile->rot[1] = FastAddRotations(missile->rot[1], state->pitch_speed);
        missile->rot[2] = FastAddRotations(missile->rot[2], state->yaw_speed);
        moby_update_pulsating_scale(missile);
        *(char **)(hit + 0x10) = missile;
        *(int *)(hit + 0x14) = 0x10000;
        *(float *)(hit + 0x1C) = (&g_weapon_table_l00[(unsigned char)(char)g_item_slot_to_record[ITEM_LANCER]])->damage;
        *(int *)(hit + 0x20) = 1;
        qcopy(hit, state->velocity);
        vec_scale_to_length(hit, hit, 1.0f);
        *(float *)(hit + 0xC) = HIT_PUSH_MARK;
        *(short *)(hit + 0x1A) = (u16)missile->oclass;
        hit[0x18] = 1;
        hit[0x19] = 1;
        if (CollLine(previous, missile->position, 0, g_hero.moby, hit)) {
            if (!g_collision_hit_l00.moby) part_l00_spawn_spark_burst_3_pal(g_collision_hit_l00.point.f, 15, 0);
            else if (*(int *)((char *)g_collision_hit_l00.moby + 0x98)) {
                part_l00_spawn_spark_burst_3_pal(g_collision_hit_l00.point.f, 10, 1);
                weapon_start_health_drain_pal((char *)g_collision_hit_l00.moby, 0x1E, (int)missile->parent);
            }
            PlayMobySound(0, 0, missile);
            missile->state = 1;
            state->target = 0;
            missile->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            state->timer = 5;
        } else if (fast_dec_word_timer(&state->timer)) {
            part_spawn_small_spark_spray_pal(missile->position);
            missile->state = 1;
            state->target = 0;
            missile->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            state->timer = 5;
        }
        work = math_random_int_below(255);
        p = part_spawn_gravity_fade(missile->position, &g_zero_vector_l00, 2, 0x202080, work, 64, 16, 420000.0f, 420000.0f, 0.0f, 1);
        if (p) p->texture = *g_part_tex_ground_effect_l00;
        p = part_spawn_gravity_fade(missile->position, &g_zero_vector_l00, 2, 0x202080, (work + 128) % 255, 64, 16, 420000.0f, 420000.0f, 0.0f, 1);
        if (p) p->texture = *g_part_tex_ground_effect_l00;
        work = (int)delta;
        FastVecSub((void *)work, missile->position, previous);
        FastVecScale((char *)work, (char *)work, 0.2f);
        qcopy(temp, previous);
        tracking_delta = (float *)work;
        for (i = 4; i >= 0; i--) {
            work = math_random_int_below(255);
            scale = math_random_float_range(0.1f, 0.3f);
            particle[0] = temp[0] + math_random_signed_float_range(0.0f, 0.1f);
            particle[1] = temp[1] + math_random_signed_float_range(0.0f, 0.1f);
            particle[2] = temp[2] + math_random_signed_float_range(0.0f, 0.1f);
            part_spawn_gravity_fade(particle, &g_zero_vector_l00, 12, 0x808080, work, 32, 0, scale * 210000.0f, scale * 42000.0f, 0.0f, 1);
            FastVecAdd(temp, temp, tracking_delta);
        }
        if (g_level_frame_count_l00 % 10 == 0) {
            p = part_spawn_gravity_fade(missile->position, &g_zero_vector_l00, 25, 0x202080, 0, 32, 0, 2100.0f, 420000.0f, 0.0f, 1);
            if (p) p->texture = *g_part_tex_drifting_l00;
        }
        ref_L00_003E2510_00(glowing_trail_update, missile);
        break;
    case 1:
        if (fast_dec_word_timer(&state->timer)) {
            effect_slot_free(state->effect_slot);
            DeleteMoby(missile);
            return;
        }
        ref_L00_003E2510_00(glowing_trail_update, missile);
        break;
    }
    if (missile->position[0] < 2.0f || missile->position[0] > 1021.0f ||
        missile->position[1] < 2.0f || missile->position[1] > 1021.0f ||
        missile->position[2] < 2.0f || missile->position[2] > 1021.0f) {
        effect_slot_free(state->effect_slot);
        DeleteMoby(missile);
    }
}
