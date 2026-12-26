#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/render.h"

extern int fast_bsphere_check(void *, float);
extern void lerp_vector(void *, void *, void *, float);
extern float math_wrap_angle_to_pi(float);
extern struct Particle *part_spawn_trailing_spark(void *position, void *velocity, int color, int color_end, int life,
    int has_trail, float size);
/* patrol_drone_update_pal, the PAL copy of patrol_drone_update: the same C, where rename patrol_drone_init becomes patrol_drone_init_pal; rename sub_object_update_turn_ramps becomes sub_object_update_turn_ramps_pal; rename anim_start_blended becomes anim_start_blended_pal; rename SpawnExplosionEffects becomes SpawnExplosionEffects_pal; rename part_spawn_masked_debris becomes part_spawn_masked_debris_pal; rename SetDeathBits becomes SetDeathBits_pal; rename SpawnSpinningSparkParticle becomes part_spawn_spinning_spark_pal; rename dobbo_fire_shots_at_hero becomes dobbo_fire_shots_at_hero_pal; rename part_spawn_joint_sparkles becomes part_spawn_joint_sparkles_pal; swap args at 13775; lit 0.060000002f becomes 0.05f; lit 0.1f becomes 1e+01f. */
#include "pvars/patrol_drone.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The gate suppresses updates between its two height bands. */
typedef struct {
    int state;
    char pad04[8];
    int active;
    char pad10[0x18];
    float low;
    char pad2c[0xC];
    float high;
} DobboUpdateGate;
extern DobboUpdateGate g_dobbo_limits;
extern char g_default_particle_vec[] __attribute__((sda));
extern char *g_patrol_drone_sound_primary __attribute__((sda));
extern char *g_patrol_drone_sound_secondary __attribute__((sda));
extern int g_frame_l09_counter[] __attribute__((sda));
extern char g_collision_l09_hit_point[];
extern char *g_impact_l09_moby_table[];
extern char *g_path_l09_table[];
extern void patrol_drone_init_pal(char *);
extern void gfx_update_color_pulse_table(char *);
extern void child_objects_draw(char *);
extern void record_release_rebuild_effect(char *);
extern void counter_tick_restart_tracks(char *);
extern void group_flag_peers(char *);
extern void dobbo_fire_shots_at_hero_pal(char *);
extern void part_spawn_joint_sparkles_pal(char *);
extern int aim_update_at_target(char *, int);
extern void sub_object_ramp_channels(char *);
extern void path_move_moby_smooth(char *);
extern void sub_object_update_turn_ramps_pal(char *);
extern void moby_rebuild_frame_if_visible(char *);
extern void anim_start_blended_pal(void *, int, int, int);
extern int coll_process_hit(void *, int, int, int, float);
extern float math_spring_float_to_goal(void *, float, void *, float, float, float);
extern int find_nearest_path_point(void *, void *, void *, void *, void *, int, float, float, float);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern void part_spawn_masked_debris_pal(void *, float, int, float, float, void *, float, int);
extern int FastDecTimer(void *);
extern void SetDeathBits_pal(void *, int, int);
extern char *part_spawn_spinning_spark_pal(void *, float, float, float, int, void *, float, int, int);

/* State 1 patrols and picks point_a target (hero or classes 0xCB, 0x76C, 0xEB0), state 2 falls or lands,
 * state 3 chases, state 4 starts breaking up, state 6 is falling debris that vanishes out of
 * bounds and explodes on timeout or contact. */
void patrol_drone_update_pal(Moby *obj)
{
    float point_a[4], point_b[4], previous[4];
    PatrolDroneVars *data = obj->pvars;
    if (g_dobbo_limits.active) {
        if (obj->position[2] < g_dobbo_limits.low && g_dobbo_limits.state == 1) return;
        if (g_dobbo_limits.low < obj->position[2] && g_dobbo_limits.state == 0) return;
        if (g_dobbo_limits.active == 2) {
            if (g_dobbo_limits.high < obj->position[2] && g_dobbo_limits.state == 1) return;
            if (obj->position[2] < g_dobbo_limits.high && g_dobbo_limits.state == 2) return;
        }
    }
    if (obj->state == 0) patrol_drone_init_pal(obj);
    if (data->info.morph == 2) {
        data->drone_flags = 0;
        SetDeathBits_pal(obj, 0, 3);
        DeleteMoby(obj);
        return;
    }
    {
        if (obj->state == 5) {
            gfx_update_color_pulse_table(obj);
            gfx_queue_draw_callback(child_objects_draw, obj);
            return;
        }
        data->drone_flags = 0;
        record_release_rebuild_effect(obj);
        if ((unsigned)(obj->state - 1) < 3) data->is_falling = 0;
        switch (obj->state) {
        case 0: break;
        case 1: {
            int live, count, i;
            obj->glow_color = 0xFFAAAAAA;
            {
                VoicePoolRow *entry = VOICE_ROW(data->sound);
                if ((char *)entry->voice.moby != obj || !entry->voice.state)
                    data->sound = PlayMobySound(g_patrol_drone_sound_primary, 4, obj);
            }
            if (data->is_first_frame) {
                data->is_first_frame = 0;
                moby_set_state(obj, 3, -1);
                {
                    int sound = data->sound;
                    if (sound != -1) {
                        {
                            VoicePoolRow *entry = VOICE_ROW(sound);
                            if ((char *)entry->voice.moby == obj && entry->voice.state) snd_stop_voice(sound);
                        }
                    }
                }
                data->sound = -1;
                {
                    VoicePoolRow *entry = VOICE_ROW(data->sound);
                    if ((char *)entry->voice.moby != obj || !entry->voice.state)
                        data->sound = PlayMobySound(g_patrol_drone_sound_secondary, 4, obj);
                }
                data->life = 500;
            }
            data->unk_422 = 0;
            data->is_falling = 1;
            live = aim_update_at_target(obj, 1);
            sub_object_ramp_channels(obj);
            path_move_moby_smooth(obj);
            sub_object_update_turn_ramps_pal(obj);
            if (live) {
                lerp_vector(point_a, data->last_target, data->aim_target, 0.5f);
                qcopy(point_b, data->last_target);
                count = coll_process_hit(point_a, 0, 0, 0, data->hit_radius * 0.48f);
                if (!count) count = coll_process_hit(point_b, 0, 0, 0, data->hit_radius * 0.9f);
                if (count) {
                    for (i = 0; i < count; i++) {
                        Moby *candidate = g_impact_l09_moby_table[i];
                        Hero *hero = &g_hero;
                        if (candidate != hero->moby) {
                            int first = MOBY_CLASS_DECOY;
                            int kind;
                            if (!candidate) continue;
                            kind = candidate->oclass;
                            if (kind != first && kind != 0x76C /* moby class 1900 */ && kind != MOBY_CLASS_DARK_SHEEP) continue;
                        }
                        {
                            group_flag_peers(obj);
                            candidate = g_impact_l09_moby_table[i];
                            data->target = candidate;
                            data->target_class = candidate->oclass;
                            moby_set_state(obj, 3, -1);
                            {
                                int sound = data->sound;
                                if (sound != -1) {
                                    {
                                        VoicePoolRow *entry = VOICE_ROW(sound);
                                        if ((char *)entry->voice.moby == obj && entry->voice.state) snd_stop_voice(sound);
                                    }
                                }
                            }
                            data->sound = -1;
                            {
                                VoicePoolRow *entry = VOICE_ROW(data->sound);
                                if ((char *)entry->voice.moby != obj || !entry->voice.state)
                                    data->sound = PlayMobySound(g_patrol_drone_sound_secondary, 4, obj);
                            }
                            data->life = 500;
                            if (g_impact_l09_moby_table[i] != hero->moby) break;
                        }
                    }
                }
            }
            break;
        }
        case 2:
            if (data->info.health <= 0.0f) {
                int live;

                if (obj->next_seq) anim_start_blended_pal(obj, 0, 0, 10);
                live = data->sound;
                if (live != -1) {
                    {
                        VoicePoolRow *entry = VOICE_ROW(live);
                        if ((char *)entry->voice.moby == obj && entry->voice.state) snd_stop_voice(live);
                    }
                }
                data->sound = -1;
                moby_set_state(obj, 4, -1);
            } else if (obj->anim_flags & 2) {
                if (obj->next_seq) anim_start_blended_pal(obj, 0, 0, 10);
                data->life = 500;
                moby_set_state(obj, 3, -1);
            }
            break;
        case 3: {
            Moby *target;
            obj->glow_color = 0xFF00FFFF;
            target = (void *)data->target;
            if (target && target->oclass == data->target_class &&
                target->state != 0xFE && target->state != 0xFD) {
                float phase, angle1, angle2, step1, step2;
                data->is_falling = 1;
                data->unk_422 = 1;
                aim_update_at_target(obj, 1);
                qcopy(point_a, data->target->position);
                point_a[2] += 0.5f;
                qcopy(point_b, point_a);
                point_b[2] -= 4.0f;
                if (CollLine(point_a, point_b, 0x12, 0, 0)) qcopy(point_a, g_collision_l09_hit_point);
                else point_a[2] -= 0.5f;
                qcopy(previous, data->point);
                phase = IntToFloat(g_frame_l09_counter[0]) + obj->uid * 36;
                angle1 = math_wrap_angle_to_pi(phase * 0.025f);
                angle2 = math_wrap_angle_to_pi(phase * 0.016666668f);
                step1 = FastSin(angle1) + 1.5f;
                step2 = FastSin(angle2) + 1.5f;
                point_a[0] += FastSin(angle2);
                point_a[1] += FastCos(angle2);
                math_spring_float_to_goal(data->point, point_a[0], &data->velocity_x, step1 * 0.003f, 0.2f, 0.0f);
                math_spring_float_to_goal(&data->point[1], point_a[1], &data->velocity_y, step2 * 0.003f, 0.2f, 0.0f);
                if (data->wall_path != -1) {
                    if (path_push_point_away(data->wall_path, data->point, data->point, data->hit_radius * 1.3f)) {
                        data->velocity_x = data->point[0] - previous[0];
                        data->velocity_y = data->point[1] - previous[1];
                        data->is_diving = 1;
                    } else data->is_diving = 0;
                }
            } else {
                Moby *replacement = (void *)data->aim.moby;
                data->target = replacement;
                if (replacement && replacement->state != 0xFE && replacement->state != 0xFD)
                    data->target_class = replacement->oclass;
            }
            find_nearest_path_point(g_path_l09_table[data->start_path], data->point, point_a,
                             &data->save, &data->keep, 1, 20.0f, 5.0f, 0.0f);
            path_move_moby_smooth(obj);
            qcopy(point_a, obj->position);
            point_a[3] = 4.0f;
            if (fast_bsphere_check(point_a, IntToFloat(obj->draw_dist)) >= 0) {
                float *dst;
                moby_transform_joint_to_world(obj, 8, point_b);
                dst = (float *)(data->color);
                dst[0] = point_b[0];
                dst[1] = point_b[1];
                dst[2] = point_b[2];
                data->drone_flags |= 8;
                sub_object_update_turn_ramps_pal(obj);
            }
            if (data->aim.found != 1) {
                if (data->life == 0) {
                    int live;

                    moby_set_state(obj, 1, -1);
                    live = data->sound;
                    if (live != -1) {
                        {
                            VoicePoolRow *entry = VOICE_ROW(live);
                            if ((char *)entry->voice.moby == obj && entry->voice.state) snd_stop_voice(live);
                        }
                    }
                    data->sound = -1;
                    {
                        VoicePoolRow *entry = VOICE_ROW(data->sound);
                        if ((char *)entry->voice.moby != obj || !entry->voice.state)
                            data->sound = PlayMobySound(g_patrol_drone_sound_primary, 4, obj);
                    }
                }
            }
            if (data->aim.found == 1) {
                if ((void *)data->target) data->target = (void *)data->aim.moby;
                data->has_noticed = 1;
            }
            break;
        }
        case 4: {
            int live;

            data->timer_410 = 150;
            group_flag_peers(obj);
            live = data->sound;
            if (live != -1) {
                {
                    VoicePoolRow *entry = VOICE_ROW(live);
                    if ((char *)entry->voice.moby == obj && entry->voice.state) snd_stop_voice(live);
                }
            }
            data->sound = -1;
            SpawnExplosionEffects_pal(obj, &data->spin_x, obj->position, 0.0f, 0.0f, 5, 2, 4,
                         4.0f, 2.0f, 9.0f, 1.0f, 1, 15.0f, 1, 5, -1, 0, 0x810001);
            FastVecSub(point_a, obj->position, g_hero.motion.pos);
            point_a[2] = 0.0f;
            vec_scale_to_length(point_a, point_a, math_random_float_range(0.09f, 0.24000001f));
            FastVecCross(point_b, g_hero.gravity_dir, point_a);
            math_apply_axis_rotation_to_quat(&data->spin_x, point_a, g_hero.gravity_dir, math_random_signed_float_range(0.698131799697876f, 1.2217305898666382f));
            data->spin_z = math_random_float_range(0.120000005f,0.24000001f);
            part_spawn_masked_debris_pal(obj, 3.0f, 0x7F, 6.0f, 3.0f, g_default_particle_vec, 6.0f, 0xFF);
            obj->scale *= 0.1f;
            data->joint0_turn.scale = 1e+01f;
            data->tumble_x = math_random_signed_float_range(0.0f, 0.087266475f);
            data->tumble_y = math_random_signed_float_range(0.0f, 0.0872664749622345f);
            data->tumble_z = math_random_signed_float_range(0.0f, 0.0872664749622345f);
            obj->rot[0] = FastAddRotations(obj->rot[0], math_random_signed_float_range(0.0f, 0.78539824f));
            obj->rot[1] = FastAddRotations(obj->rot[1], math_random_signed_float_range(0.0f, 0.78539824f));
            moby_set_state(obj, 6, -1);
            moby_rebuild_frame_if_visible(obj);
            return;
        }
        case 5: break;
        case 6: {
            int i;
            char *vel = &data->spin_x;
            FastVecAdd(obj->position, obj->position, vel);
            if (math_fabs(data->spin_x) > 0.060000002f) data->spin_x *= 0.96400005f;
            if (math_fabs(data->spin_y) > 0.060000002f) data->spin_y *= 0.96400005f;
            if (data->spin_z > 0.0f) data->spin_z *= 0.96400005f;
            data->spin_z -= 0.0043200003f;
            obj->rot[2] = FastAddRotations(obj->rot[2], data->tumble_z);
            data->joint0_turn.scale = 10.0f;
            if (obj->position[0] < 2.0f || obj->position[0] > 1021.0f ||
                obj->position[1] < 2.0f || obj->position[1] > 1021.0f ||
                obj->position[2] < 2.0f || obj->position[2] > 1021.0f) {
                DeleteMoby(obj);
                return;
            }
            if (FastDecTimer(&data->timer_410) || coll_test_point(obj->position, 0, obj, 0.5f)) {
                SpawnExplosionEffects_pal(obj, &data->spin_x, obj->position, 2.0f, 1.0f, 5, 2, 4,
                             2.0f, 1.0f, 9.0f, 1.0f, 1, 15.0f, 1, 5, -1, 0, 0x810001);
                SetDeathBits_pal(obj, 0, 3);
                DeleteMoby(obj);
                return;
            }
            part_spawn_trailing_spark(obj->position, g_default_particle_vec, 0x4F007FFF, 0x1FFFFFFF,
                         math_random_int_range(8, 17), 1, 60000.0f);
            for (i = -2; i < 0; i++) {
                int spin = math_random_int_below(6);
                float energy;
                int colour, tint;
                Particle *particle;
                if (math_random_int_below(2)) spin = -spin;
                energy = math_random_float_range(40000.0f, 100000.0f);
                colour = math_random_int_range(0x30, 0xFF);
                tint = (colour << 8) | 0x60000000;
                colour = colour | ((colour << 16) | tint);
                particle = part_spawn_spinning_spark_pal(obj->position, 0.025f, 1.0f, 1.0f, spin, g_default_particle_vec,
                                       energy, colour, 0);
                if (particle) {
                    char *extra = particle->data;
                    particle->blend = 0x44;
                    particle->timer = 50;
                    *(int *)((u8 *)extra + 4) = 2;
                    *(u8 *)((u8 *)extra + 0xA) = 0x60;
                    *(u8 *)((u8 *)extra + 0xB) = *(u8 *)((u8 *)particle + 0xA);
                }
            }
            moby_rebuild_frame_if_visible(obj);
            return;
        }
        }
    }
    counter_tick_restart_tracks(obj);
    joint_turn_update(obj, &data->joint0_turn, 0, 0.21600002f, 0.43200004f);
    dobbo_fire_shots_at_hero_pal(obj);
    data->joint11_turn.goal[2] = FastAddRotations(data->joint11_turn.rot[2], 0.062831864f);
    joint_turn_update(obj, &data->joint11_turn, 11, 0.21600002f, 0.43200004f);
    part_spawn_joint_sparkles_pal(obj);
}
