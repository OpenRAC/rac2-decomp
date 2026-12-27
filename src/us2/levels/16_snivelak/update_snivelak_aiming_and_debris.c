#include "common.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "units.h"
#include "pvars/snivelak_aiming_and_debris.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/collision.h"
#include "globals/particle_template.h"

/* Interfaces as the call sites load them; ignored results stay unqualified.
 * Retail's call to path_follow_points loads a1, f12 and f13 although the callee
 * never reads them, so this caller declares the arguments it really passes. */
extern int snivelak_boss_update(void *);
extern void SetDeathBits_us2(void *, int, int);
extern void *part_create_flash(void *, int, int, int, int, int, int, int, float, int, int);
extern int path_follow_points(void *, void *, float, float);
extern float math_approach_target_with_direction_mode(float *, float *, float, float, float, float, int);
extern int moby_anim_passes_us2(void *, float);
extern void *snivelak_spawn_aimed_shot(void *, void *, void *, int, float);
extern void boss_turret_update(void *);
extern Vec4 g_zero_vector_l16 __attribute__((sda));
extern CollisionHit g_collision_hit_l16 NOT_SDA;
/* Partial view shared with the matched sibling death/debris update. */
extern struct {
    u8 pad000[0x160];
    float strength;
    u8 pad164[4];
    int duration, timer;
    u8 pad170[0x10];
    float damping;
    u8 pad184[4];
    int lifetime;
} D_L16_001B99C0;

/* Both destruction exits are written out. Sched2 still sees DeleteMoby in
 * the debris block, and its extra dependence decides that block's order; jump2
 * then merges the exits, so the early-out branches into the debris tail. */
void UpdateSnivelakAimingAndDebris_us2(Moby *moby)
{
    SnivelakAimingAndDebrisVars *state = moby->pvars;
    float position[4] __attribute__((aligned(16)));
    float aim[4] __attribute__((aligned(16)));
    Moby *child;
    int i, attack;
    float angle, pitch;
    float *pitchField3, *pitchField6, *pitchField7, *pitchField5;
    if (snivelak_boss_update(moby)) {
        DeleteMoby(moby);
        return;
    }
    switch (moby->behavior) {
    case SNIVELAK_CRAFT_IS_CALM:
        if (moby_enters_behavior(moby)) state->timer = math_random_int_range(0, 30);
        if (state->sees_target == 1) {
            if (moby->next_seq != 3) anim_start_blended(moby, 3, 0, 10);
            moby_set_state(moby, SNIVELAK_CRAFT_HOVERS_AND_AIMS, SNIVELAK_CRAFT_FIGHTS);
            if (state->first_part_lost || state->third_part_lost) {
                if (moby->next_seq) anim_start_blended(moby, 0, 0, 10);
                moby_set_state(moby, SNIVELAK_CRAFT_RISES, SNIVELAK_CRAFT_FIGHTS);
            }
            if (state->path != -1) {
                moby_set_state(moby, SNIVELAK_CRAFT_FOLLOWS_PATH, SNIVELAK_CRAFT_FIGHTS);
                if (!state->second_part_lost || state->third_part_lost)
                    if (moby->next_seq) anim_start_blended(moby, 0, 0, 10);
            }
        } else if (state->has_timer && FastDecTimer(&state->timer)) {
            moby_set_state(moby, 2, SNIVELAK_CRAFT_IS_ALERT);
            state->has_timer = 0;
            if (state->call_delay < 300)
                state->call_delay = math_random_int_range(480, 600);
        }
        break;
    case SNIVELAK_CRAFT_IS_ALERT:
        if (state->sees_target == 1 || state->sees_target_2 == 1)
            moby_set_state(moby, SNIVELAK_CRAFT_HOVERS_AND_AIMS, SNIVELAK_CRAFT_FIGHTS);
        break;
    case SNIVELAK_CRAFT_FIGHTS:
        if (state->sees_target == 1) break;
        if (state->sees_target_2 != 1 && moby->state != SNIVELAK_CRAFT_RISES && moby->state != SNIVELAK_CRAFT_FOLLOWS_PATH) {
            moby_set_state(moby, 1, SNIVELAK_CRAFT_IS_CALM);
            if (moby->next_seq) anim_start_blended(moby, 0, 0, 10);
            state->call_delay = math_random_int_range(580, 600);
        }
        break;
    case SNIVELAK_CRAFT_WAS_HIT:
        if (state->info.health <= 0.0f) {
            SetDeathBits_us2(moby, 0, 3);
            for (i = 0; i < 5; i++) {
                vec_random_direction(position, PER_SEC(8), PER_SEC(12));
                position[2] = math_fabs(position[2]);
                position[2] *= 2.5f;
                FastVecAdd(position, position, &g_zero_vector_l16);
                child = cam_moby_create(moby, 1, moby->oclass, i,
                    moby->position, moby->rot, position, 255, 30.0f, 15.0f);
                child->update = moby_fade_out_update;
            }
            PlayMobySound(0, 0, moby);
            part_create_flash(moby->position, 0, 15, 10, 10, 10, 15, 1, 2.0f, 1, 1);
            part_create_flash(moby->position, 0, 15, 10, 10, 10, 15, 1, 1.0f, 1, 1);
            g_camera_l16.damping = 0.1f;
            g_camera_l16.lifetime = 90;
            g_camera_l16.strength = 0.2f;
            g_camera_l16.duration = 60;
            g_camera_l16.timer = 0;
            DeleteMoby(state->created);
            position[0] = math_random_signed_float_range(0.5f, 4.0f) * PER_SEC(1);
            position[1] = math_random_signed_float_range(0.0f, 4.0f) * PER_SEC(1);
            position[2] = math_random_float_range(7.0f, 9.0f) * PER_SEC(1);
            position[2] = math_fabs(position[2]);
            position[2] += position[2];
            FastVecAdd(position, position, &g_zero_vector_l16);
            child = cam_moby_create(moby, 3, 0xecb, 0, moby->position,
                moby->rot, position, 255, 180.0f, 25.0f);
            moby_copy_hero_light(child);
            DeleteMoby(moby);
            return;
        }
        if (!(moby->anim_flags & MOBY_ANIM_ENDED)) break;
        state->frames = 0;
        state->idle_frames = 0;
        if (state->sees_target == 1) {
            if (moby->next_seq != 3) anim_start_blended(moby, 3, 0, 10);
            moby_set_state(moby, SNIVELAK_CRAFT_HOVERS_AND_AIMS, SNIVELAK_CRAFT_FIGHTS);
            if (state->first_zone != -1) moby_set_state(moby, SNIVELAK_CRAFT_FLIES_TO_FIRST_ZONE, -1);
        } else {
            moby_set_state(moby, 2, SNIVELAK_CRAFT_IS_ALERT);
            if (moby->next_seq) anim_start_blended(moby, 0, 0, 10);
            state->call_delay = math_random_int_range(580, 600);
        }
        if (state->third_part_lost) {
            moby_set_state(moby, SNIVELAK_CRAFT_RISES, SNIVELAK_CRAFT_FIGHTS);
            if (moby->next_seq) anim_start_blended(moby, 0, 0, 10);
        }
        break;
    }
    attack = moby->state;
    switch (attack) {
    case 1:
    case 2:
        break;
    case 3:
        if (!state->third_part_lost)
            moby_start_effect_from_entry(moby, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                g_hero.motion.pos[1] - moby->position[1]));
        if (path_follow_points(moby, moby->position, 0.0f, 0.0f)) {
            if (state->first_zone != -1) {
                moby_set_state(moby, SNIVELAK_CRAFT_FLIES_TO_FIRST_ZONE, -1);
                if (moby->next_seq != 3) anim_start_blended(moby, 3, 0, 10);
            } else {
                moby_set_state(moby, SNIVELAK_CRAFT_HOVERS_AND_AIMS, -1);
                if (moby->next_seq != 3) anim_start_blended(moby, 3, 0, 10);
            }
            if (state->first_part_lost || state->third_part_lost) {
                if (moby->next_seq) anim_start_blended(moby, 0, 0, 10);
                moby_set_state(moby, SNIVELAK_CRAFT_RISES, SNIVELAK_CRAFT_FIGHTS);
                state->highest_z = moby->position[2] + 260.0f;
            }
        }
        if (!state->third_part_lost) {
            pitchField3 = &moby->rot[1];
            pitch = fast_arc_tan(vec_distance_xy(moby->position, g_hero.moby->position),
                g_hero.moby->position[2] - moby->position[2]);
            math_approach_target_with_direction_mode(pitchField3, (float *)(&state->pitch_velocity),
                -pitch, DEG(0.2f), DEG(0.2f), PER_SEC(DEG(720)), 0);
        }
        if (!moby_anim_passes_us2(moby, 1.5f)) break;
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]);
        if (!(FastDiffRots(moby->rot[2], angle) < DEG(90))) break;
        moby_transform_joint_to_world(moby, 2, position);
        FastVecSub(aim, g_hero.motion.body_center, position);
        vec_scale_to_length(aim, aim, PER_SEC(50));
        snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        moby_transform_joint_to_world(moby, 3, position);
        FastVecSub(aim, g_hero.motion.body_center, position);
        vec_scale_to_length(aim, aim, PER_SEC(50));
        snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        break;
    case 6:
        moby_start_effect_from_entry(moby, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]));
        if (path_check_entry_for_moby(moby, state->first_zone) &&
            state->second_zone != -1) moby_set_state(moby, SNIVELAK_CRAFT_FLIES_TO_SECOND_ZONE, -1);
        pitchField6 = &moby->rot[1];
        pitch = fast_arc_tan(vec_distance_xy(moby->position, g_hero.moby->position),
            g_hero.moby->position[2] - moby->position[2]);
        math_approach_target_with_direction_mode(pitchField6, (float *)(&state->pitch_velocity),
            -pitch, DEG(0.2f), DEG(0.2f), PER_SEC(DEG(720)), 0);
        if (!moby_anim_passes_us2(moby, 1.5f)) break;
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]);
        if (!(FastDiffRots(moby->rot[2], angle) < DEG(90))) break;
        moby_transform_joint_to_world(moby, 2, position);
        FastVecSub(aim, g_hero.motion.body_center, position);
        vec_scale_to_length(aim, aim, PER_SEC(50));
        if (!CollLine(position, g_hero.motion.body_center, 0, moby, 0)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        } else if ((u8 *)g_collision_hit_l16.moby && ((u8 *)g_collision_hit_l16.moby == g_hero.moby ||
                   g_collision_hit_l16.moby->oclass != MOBY_CLASS_ATTACK_COPTER)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        }
        moby_transform_joint_to_world(moby, 3, position);
        FastVecSub(aim, g_hero.motion.body_center, position);
        vec_scale_to_length(aim, aim, PER_SEC(50));
        if (!CollLine(position, g_hero.motion.body_center, 0, moby, 0)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        } else if ((u8 *)g_collision_hit_l16.moby && ((u8 *)g_collision_hit_l16.moby == g_hero.moby ||
                   g_collision_hit_l16.moby->oclass != MOBY_CLASS_ATTACK_COPTER)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        }
        break;
    case 7:
        moby_start_effect_from_entry(moby, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]));
        if (path_check_entry_for_moby(moby, state->second_zone) &&
            state->first_zone != -1) moby_set_state(moby, SNIVELAK_CRAFT_FLIES_TO_FIRST_ZONE, -1);
        pitchField7 = &moby->rot[1];
        pitch = fast_arc_tan(vec_distance_xy(moby->position, g_hero.moby->position),
            g_hero.moby->position[2] - moby->position[2]);
        math_approach_target_with_direction_mode(pitchField7, (float *)(&state->pitch_velocity),
            -pitch, DEG(0.2f), DEG(0.2f), PER_SEC(DEG(720)), 0);
        if (!moby_anim_passes_us2(moby, 1.5f)) break;
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]);
        if (!(FastDiffRots(moby->rot[2], angle) < DEG(90))) break;
        moby_transform_joint_to_world(moby, 2, position);
        FastVecSub(aim, g_hero.motion.body_center, position);
        vec_scale_to_length(aim, aim, PER_SEC(50));
        if (!CollLine(position, g_hero.motion.body_center, 0, moby, 0)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        } else if ((u8 *)g_collision_hit_l16.moby && ((u8 *)g_collision_hit_l16.moby == g_hero.moby ||
                   g_collision_hit_l16.moby->oclass != MOBY_CLASS_ATTACK_COPTER)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        }
        moby_transform_joint_to_world(moby, 3, position);
        FastVecSub(aim, g_hero.motion.body_center, position);
        vec_scale_to_length(aim, aim, PER_SEC(50));
        if (!CollLine(position, g_hero.motion.body_center, 0, moby, 0)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        } else if ((u8 *)g_collision_hit_l16.moby && ((u8 *)g_collision_hit_l16.moby == g_hero.moby ||
                   g_collision_hit_l16.moby->oclass != MOBY_CLASS_ATTACK_COPTER)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        }
        break;
    case 4:
        math_step_value_toward_target(&moby->position[2], (float *)(&state->rise_velocity),
            state->highest_z, 0.0125f, PER_SEC_SQ(10), PER_SEC(4));
        if (!(state->highest_z - moby->position[2] < 0.3f) ||
            state->third_part_lost) break;
        if (moby->next_seq != 3) anim_start_blended(moby, 3, 0, 10);
        moby_set_state(moby, SNIVELAK_CRAFT_HOVERS_AND_AIMS, -1);
        if (state->first_zone != -1) moby_set_state(moby, SNIVELAK_CRAFT_FLIES_TO_FIRST_ZONE, -1);
        break;
    case 5:
        moby_start_effect_from_entry(moby, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]));
        pitchField5 = &moby->rot[1];
        pitch = fast_arc_tan(vec_distance_xy(moby->position, g_hero.moby->position),
            g_hero.moby->position[2] - moby->position[2]);
        math_approach_target_with_direction_mode(pitchField5, (float *)(&state->pitch_velocity),
            -pitch, DEG(0.2f), DEG(0.2f), PER_SEC(DEG(720)), 0);
        if (!moby_anim_passes_us2(moby, 1.5f)) break;
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]);
        if (!(FastDiffRots(moby->rot[2], angle) < DEG(90))) break;
        moby_transform_joint_to_world(moby, 2, position);
        FastVecSub(aim, g_hero.motion.body_center, position);
        vec_scale_to_length(aim, aim, PER_SEC(50));
        if (!CollLine(position, g_hero.motion.body_center, 0, moby, 0)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        } else if ((u8 *)g_collision_hit_l16.moby && ((u8 *)g_collision_hit_l16.moby == g_hero.moby ||
                   g_collision_hit_l16.moby->oclass != MOBY_CLASS_ATTACK_COPTER)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        }
        moby_transform_joint_to_world(moby, 3, position);
        FastVecSub(aim, g_hero.motion.body_center, position);
        vec_scale_to_length(aim, aim, PER_SEC(50));
        if (!CollLine(position, g_hero.motion.body_center, 0, moby, 0)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        } else if ((u8 *)g_collision_hit_l16.moby && ((u8 *)g_collision_hit_l16.moby == g_hero.moby ||
                   g_collision_hit_l16.moby->oclass != MOBY_CLASS_ATTACK_COPTER)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        }
        break;
    }
    if ((unsigned int)moby->state - 6 < 2) {
        if (moby->seq == 3) {
            if (++state->frames > 240) {
                if (moby->next_seq) anim_start_blended(moby, 0, 0, 10);
                state->frames = 0;
            }
        } else if (!moby->seq && ++state->idle_frames > 60) {
            if (moby->next_seq != 3) anim_start_blended(moby, 3, 0, 10);
            state->idle_frames = 0;
        }
    }
    boss_turret_update(moby);
}
