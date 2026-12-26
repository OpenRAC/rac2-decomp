#include "include_asm.h"

#include "common.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/collision.h"
#include "structs/moby.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
extern void gravity_get_up_direction(char *, void *, int);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern float FastArcSin(float);
extern float g_camera_l00_position[4];
typedef struct TuningA4A8 { char pad[0x70]; float damage; char tail[0x6c]; } TuningA4A8;
extern SoundVoices g_sound_state;
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_l00_table[];
extern char g_shot_history_points[];
extern unsigned short g_homing_moby_index_list[] MACRO_ADDR;
extern CollisionHit g_collision_result;
extern void *g_active_tether_object MACRO_ADDR;
extern float *moby_get_private_value_0(void *);
extern int PlayMobySound(int, int, void *);
extern void snd_stop_voice(int);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern float FastVecLength(void *);
extern float FastSin(float);
extern float math_fabs(float);
extern void math_build_axis_angle_quat(void *, void *, float);
extern void vec_rotate_by_quaternion(void *, void *, void *);
extern float FastAddRotations(float, float);
extern void part_steer_effect_direction(int, void *, int);
extern void table_clear_entry_flag(int);
extern void vec_transform_or_copy(void *, void *);
extern void RemoveMobyFromIndexList(void *, void *);
extern void moby_get_offset_point(void *, void *);
extern void moby_draw_glow_beam(void *);
extern void ref_L00_0040A4A8_00(void (*)(void *), void *);
extern void line_particles_spawn_pal(void *, void *);
extern int CollLine(void *, void *, int, void *, void *);
extern int math_random_int_below(int);
extern float coll_probe_ground_height_below(void *, int, float);
extern void *parented_explosion_spawn_pal(void *, float, int, int, int, int, int, int, int, int, int, int, void *);
extern void shot_draw_impact_beam(void *, void *, void *);
extern void DeleteMoby(void *);
extern int FastDecTimer(void *);
extern float vec_distance_xy(void *, void *);
typedef struct ProjectileStateA4A8 {
    float last_target[3];
    void *owner;
    Moby *target;
    float height, speed, yaw, spin_speed;
    short life;
    unsigned char homing, age;
    float spin;
    int history_index;
    float forward[4], target_offset[4];
    int sound, handle;
} ProjectileStateA4A8;

/* Per-frame update for a homing shot (moby class 3799). It steers toward its target, leaves a trail, and blows up when it hits something, leaves the map or runs out of time. (PAL: 50 Hz timings) */
void homing_l00_shot_update_3_pal(Moby *object)
{
    float old[4] __attribute__((aligned(16)));
    float up[4] __attribute__((aligned(16)));
    float target_position[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float desired[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    union { HitInfo record; float v[3][4]; } scratch __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float normal[4] __attribute__((aligned(16)));
    void *hit_object = 0;
    ProjectileStateA4A8 *state = object->pvars;
    Moby *target = state->target;
    float *health;
    float length, distance, angle, turn;
    int target_status;
    char *history;
    int i, explode;

    qcopy(old, object->position);
    gravity_get_up_direction((char *)object->position, up, 1);
    {
        VoicePoolRow *sound = VOICE_ROW(state->sound);
        if (sound->voice.moby != object || sound->voice.state == VOICE_FREE)
            state->sound = PlayMobySound(1, 4, object);
    }
    {
        if (target != 0) {
            health = moby_get_private_value_0(target);
            target_status = (unsigned char)(signed char)target->state;
            if (target_status == 0xfe) goto target_lost;
            if (target_status == 0xfd) goto target_lost;
            if (health != 0 && *health <= 0.0f) {
            target_lost:
                state->target = 0;
                target = 0;
            } else {
                qcopy(target_position, target->position);
                FastVecScale(step, up, state->height);
                FastVecAdd(target_position, target_position, step);
            }
        }
        if (target != 0 && state->life < 296 && (signed char)target->state >= 0 && state->homing != 0) {
            step[0] = state->last_target[0];
            step[1] = state->last_target[1];
            step[2] = state->last_target[2];
            step[3] = 0.0f;
            FastVecSub(delta, target_position, step);
            length = FastVecLength(delta);
            FastVecAdd(desired, target_position, state->target_offset);
            FastVecSub(direction, object->position, desired);
            distance = FastVecLength(direction);
            if (distance != 0.0f) {
                angle = FastVecDot(direction, delta) / distance;
                angle = 1.5707963705f - FastArcSin(angle);
                FastVecCross(scratch.v[0], delta, direction);
                FastVecCross(scratch.v[1], delta, scratch.v[0]);
                if (FastVecDot(direction, scratch.v[1]) < 0.0f)
                    angle = -angle;
                turn = length / state->speed;
                turn *= FastSin(angle);
                while (turn > 1.0f) turn -= 1.0f;
                while (turn < -1.0f) turn += 1.0f;
                angle = FastArcSin(turn);
                FastVecScale(direction, direction, -1.0f);
                vec_scale_to_length(direction, direction, 1.0f);
                if (math_fabs(angle) > 0.00001f) {
                    vec_scale_to_length(scratch.v[2], scratch.v[0], 1.0f);
                    math_build_axis_angle_quat(scratch.v[2], scratch.v[2], angle);
                    vec_rotate_by_quaternion(object->rot_rows[0], direction, scratch.v[2]);
                    FastVecCross(object->rot_rows[1], object->rot_rows[0], up);
                    vec_scale_to_length(object->rot_rows[1], object->rot_rows[1], 1.0f);
                    FastVecCross(object->rot_rows[2], object->rot_rows[1], object->rot_rows[0]);
                    qcopy(state->forward, object->rot_rows[0]);
                }
            }
        } else {
            part_steer_effect_direction(state->handle, state->forward, 0);
            qcopy(object->rot_rows[0], state->forward);
            FastVecCross(object->rot_rows[1], object->rot_rows[0], up);
            vec_scale_to_length(object->rot_rows[1], object->rot_rows[1], 1.0f);
            FastVecCross(object->rot_rows[2], object->rot_rows[1], object->rot_rows[0]);
        }
        if (target != 0) {
            state->last_target[0] = target_position[0];
            state->last_target[1] = target_position[1];
            state->last_target[2] = target_position[2];
        }
        if (math_fabs(state->yaw) > 0.0021f) {
            qcopy(step, object->rot_rows[0]);
            math_build_axis_angle_quat(delta, object->rot_rows[1], state->yaw * 0.017453294f);
            vec_rotate_by_quaternion(object->rot_rows[0], object->rot_rows[0], delta);
            vec_rotate_by_quaternion(object->rot_rows[2], object->rot_rows[2], delta);
            math_build_axis_angle_quat(delta, step, state->spin);
            vec_rotate_by_quaternion(object->rot_rows[0], object->rot_rows[0], delta);
            vec_rotate_by_quaternion(object->rot_rows[1], object->rot_rows[1], delta);
            vec_rotate_by_quaternion(object->rot_rows[2], object->rot_rows[2], delta);
            math_build_axis_angle_quat(delta, object->rot_rows[0], state->spin);
            vec_rotate_by_quaternion(object->rot_rows[1], object->rot_rows[1], delta);
            vec_rotate_by_quaternion(object->rot_rows[2], object->rot_rows[2], delta);
            state->spin = FastAddRotations(state->spin, state->spin_speed * 0.017453294f);
        }
        object->rot_rows[0][3] = object->rot_rows[1][3] = object->rot_rows[2][3] = 0.0f;
        FastVecScale(step, object->rot_rows[0], state->speed);
        FastVecAdd(object->position, object->position, step);
        vec_transform_or_copy(object->position, object->position);
        if (object->position[0] < 2.0f || object->position[0] > 1021.0f ||
            object->position[1] < 2.0f || object->position[1] > 1021.0f ||
            object->position[2] < 2.0f || object->position[2] > 1021.0f) {
            RemoveMobyFromIndexList(object, g_homing_moby_index_list);
            DeleteMoby(object);
        } else {
            moby_get_offset_point(object, delta);
            history = g_shot_history_points + state->history_index * 0x40;
            for (i = 3; i > 0; i--) qcopy(history + i * 16, history + (i - 1) * 16);
            qcopy(history, delta);
            if (++state->age >= 4)
                ref_L00_0040A4A8_00(moby_draw_glow_beam, object);
            line_particles_spawn_pal(object, old);
            qcopy(desired, object->position);
            FastVecScale(direction, up, -0.3f);
            FastVecAdd(direction, object->position, direction);
            if (CollLine(desired, direction, 2, 0, 0)) {
                FastVecScale(desired, up, 0.3f);
                FastVecAdd(object->position, g_collision_result.point.f, desired);
            }
            {
                int settings_index = g_item_slot_to_record[ITEM_RYNO_II];
                TuningA4A8 *settings = (TuningA4A8 *)&g_weapon_l00_table[settings_index].is_weapon;
                scratch.record.damage = settings->damage;
            }
            scratch.record.flags = 0x830000;
            scratch.record.source = object;
            scratch.record.has_push = 1;
            qcopy(((float *)scratch.record.push.i), step);
            vec_scale_to_length(((float *)scratch.record.push.i), ((float *)scratch.record.push.i), 1.0f);
            scratch.record.push.f[3] = HIT_PUSH_MARK;
            scratch.record.kind = 3;
            scratch.record.strength = 1;
            scratch.record.source_class = (unsigned short)object->oclass;
            if (CollLine(old, object->position, 0, g_hero.moby, &scratch.record)) {
                if ((void *)g_collision_result.moby != 0) {
                    if ((void *)g_collision_result.moby != g_hero.moby &&
                        (void *)g_collision_result.moby != state->owner) {
                        object->command = 2;
                        qcopy(object->position, g_collision_result.point.f);
                        hit_object = object;
                    }
                } else if (g_collision_result.surface > 0) {
                    object->command = 1;
                    qcopy(object->position, g_collision_result.point.f);
                }
            }
            if (object->command != 0) {
                {
                    int sound_index = state->sound;
                    if (sound_index != -1) {
                        VoicePoolRow *sound = VOICE_ROW(sound_index);
                        if (sound->voice.moby == object && sound->voice.state != VOICE_FREE) snd_stop_voice(sound_index);
                    }
                }
                state->sound = -1;
                PlayMobySound(0, 0, object);
                qcopy(object->position, g_collision_result.point.f);
                gravity_get_up_direction((char *)object->position, axis, 1);
                explode = 1;
                if ((void *)g_collision_result.moby != 0 && g_collision_result.surface <= 0) {
                    FastVecSub(normal, g_camera_l00_position, object->position);
                    vec_scale_to_length(normal, normal, 1.0f);
                } else {
                    vec_scale_to_length(normal, g_collision_result.normal.f, 1.0f);
                    if (math_fabs(FastVecDot(normal, axis)) >= 0.1f) explode = 0;
                }
                if (explode) coll_probe_ground_height_below(object->position, 0, 0.5f);
                {
                    int draw_effect = math_random_int_below(5) == 0;
                    parented_explosion_spawn_pal(object->position, 0.5f, 1, 15, 0, 0, 8, 15, 0, 1, 0, draw_effect, g_active_tether_object);
                }
                shot_draw_impact_beam(object, axis, hit_object);
                RemoveMobyFromIndexList(object, g_homing_moby_index_list);
                table_clear_entry_flag(state->handle);
                DeleteMoby(object);
            } else if (FastDecTimer(&state->life) || vec_distance_xy(object->position, g_hero.motion.pos) > 60.0f) {
                {
                    int sound_index = state->sound;
                    if (sound_index != -1) {
                        VoicePoolRow *sound = VOICE_ROW(sound_index);
                        if (sound->voice.moby == object && sound->voice.state != VOICE_FREE) snd_stop_voice(sound_index);
                    }
                }
                state->sound = -1;
                RemoveMobyFromIndexList(object, g_homing_moby_index_list);
                table_clear_entry_flag(state->handle);
                DeleteMoby(object);
            }
        }
    }
}
