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

/* UpdateHomingMissile_pal, the PAL copy of UpdateHomingMissile: the same C, where rename part_spawn_spark_burst_3_l00 becomes part_spawn_spark_burst_3_l00_pal; rename weapon_start_health_drain becomes weapon_start_health_drain_pal; rename part_spawn_small_spark_spray becomes part_spawn_small_spark_spray_pal. */
#include "pvars/homing_missile.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/collision.h"
#include "structs/hit_info.h"
#include "game/particles.h"
#include "enums/item_id.h"

/* Homing missile, the sibling of homing_shot_update_2_l00 (homing_shot_update_2.c). The lead correction
 * and the length call share a tail that jump2 cross-jumps, so FastVecAdd is not the last call
 * of its block, which is what lets a1 be set before a0 for FastVecScale. The store to t on the
 * other arm is dead: it stops gcse propagating t over tracking_delta past the join, which would
 * keep t alive in a saved register. */
extern void part_spawn_spark_burst_3_l00_pal(void *, int, int);
extern int weapon_start_health_drain_pal(void *, int, int);
extern void part_spawn_small_spark_spray_pal(void *);
/* gfx_add_draw_callback_third in 23 programs, its twin in levels 08, 09, 19 and 30. */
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
    HitInfo damage_info;
    float particle[4];
    HomingMissileVars *vars = missile->pvars;
    Moby *target;
    TargetInfo *info;
    Particle *effect;
    float *tracking_delta;
    float length, speed, scale;
    int random_value, i;

    if (!save_is_record_value(vars->save_record, vars->save_index)) {
        effect_slot_free(vars->effect_slot);
        DeleteMoby(missile);
        return;
    }
    gravity_get_up_direction(missile->position, scratch, 1);
    qcopy(previous, missile->position);
    target = vars->target;
    if (target) {
        if (target->state == MOBY_FREE) goto clear_target;
        if (target->state == MOBY_DELETED || moby_is_health_empty(target)) goto clear_target;
        {
            { float *t = delta;
            FastVecSub(t, vars->target->position, missile->position);
            tracking_delta = t;
            info = moby_get_target_info(vars->target);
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
                speed = vars->velocity[3];
                FastVecScale(vars->velocity, tracking_delta, speed / length);
                vars->velocity[3] = speed;
            }
        }
    }
    goto target_done;
clear_target:
    vars->target = 0;
target_done:
    switch (missile->state) {
    case 0:
        part_steer_effect_direction(vars->effect_slot, vars->velocity, 0);
        FastVecAdd(missile->position, missile->position, vars->velocity);
        vec_transform_or_copy(missile->position, missile->position);
        missile->rot[0] = FastAddRotations(missile->rot[0], vars->roll_speed);
        missile->rot[1] = FastAddRotations(missile->rot[1], vars->pitch_speed);
        missile->rot[2] = FastAddRotations(missile->rot[2], vars->yaw_speed);
        moby_update_pulsating_scale(missile);
        damage_info.source = missile;
        damage_info.flags = 0x10000;
        damage_info.damage = (&g_weapon_table_l00[(unsigned char)(char)g_item_slot_to_record[ITEM_LANCER]])->damage;
        damage_info.has_push = 1;
        qcopy(&damage_info, vars->velocity);
        vec_scale_to_length(&damage_info, &damage_info, 1.0f);
        damage_info.push.f[3] = HIT_PUSH_MARK;
        damage_info.source_class = (u16)missile->oclass;
        damage_info.kind = 1;
        damage_info.strength = 1;
        if (CollLine(previous, missile->position, 0, g_hero.moby, &damage_info)) {
            if (!g_collision_hit_l00.moby) part_spawn_spark_burst_3_l00_pal(g_collision_hit_l00.point.f, 15, 0);
            else if (g_collision_hit_l00.moby->collision) {
                part_spawn_spark_burst_3_l00_pal(g_collision_hit_l00.point.f, 10, 1);
                weapon_start_health_drain_pal(g_collision_hit_l00.moby, 0x1E, (int)missile->parent);
            }
            PlayMobySound(0, 0, missile);
            missile->state = 1;
            vars->target = 0;
            missile->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            vars->timer = 5;
        } else if (fast_dec_word_timer(&vars->timer)) {
            part_spawn_small_spark_spray_pal(missile->position);
            missile->state = 1;
            vars->target = 0;
            missile->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            vars->timer = 5;
        }
        random_value = math_random_int_below(255);
        effect = part_spawn_gravity_fade(missile->position, &g_zero_vector_l00, 2, 0x202080, random_value, 64, 16, 420000.0f, 420000.0f, 0.0f, 1);
        if (effect) effect->texture = *g_part_tex_ground_effect_l00;
        effect = part_spawn_gravity_fade(missile->position, &g_zero_vector_l00, 2, 0x202080, (random_value + 128) % 255, 64, 16, 420000.0f, 420000.0f, 0.0f, 1);
        if (effect) effect->texture = *g_part_tex_ground_effect_l00;
        random_value = (int)delta;
        FastVecSub((void *)random_value, missile->position, previous);
        FastVecScale((char *)random_value, (char *)random_value, 0.2f);
        qcopy(temp, previous);
        tracking_delta = (float *)random_value;
        for (i = 4; i >= 0; i--) {
            random_value = math_random_int_below(255);
            scale = math_random_float_range(0.1f, 0.3f);
            particle[0] = temp[0] + math_random_signed_float_range(0.0f, 0.1f);
            particle[1] = temp[1] + math_random_signed_float_range(0.0f, 0.1f);
            particle[2] = temp[2] + math_random_signed_float_range(0.0f, 0.1f);
            part_spawn_gravity_fade(particle, &g_zero_vector_l00, 12, 0x808080, random_value, 32, 0, scale * 210000.0f, scale * 42000.0f, 0.0f, 1);
            FastVecAdd(temp, temp, tracking_delta);
        }
        if (g_level_frame_count_l00 % 10 == 0) {
            effect = part_spawn_gravity_fade(missile->position, &g_zero_vector_l00, 25, 0x202080, 0, 32, 0, 2100.0f, 420000.0f, 0.0f, 1);
            if (effect) effect->texture = *g_part_tex_drifting_l00;
        }
        gfx_register_overlay_draw_callback(glowing_trail_update, missile);
        break;
    case 1:
        if (fast_dec_word_timer(&vars->timer)) {
            effect_slot_free(vars->effect_slot);
            DeleteMoby(missile);
            return;
        }
        gfx_register_overlay_draw_callback(glowing_trail_update, missile);
        break;
    }
    if (missile->position[0] < 2.0f || missile->position[0] > 1021.0f ||
        missile->position[1] < 2.0f || missile->position[1] > 1021.0f ||
        missile->position[2] < 2.0f || missile->position[2] > 1021.0f) {
        effect_slot_free(vars->effect_slot);
        DeleteMoby(missile);
    }
}
