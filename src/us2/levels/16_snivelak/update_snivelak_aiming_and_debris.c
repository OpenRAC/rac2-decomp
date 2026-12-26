#include "common.h"
#include "pvars/snivelak_aiming_and_debris.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* Interfaces as the call sites load them; ignored results stay unqualified.
 * Retail's call to func_L16_00404E40 loads a1, f12 and f13 although the callee
 * never reads them, so this caller declares the arguments it really passes. */
extern int snivelak_boss_update(void *), flag_set_second_pending(void *);
extern int math_random_int_range(int, int), FastDecTimer(short *);
extern void anim_start_blended(void *, int, int, int), moby_set_state(void *, int, int);
extern void SetDeathBits_us2(void *, int, int), vec_random_direction(void *, float, float);
extern float math_fabs(float), math_random_signed_float_range(float, float), math_random_float_range(float, float);
extern void FastVecAdd(void *, void *, void *), FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern u8 *cam_moby_create(void *, int, int, int, void *, void *, void *, u8, float, float);
extern void moby_fade_out_update(void *), hero_copy_field_to_moby(void *), DeleteMoby(void *);
extern int PlayMobySound(int, int, void *);
extern void *part_create_flash(void *, int, int, int, int, int, int, int, float, int, int);
extern int moby_start_effect_from_entry(int, float), path_check_entry_for_moby(char *, int);
extern int path_follow_points(void *, void *, float, float);
extern float fast_arc_tan(float, float), vec_distance_xy(void *, void *), FastDiffRots(float, float);
extern float math_approach_target_with_direction_mode(float *, float *, float, float, float, float, int);
extern int math_is_value_within_step_us2(void *, float);
extern void *snivelak_spawn_aimed_shot(void *, void *, void *, int, float);
extern int CollLine(void *, void *, int, void *, void *);
extern float math_step_value_toward_target(float *, float *, float, float, float, float);
extern void boss_turret_update(void *);
extern float g_particle_template[4] __attribute__((sda));
extern u8 *g_aim_target_moby NOT_SDA;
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

/* Both destruction exits are written out. Sched2 still sees func_0029F338 in
 * the debris block, and its extra dependence decides that block's order; jump2
 * then merges the exits, so the early-out branches into the debris tail. */
void UpdateSnivelakAimingAndDebris_us2(Moby *moby)
{
    SnivelakAimingAndDebrisVars *state = moby->pvars;
    float position[4] __attribute__((aligned(16)));
    float aim[4] __attribute__((aligned(16)));
    u8 *child;
    int i, attack;
    float angle, pitch;
    float *pitchField3, *pitchField6, *pitchField7, *pitchField5;
    if (snivelak_boss_update(moby)) {
        DeleteMoby(moby);
        return;
    }
    switch (moby->behavior) {
    case 0:
        if (flag_set_second_pending(moby)) state->timer = math_random_int_range(0, 30);
        if (state->sees_target == 1) {
            if (moby->next_seq != 3) anim_start_blended(moby, 3, 0, 10);
            moby_set_state(moby, 5, 2);
            if (state->first_part_lost || state->third_part_lost) {
                if (moby->next_seq) anim_start_blended(moby, 0, 0, 10);
                moby_set_state(moby, 4, 2);
            }
            if (state->path != -1) {
                moby_set_state(moby, 3, 2);
                if (!state->second_part_lost || state->third_part_lost)
                    if (moby->next_seq) anim_start_blended(moby, 0, 0, 10);
            }
        } else if (state->has_timer && FastDecTimer((short *)&state->timer)) {
            moby_set_state(moby, 2, 1);
            state->has_timer = 0;
            if (state->call_delay < 300)
                state->call_delay = math_random_int_range(480, 600);
        }
        break;
    case 1:
        if (state->sees_target == 1 || state->sees_target_2 == 1)
            moby_set_state(moby, 5, 2);
        break;
    case 2:
        if (state->sees_target == 1) break;
        if (state->sees_target_2 != 1 && moby->state != 4 && moby->state != 3) {
            moby_set_state(moby, 1, 0);
            if (moby->next_seq) anim_start_blended(moby, 0, 0, 10);
            state->call_delay = math_random_int_range(580, 600);
        }
        break;
    case 3:
        if (state->info.health <= 0.0f) {
            SetDeathBits_us2(moby, 0, 3);
            for (i = 0; i < 5; i++) {
                vec_random_direction(position, 0.13333334f, 0.20000002f);
                position[2] = math_fabs(position[2]);
                position[2] *= 2.5f;
                FastVecAdd(position, position, g_particle_template);
                child = cam_moby_create(moby, 1, moby->oclass, i,
                    moby->position, moby->rot, position, 255, 30.0f, 15.0f);
                *(void (**)(void *))(child + 0x64) = moby_fade_out_update;
            }
            PlayMobySound(0, 0, moby);
            part_create_flash(moby->position, 0, 15, 10, 10, 10, 15, 1, 2.0f, 1, 1);
            part_create_flash(moby->position, 0, 15, 10, 10, 10, 15, 1, 1.0f, 1, 1);
            g_camera_l16_state.damping = 0.1f;
            g_camera_l16_state.lifetime = 90;
            g_camera_l16_state.strength = 0.2f;
            g_camera_l16_state.duration = 60;
            g_camera_l16_state.timer = 0;
            DeleteMoby(state->created);
            position[0] = math_random_signed_float_range(0.5f, 4.0f) * 0.016666668f;
            position[1] = math_random_signed_float_range(0.0f, 4.0f) * 0.016666668f;
            position[2] = math_random_float_range(7.0f, 9.0f) * 0.016666668f;
            position[2] = math_fabs(position[2]);
            position[2] += position[2];
            FastVecAdd(position, position, g_particle_template);
            child = cam_moby_create(moby, 3, 0xecb, 0, moby->position,
                moby->rot, position, 255, 180.0f, 25.0f);
            hero_copy_field_to_moby(child);
            DeleteMoby(moby);
            return;
        }
        if (!(moby->anim_flags & MOBY_ANIM_ENDED)) break;
        state->frames = 0;
        state->idle_frames = 0;
        if (state->sees_target == 1) {
            if (moby->next_seq != 3) anim_start_blended(moby, 3, 0, 10);
            moby_set_state(moby, 5, 2);
            if (state->first_zone != -1) moby_set_state(moby, 6, -1);
        } else {
            moby_set_state(moby, 2, 1);
            if (moby->next_seq) anim_start_blended(moby, 0, 0, 10);
            state->call_delay = math_random_int_range(580, 600);
        }
        if (state->third_part_lost) {
            moby_set_state(moby, 4, 2);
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
            moby_start_effect_from_entry((int)moby, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                g_hero.motion.pos[1] - moby->position[1]));
        if (path_follow_points(moby, moby->position, 0.0f, 0.0f)) {
            if (state->first_zone != -1) {
                moby_set_state(moby, 6, -1);
                if (moby->next_seq != 3) anim_start_blended(moby, 3, 0, 10);
            } else {
                moby_set_state(moby, 5, -1);
                if (moby->next_seq != 3) anim_start_blended(moby, 3, 0, 10);
            }
            if (state->first_part_lost || state->third_part_lost) {
                if (moby->next_seq) anim_start_blended(moby, 0, 0, 10);
                moby_set_state(moby, 4, 2);
                state->highest_z = moby->position[2] + 260.0f;
            }
        }
        if (!state->third_part_lost) {
            pitchField3 = &moby->rot[1];
            pitch = fast_arc_tan(vec_distance_xy(moby->position, g_hero.moby->position),
                g_hero.moby->position[2] - moby->position[2]);
            math_approach_target_with_direction_mode(pitchField3, (float *)(&state->pitch_velocity),
                -pitch, 0.00349065894f, 0.00349065894f, 0.20943955f, 0);
        }
        if (!math_is_value_within_step_us2(moby, 1.5f)) break;
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]);
        if (!(FastDiffRots(moby->rot[2], angle) < 1.5707965f)) break;
        moby_transform_joint_to_world((char *)moby, 2, (char *)position);
        FastVecSub(aim, g_hero.motion.body_center, position);
        vec_scale_to_length(aim, aim, 0.833333373f);
        snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        moby_transform_joint_to_world((char *)moby, 3, (char *)position);
        FastVecSub(aim, g_hero.motion.body_center, position);
        vec_scale_to_length(aim, aim, 0.833333373f);
        snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        break;
    case 6:
        moby_start_effect_from_entry((int)moby, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]));
        if (path_check_entry_for_moby((char *)moby, state->first_zone) &&
            state->second_zone != -1) moby_set_state(moby, 7, -1);
        pitchField6 = &moby->rot[1];
        pitch = fast_arc_tan(vec_distance_xy(moby->position, g_hero.moby->position),
            g_hero.moby->position[2] - moby->position[2]);
        math_approach_target_with_direction_mode(pitchField6, (float *)(&state->pitch_velocity),
            -pitch, 0.00349065894f, 0.00349065894f, 0.20943955f, 0);
        if (!math_is_value_within_step_us2(moby, 1.5f)) break;
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]);
        if (!(FastDiffRots(moby->rot[2], angle) < 1.5707965f)) break;
        moby_transform_joint_to_world((char *)moby, 2, (char *)position);
        FastVecSub(aim, g_hero.motion.body_center, position);
        vec_scale_to_length(aim, aim, 0.833333373f);
        if (!CollLine(position, g_hero.motion.body_center, 0, moby, 0)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        } else if (g_aim_target_moby && (g_aim_target_moby == g_hero.moby ||
                   *(short *)(g_aim_target_moby + 0xaa) != 0xebb)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        }
        moby_transform_joint_to_world((char *)moby, 3, (char *)position);
        FastVecSub(aim, g_hero.motion.body_center, position);
        vec_scale_to_length(aim, aim, 0.833333373f);
        if (!CollLine(position, g_hero.motion.body_center, 0, moby, 0)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        } else if (g_aim_target_moby && (g_aim_target_moby == g_hero.moby ||
                   *(short *)(g_aim_target_moby + 0xaa) != 0xebb)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        }
        break;
    case 7:
        moby_start_effect_from_entry((int)moby, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]));
        if (path_check_entry_for_moby((char *)moby, state->second_zone) &&
            state->first_zone != -1) moby_set_state(moby, 6, -1);
        pitchField7 = &moby->rot[1];
        pitch = fast_arc_tan(vec_distance_xy(moby->position, g_hero.moby->position),
            g_hero.moby->position[2] - moby->position[2]);
        math_approach_target_with_direction_mode(pitchField7, (float *)(&state->pitch_velocity),
            -pitch, 0.00349065894f, 0.00349065894f, 0.20943955f, 0);
        if (!math_is_value_within_step_us2(moby, 1.5f)) break;
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]);
        if (!(FastDiffRots(moby->rot[2], angle) < 1.5707965f)) break;
        moby_transform_joint_to_world((char *)moby, 2, (char *)position);
        FastVecSub(aim, g_hero.motion.body_center, position);
        vec_scale_to_length(aim, aim, 0.833333373f);
        if (!CollLine(position, g_hero.motion.body_center, 0, moby, 0)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        } else if (g_aim_target_moby && (g_aim_target_moby == g_hero.moby ||
                   *(short *)(g_aim_target_moby + 0xaa) != 0xebb)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        }
        moby_transform_joint_to_world((char *)moby, 3, (char *)position);
        FastVecSub(aim, g_hero.motion.body_center, position);
        vec_scale_to_length(aim, aim, 0.833333373f);
        if (!CollLine(position, g_hero.motion.body_center, 0, moby, 0)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        } else if (g_aim_target_moby && (g_aim_target_moby == g_hero.moby ||
                   *(short *)(g_aim_target_moby + 0xaa) != 0xebb)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        }
        break;
    case 4:
        math_step_value_toward_target(&moby->position[2], (float *)(&state->rise_velocity),
            state->highest_z, 0.0125f, 0.0027777778f, 0.06666667f);
        if (!(state->highest_z - moby->position[2] < 0.3f) ||
            state->third_part_lost) break;
        if (moby->next_seq != 3) anim_start_blended(moby, 3, 0, 10);
        moby_set_state(moby, 5, -1);
        if (state->first_zone != -1) moby_set_state(moby, 6, -1);
        break;
    case 5:
        moby_start_effect_from_entry((int)moby, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]));
        pitchField5 = &moby->rot[1];
        pitch = fast_arc_tan(vec_distance_xy(moby->position, g_hero.moby->position),
            g_hero.moby->position[2] - moby->position[2]);
        math_approach_target_with_direction_mode(pitchField5, (float *)(&state->pitch_velocity),
            -pitch, 0.00349065894f, 0.00349065894f, 0.20943955f, 0);
        if (!math_is_value_within_step_us2(moby, 1.5f)) break;
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]);
        if (!(FastDiffRots(moby->rot[2], angle) < 1.5707965f)) break;
        moby_transform_joint_to_world((char *)moby, 2, (char *)position);
        FastVecSub(aim, g_hero.motion.body_center, position);
        vec_scale_to_length(aim, aim, 0.833333373f);
        if (!CollLine(position, g_hero.motion.body_center, 0, moby, 0)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        } else if (g_aim_target_moby && (g_aim_target_moby == g_hero.moby ||
                   *(short *)(g_aim_target_moby + 0xaa) != 0xebb)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        }
        moby_transform_joint_to_world((char *)moby, 3, (char *)position);
        FastVecSub(aim, g_hero.motion.body_center, position);
        vec_scale_to_length(aim, aim, 0.833333373f);
        if (!CollLine(position, g_hero.motion.body_center, 0, moby, 0)) {
            snivelak_spawn_aimed_shot(moby, aim, position, 0, (float)state->info.damage);
        } else if (g_aim_target_moby && (g_aim_target_moby == g_hero.moby ||
                   *(short *)(g_aim_target_moby + 0xaa) != 0xebb)) {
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
