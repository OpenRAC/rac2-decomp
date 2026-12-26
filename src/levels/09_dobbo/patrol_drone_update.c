#include "common.h"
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
extern SoundVoices g_sound_state;
extern char g_default_particle_vec[] __attribute__((sda));
extern char *g_patrol_drone_sound_primary __attribute__((sda));
extern char *g_patrol_drone_sound_secondary __attribute__((sda));
extern int g_frame_l09_counter[] __attribute__((sda));
extern char g_collision_l09_hit_point[];
extern char *g_impact_l09_moby_table[];
extern char *g_path_l09_table[];
extern void patrol_drone_init(char *);
extern void gfx_update_color_pulse_table(char *);
extern void child_objects_draw(char *);
extern void record_release_rebuild_effect(char *);
extern void counter_tick_restart_tracks(char *);
extern void group_flag_peers(char *);
extern void dobbo_fire_shots_at_hero(char *);
extern void part_spawn_joint_sparkles(char *);
extern int aim_update_at_target(char *, int);
extern void sub_object_ramp_channels(char *);
extern void path_move_moby_smooth(char *);
extern void sub_object_update_turn_ramps(char *);
extern void moby_rebuild_frame_if_visible(char *);
extern void gfx_queue_draw_callback(void (*)(char *), char *);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern float FastAddRotations(float, float);
extern void anim_start_blended(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern void snd_stop_voice(int);
extern int PlayMobySound(void *, int, void *);
extern void lerp_vector(void *, void *, void *, float);
extern int coll_process_hit(void *, int, int, int, float);
extern int CollLine(void *, void *, int, int, int);
extern float IntToFloat(int);
extern float math_wrap_angle_to_pi(float);
extern float FastSin(float);
extern float FastCos(float);
extern float math_spring_float_to_goal(void *, float, void *, float, float, float);
extern int path_push_point_away(int, void *, void *, float);
extern int find_nearest_path_point(void *, void *, void *, void *, void *, int, float, float, float);
extern int fast_bsphere_check(void *, float);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern void FastVecSub(void *, void *, void *);
extern float math_random_float_range(float, float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern float math_random_signed_float_range(float, float);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void part_spawn_masked_debris(void *, float, int, float, float, void *, float, int);
extern void FastVecAdd(void *, void *, void *);
extern float math_fabs(float);
extern int FastDecTimer(void *);
extern int coll_test_point(void *, int, void *, float);
extern void SetDeathBits(void *, int, int);
extern void DeleteMoby(void *);
extern int math_random_int_range(int, int);
extern int math_random_int_below(int);
extern void *part_spawn_trailing_spark(void *, void *, int, int, int, int, float);
extern char *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, int, int);

/* State 1 patrols and picks a target (hero or classes 0xCB, 0x76C, 0xEB0), state 2 falls or lands,
 * state 3 chases, state 4 starts breaking up, state 6 is falling debris that vanishes out of
 * bounds and explodes on timeout or contact. */
/* Per-frame update for the patrolling drone (moby class 3376). */
void patrol_drone_update(Moby *obj)
{
    float a[4], b[4], previous[4];
    PatrolDroneVars *data = obj->pvars;
    if (g_dobbo_limits.active) {
        if (obj->position[2] < g_dobbo_limits.low && g_dobbo_limits.state == 1) return;
        if (g_dobbo_limits.low < obj->position[2] && g_dobbo_limits.state == 0) return;
        if (g_dobbo_limits.active == 2) {
            if (g_dobbo_limits.high < obj->position[2] && g_dobbo_limits.state == 1) return;
            if (obj->position[2] < g_dobbo_limits.high && g_dobbo_limits.state == 2) return;
        }
    }
    if (obj->state == 0) patrol_drone_init(obj);
    if (data->info.morph == 2) {
        data->drone_flags = 0;
        SetDeathBits(obj, 0, 3);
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
                data->life = 600;
            }
            data->unk_422 = 0;
            data->is_falling = 1;
            live = aim_update_at_target(obj, 1);
            sub_object_ramp_channels(obj);
            path_move_moby_smooth(obj);
            sub_object_update_turn_ramps(obj);
            if (live) {
                lerp_vector(a, data->last_target, data->aim_target, 0.5f);
                qcopy(b, data->last_target);
                count = coll_process_hit(a, 0, 0, 0, data->hit_radius * 0.48f);
                if (!count) count = coll_process_hit(b, 0, 0, 0, data->hit_radius * 0.9f);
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
                            data->life = 600;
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

                if (obj->next_seq) anim_start_blended(obj, 0, 0, 10);
                live = data->sound;
                if (live != -1) {
                    {
                        VoicePoolRow *entry = VOICE_ROW(live);
                        if ((char *)entry->voice.moby == obj && entry->voice.state) snd_stop_voice(live);
                    }
                }
                data->sound = -1;
                moby_set_state(obj, 4, -1);
            } else if (obj->anim_flags & MOBY_ANIM_ENDED) {
                if (obj->next_seq) anim_start_blended(obj, 0, 0, 10);
                data->life = 600;
                moby_set_state(obj, 3, -1);
            }
            break;
        case 3: {
            Moby *target;
            obj->glow_color = 0xFF00FFFF;
            target = (void *)data->target;
            if (target && target->oclass == data->target_class &&
                target->state != MOBY_FREE && target->state != MOBY_DELETED) {
                float phase, angle1, angle2, step1, step2;
                data->is_falling = 1;
                data->unk_422 = 1;
                aim_update_at_target(obj, 1);
                qcopy(a, data->target->position);
                a[2] += 0.5f;
                qcopy(b, a);
                b[2] -= 4.0f;
                if (CollLine(a, b, 0x12, 0, 0)) qcopy(a, g_collision_l09_hit_point);
                else a[2] -= 0.5f;
                qcopy(previous, data->point);
                phase = IntToFloat(g_frame_l09_counter[0]) + obj->uid * 36;
                angle1 = math_wrap_angle_to_pi(phase * 0.025f);
                angle2 = math_wrap_angle_to_pi(phase * 0.016666668f);
                step1 = FastSin(angle1) + 1.5f;
                step2 = FastSin(angle2) + 1.5f;
                a[0] += FastSin(angle2);
                a[1] += FastCos(angle2);
                math_spring_float_to_goal(data->point, a[0], &data->velocity_x, step1 * 0.003f, 0.2f, 0.0f);
                math_spring_float_to_goal(&data->point[1], a[1], &data->velocity_y, step2 * 0.003f, 0.2f, 0.0f);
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
            find_nearest_path_point(g_path_l09_table[data->start_path], data->point, a,
                             &data->save, &data->keep, 1, 20.0f, 5.0f, 0.0f);
            path_move_moby_smooth(obj);
            qcopy(a, obj->position);
            a[3] = 4.0f;
            if (fast_bsphere_check(a, IntToFloat(obj->draw_dist)) >= 0) {
                float *dst;
                moby_transform_joint_to_world(obj, 8, b);
                dst = (float *)(data->color);
                dst[0] = b[0];
                dst[1] = b[1];
                dst[2] = b[2];
                data->drone_flags |= 8;
                sub_object_update_turn_ramps(obj);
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

            data->timer_410 = 180;
            group_flag_peers(obj);
            live = data->sound;
            if (live != -1) {
                {
                    VoicePoolRow *entry = VOICE_ROW(live);
                    if ((char *)entry->voice.moby == obj && entry->voice.state) snd_stop_voice(live);
                }
            }
            data->sound = -1;
            SpawnExplosionEffects(obj, &data->spin_x, obj->position, 0.0f, 0.0f, 5, 2, 4,
                         4.0f, 2.0f, 9.0f, 1.0f, 1, 15.0f, 1, 5, -1, 0, 0x810001);
            FastVecSub(a, obj->position, g_hero.motion.pos);
            a[2] = 0.0f;
            vec_scale_to_length(a, a, math_random_float_range(0.075f, 0.2f));
            FastVecCross(b, g_hero.gravity_dir, a);
            math_apply_axis_rotation_to_quat(&data->spin_x, a, g_hero.gravity_dir, math_random_signed_float_range(0.698131799697876f, 1.2217305898666382f));
            data->spin_z = math_random_float_range(0.1f, 0.2f);
            part_spawn_masked_debris(obj, 3.0f, 0x7F, 6.0f, 3.0f, g_default_particle_vec, 6.0f, 0xFF);
            obj->scale *= 0.1f;
            data->joint0_turn.scale = 10.0f;
            data->tumble_x = math_random_signed_float_range(0.0f, 0.0872664749622345f);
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
            if (math_fabs(data->spin_x) > 0.05f) data->spin_x *= 0.97f;
            if (math_fabs(data->spin_y) > 0.05f) data->spin_y *= 0.97f;
            if (data->spin_z > 0.0f) data->spin_z *= 0.97f;
            data->spin_z -= 0.003f;
            obj->rot[2] = FastAddRotations(obj->rot[2], data->tumble_z);
            data->joint0_turn.scale = 10.0f;
            if (obj->position[0] < 2.0f || obj->position[0] > 1021.0f ||
                obj->position[1] < 2.0f || obj->position[1] > 1021.0f ||
                obj->position[2] < 2.0f || obj->position[2] > 1021.0f) {
                DeleteMoby(obj);
                return;
            }
            if (FastDecTimer(&data->timer_410) || coll_test_point(obj->position, 0, obj, 0.5f)) {
                SpawnExplosionEffects(obj, &data->spin_x, obj->position, 2.0f, 1.0f, 5, 2, 4,
                             2.0f, 1.0f, 9.0f, 1.0f, 1, 15.0f, 1, 5, -1, 0, 0x810001);
                SetDeathBits(obj, 0, 3);
                DeleteMoby(obj);
                return;
            }
            part_spawn_trailing_spark(obj->position, g_default_particle_vec, 0x4F007FFF, 0x1FFFFFFF,
                         math_random_int_range(10, 20), 1, 60000.0f);
            for (i = -2; i < 0; i++) {
                int spin = math_random_int_below(6);
                float energy;
                int colour, tint;
                char *particle;
                if (math_random_int_below(2)) spin = -spin;
                energy = math_random_float_range(40000.0f, 100000.0f);
                colour = math_random_int_range(0x30, 0xFF);
                tint = (colour << 8) | 0x60000000;
                colour = colour | ((colour << 16) | tint);
                particle = SpawnSpinningSparkParticle(obj->position, 0.025f, 1.0f, 1.0f, spin, g_default_particle_vec,
                                       energy, colour, 0);
                if (particle) {
                    char *extra = particle + 0x20;
                    *(u8 *)((u8 *)particle + 3) = 0x44;
                    *(short *)((u8 *)particle + 0xA) = 60;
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
    moby_update_eased_node(obj, &data->joint0_turn, 0, 0.15f, 0.3f);
    dobbo_fire_shots_at_hero(obj);
    data->joint11_turn.goal[2] = FastAddRotations(data->joint11_turn.rot[2], 0.05235988646745682f);
    moby_update_eased_node(obj, &data->joint11_turn, 11, 0.15f, 0.3f);
    part_spawn_joint_sparkles(obj);
}
