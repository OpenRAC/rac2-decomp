#include "common.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "vector_math.h"

#include "pvars/notak_path_gunner.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/render.h"

extern void anim_start_blended_pal(char *, int, int, int);
extern void STUB_printf(char *);
extern int follower_init_and_check_hits_pal(char *);
extern int actor_move_toward_goal_pal(char *, float, float, float, float, int);
extern char g_str_path_gunner_debug[];
extern LevelPath *g_paths_l06[];
extern int actor_move_local_axes_pal(char *, int, void *, void *, float, float, float, float,
                            float, float, float, float, float, float);
extern void *part_spawn_spinning_effect_moby_pal(void *, void *, void *, int, int, float);
extern char *part_spawn_blast_effect_moby_pal(void *, void *, void *, float);
extern Moby *cam_moby_create_pal(void *, int, int, int, void *, void *, void *, unsigned char, float, float);
extern void moby_fade_out_update_pal(void);
extern void SetDeathBits_pal(void *, int, int);
extern void actor_tick_timers_spawn_dust_pal(void *);
extern char g_up_vector[] MACRO_ADDR;
extern CameraSystem g_camera_l06;
extern Vec4 g_zero_vector_l06 MACRO_ADDR;
extern Cuboid *g_cuboids_l06 MACRO_ADDR;
extern int g_level_frame_count_l06 MACRO_ADDR;
typedef struct {
    float direction[4];
    float side[4];
    float up[4];
    float inverse[16];
} L06Basis;

/* Updates a gunner that follows a path, tracks the hero and fires shots; it blows up with a burst of debris when it dies (PAL: 50 Hz timings). */
void path_gunner_update_pal(Moby *obj)
{
    NotakPathGunnerVars *vars = obj->pvars;
    unsigned int state;
    int hit_flags;
    if (follower_init_and_check_hits_pal(obj)) {
        DeleteMoby(obj);
    } else {
        switch ((unsigned char)(s8)obj->behavior) {
        case 0:
            state = (unsigned char)(s8)obj->state;
            if (vars->start_behavior > 0) {
                if (state < 3) {
                    moby_set_state(obj, PATH_GUNNER_MOVES_TO_PATH, 1);
                } else if (state < 8) {
                    if (IsPointInCuboid(obj->position, vars->cuboid_index)) {
                        if (vars->cuboid != -1) moby_set_state(obj, PATH_GUNNER_HOVERS_IN_AREA, 1);
                        else moby_set_state(obj, PATH_GUNNER_LEAVES_PATH, 1);
                    } else {
                        if (vars->cuboid != -1) moby_set_state(obj, PATH_GUNNER_FOLLOWS_PATH_IN_AREA, 1);
                        else moby_set_state(obj, PATH_GUNNER_FOLLOWS_PATH, 1);
                    }
                }
            } else if (state >= 4) {
                if (state < 8) {
                    if (IsPointInCuboid(obj->position, vars->cuboid_index)) {
                        if (vars->cuboid != -1) moby_set_state(obj, PATH_GUNNER_HOVERS_IN_AREA, 1);
                        else moby_set_state(obj, PATH_GUNNER_LEAVES_PATH, 1);
                    } else {
                        if (vars->cuboid != -1) moby_set_state(obj, PATH_GUNNER_FOLLOWS_PATH_IN_AREA, 1);
                        else moby_set_state(obj, PATH_GUNNER_FOLLOWS_PATH, 1);
                    }
                }
            }
            vars->stuck_frames = 0;
            break;
        case 1:
            vars->stuck_frames = 0;
            if (vars->start_behavior != 1) {
                if (vars->start_behavior == 2) {
                    if ((unsigned int)((unsigned char)(s8)obj->state - 3) < 5) obj->behavior = 2;
                } else if ((unsigned int)((unsigned char)(s8)obj->state - 3) < 5) {
                    if (vars->cuboid != -1) moby_set_state(obj, PATH_GUNNER_FOLLOWS_PATH_IN_AREA, 1);
                    else moby_set_state(obj, PATH_GUNNER_FOLLOWS_PATH, 1);
                }
            }
            break;
        case 2:
            vars->stuck_frames = 0;
            if (vars->start_behavior == 1) obj->behavior = 1;
            else if (vars->start_behavior == 0) obj->behavior = 0;
            break;
        case 3:
            ++vars->stuck_frames;
            hit_flags = moby_dispatch_action_by_kind(obj, &vars->reaction.fade.timer);
            if (hit_flags & 1) {
                moby_set_state(obj, PATH_GUNNER_EXPLODES, -1);
            } else if (hit_flags & 2) {
                if (obj->next_seq != 1) anim_start_blended_pal(obj, 1, 0, 10);
                vars->stuck_frames = 0;
                qzero(vars->movement);
                obj->behavior = 0;
            }
            break;
        }
        switch ((unsigned char)(s8)obj->state) {
        case 0:
            STUB_printf(g_str_path_gunner_debug);
            break;
        case PATH_GUNNER_MOVES_TO_PATH: {
            LevelPath *path;
            if (actor_move_toward_goal_pal(obj, 12.0f, 12.0f,
                                 fast_arc_tan(vars->goal[0] - obj->position[0],
                                             vars->goal[1] - obj->position[1]),
                                 0.0f, 0)) {
                path = g_paths_l06[vars->current_path];
                ++vars->desired;
                if (vars->desired >= path->count) {
                    if (vars->cuboid == -1) {
                        vars->desired = 0;
                        qcopy(vars->goal, g_paths_l06[vars->path]->points);
                        qcopy(vars->path_goal, vars->goal);
                        moby_set_state(obj, PATH_GUNNER_FOLLOWS_PATH, -1);
                    } else moby_set_state(obj, PATH_GUNNER_FOLLOWS_PATH_IN_AREA, -1);
                } else qcopy(vars->goal, &path->points[vars->desired]);
            }
            break;
        }
        case PATH_GUNNER_FOLLOWS_PATH: {
            /* Its own block: these stack slots are free again for the next case. */
            {
                L06Basis basis;
                float offset[4], target[4], test[4];
                L06Basis basis2;
                int index;
                float fraction, distance, yaw;
                LevelPath *path;
                char *up;
                int node;
                DrawPath(obj, vars->path, 0x80808080, 4, 1, 0.75f);
                path = g_paths_l06[vars->path];
                node = vec_find_point_nearest_wanted_distance(vars->point, path, 0.0f);
                if (node > 0)
                    FastVecSub(basis.direction, &path->points[node], (char *)((u8 *)path + (node) * 16));
                else
                    FastVecSub(basis.direction, (char *)&path->points[node + 1], &path->points[node]);
                up = g_up_vector;
                vec_scale_to_length(basis.direction, basis.direction, 1.0f);
                qcopy(basis.up, up);
                FastVecCross(basis.side, basis.direction, basis.up);
                matrix_from_basis_rows(basis.inverse, basis.direction);
                FastVecSub(offset, vars->point, &path->points[node]);
                transform_vector(offset, offset, basis.inverse);
                qcopy(target, g_hero.motion.pos);
                target[2] += 2.0f;
                /* Retail restarts from the target before each component update. */
                qcopy(test, target);
                test[0] += offset[0];
                qcopy(test, target);
                test[1] += offset[1];
                qcopy(test, target);
                test[2] += offset[2];
                index = node;
                while (index > 0 && vec_distance_xy(vars->point, &path->points[index]) < 6.0f)
                    --index;
                distance = vec_distance_xy(vars->point, &path->points[index]) - 6.0f;
                fraction = 0.0f;
                effect_create_timed(&path->points[index], obj, 2, 0x80000080, 0x7F, 20, 255, 0.33f);
                Spline_AdvanceByDistance(path, target, &index, &fraction, 0, distance);
                effect_create_timed(target, obj, 3, 0x80008000, 0x7F, 20, 255, 1.0f);
                yaw = fast_arc_tan(vars->point[0] - obj->position[0],
                                   vars->point[1] - obj->position[1]);
                if (vec_distance_xy(obj->position, vars->point) > 8.0f)
                    yaw = FastAddRotations(yaw, FastSin(math_wrap_angle_to_pi(IntToFloat(g_level_frame_count_l06) * 0.02f)) * DEG(45));
                index = vec_find_point_nearest_wanted_distance(target, path, 0.0f);
                if (actor_move_toward_goal_pal(obj, 12.0f, 6.0f, yaw, 0.0f, 1)) {
                    int desired = index;
                    if (desired < vars->desired) ++desired;
                    else --desired;
                    if (desired < 0) desired = 0;
                    if (desired < vars->desired) {
                        --vars->desired;
                        qcopy(vars->path_goal, &path->points[vars->desired]);
                    } else if (desired > vars->desired) {
                        ++vars->desired;
                        qcopy(vars->path_goal, &path->points[vars->desired]);
                    } else {
                        qcopy(vars->path_goal, target);
                        vars->desired = desired;
                    }
                    if (vars->desired > path->count - 1)
                        vars->desired = path->count - 1;
                    else if (vars->desired < 0)
                        vars->desired = 0;
                }
                node = vars->desired;
                if (node > 0)
                    FastVecSub(basis2.direction, &path->points[node], (char *)((u8 *)path + (node) * 16));
                else
                    FastVecSub(basis2.direction, (char *)&path->points[node + 1], &path->points[node]);
                vec_scale_to_length(basis2.direction, basis2.direction, 1.0f);
                qcopy(basis2.up, g_up_vector);
                FastVecCross(basis2.side, basis2.direction, basis2.up);
                offset[0] = 0.0f;
                offset[2] = 0.0f;
                if (offset[1] > vars->max_side_offset) offset[1] = vars->max_side_offset;
                else if (offset[1] < -vars->max_side_offset) offset[1] = -vars->max_side_offset;
                matrix_mul_vec3(offset, offset, basis2.direction);
                FastVecAdd(vars->goal, vars->path_goal, offset);
                effect_create_timed(vars->goal, obj, 5, 0x80800080, 0x7F, 30, 255, 1.2f);
            }
            break;
        }
        case PATH_GUNNER_FOLLOWS_PATH_IN_AREA:
        case PATH_GUNNER_HOVERS_IN_AREA: {
            /* Its own block: these stack slots are free again for the next case. */
            {
                float local[4];
                L06Basis basis;
                float target[4], offset[4], velocity[4], acceleration[4], shot[4], joint[4];
                float width, height, distance, phase;
                Cuboid *record = &g_cuboids_l06[vars->cuboid];
                FastVecSub(local, vars->aim.position, record->position);
                euler_rotation_basis(basis.direction, record->rotation);
                matrix_from_basis_rows(basis.inverse, basis.direction);
                transform_vector(local, local, basis.inverse);
                local[0] -= 6.0f;
                width = FastVecLength(record);
                height = FastVecLength(record->axes[1]);
                if (local[0] > width) local[0] = width;
                else if (local[0] < -width) local[0] = -width;
                if (local[1] > height) local[1] = height;
                else if (local[1] < -height) local[1] = -height;
                local[2] = 0.0f;
                matrix_mul_vec3(local, local, basis.direction);
                FastVecAdd(vars->goal, record->position, local);
                if (vars->start_behavior == 0) {
                    LevelPath *path = g_paths_l06[vars->current_path];
                    qcopy(vars->goal, &path->points[path->count - 1]);
                }
                if (vec_distance_xy(obj->position, vars->aim.moby->position) < 13.0f) {
                    target[0] = FastCos(record->rotation[2]) * 8.0f;
                    target[1] = FastSin(record->rotation[2]) * 8.0f;
                    target[2] = 0.0f;
                    FastVecAdd(target, obj->position, target);
                    vec_copy(vars->goal, target);
                }
                if (vars->holds_position) qcopy(vars->goal, obj->position);
                vars->goal[2] = record->position[2] + 1.0f;
                if ((unsigned char)(s8)obj->state == PATH_GUNNER_HOVERS_IN_AREA)
                    fast_arc_tan(vars->aim.position[0] - obj->position[0],
                                vars->aim.position[1] - obj->position[1]);
                actor_move_local_axes_pal(obj, 1, basis.direction, basis.inverse,
                    fast_arc_tan(vars->aim.position[0] - obj->position[0],
                                vars->aim.position[1] - obj->position[1]),
                    0.0f, 5.0f, 12.0f, 10.0f, 10.0f, 10.0f, 10.0f, 0.02f, 6.0f);
                distance = vec_distance_xy(obj->position, vars->aim.position);
                moby_transform_joint_to_world(obj, 4, target);
                FastVecSub(offset, vars->aim.position, vars->aim.position);
                FastVecScale(offset, offset, 0.0f);
                FastVecAdd(offset, offset, vars->aim.position);
                vars->joint1_turn.goal[1] = fast_arc_tan(vec_distance_xy(vars->aim.position, target), target[2] - vars->aim.position[2]);
                joint_turn_update(obj, &vars->joint1_turn, 1, 0.0432f, PAL_ACCEL(0.3f));
                if (distance < vars->blast_scale * 20.0f) {
                    if (obj->next_seq != 4) {
                        obj->anim_speed = 0.5f;
                        if (obj->next_seq != 3) anim_start_blended_pal(obj, 3, 0, 10);
                    } else if ((unsigned char)(s8)obj->seq == obj->next_seq && ((s8)obj->anim_flags & MOBY_ANIM_ENDED)) {
                        obj->anim_speed = 0.5f;
                        anim_start_blended_pal(obj, 3, 0, 8);
                    }
                    moby_transform_joint_point(obj, 1, joint);
                    vec_scale_to_length(velocity, joint, PAL_SPEED(PER_SEC(20)));
                    FastVecAdd(velocity, velocity, vars->movement);
                    FastVecScale(acceleration, velocity, 1.0f / IntToFloat(6));
                    if ((unsigned char)(s8)obj->seq == 3) {
                        phase = moby_get_anim_value(obj);
                        if (phase >= 4.0f) {
                            if (phase < 4.4f) {
                                FastVecSub(shot, vars->aim.position, target);
                                vec_scale_to_length(shot, shot, PAL_SPEED(PER_SEC(20)));
                                part_spawn_spinning_effect_moby_pal(obj, shot, target, 0, 0, vars->shot_speed);
                                vars->shot_count += 1.0f;
                            }
                        }
                        if (vars->shot_count == 4.0f) {
                            vars->shot_count = 0.0f;
                            if (obj->next_seq != 4) anim_start_blended_pal(obj, 4, 0, 8);
                            obj->anim_speed = 0.5f;
                        }
                    }
                } else {
                    obj->anim_speed = 1.0f;
                    if (obj->next_seq != 0) anim_start_blended_pal(obj, 0, 0, 10);
                }
            }
            break;
        }
        case PATH_GUNNER_EXPLODES: {
            float local[4], direction[4], velocity[4];
            VoicePoolRow *rec;
            Moby *effect;
            int i;
            /* Retail reads sp+0x10 here without initializing it on this path. */
            FastVecSub(direction, g_camera_l06.pos, local);
            vec_scale_to_length(direction, direction, 1.0f);
            part_spawn_blast_effect_moby_pal(obj, obj->position, direction, 5.0f);
            PlayMobySound(3, 0, obj);
            if (vars->sound != -1) {
                rec = VOICE_ROW(vars->sound);
                if ((char *)rec->voice.moby == obj && rec->voice.state)
                    snd_stop_voice(vars->sound);
            }
            vars->sound = -1;
            for (i = 0; i < 6; ++i) {
                vec_random_direction(velocity, PAL_SPEED(PER_SEC(8)), 0.24000001f);
                velocity[2] = math_fabs(velocity[2]) * 2.5f;
                FastVecAdd(velocity, velocity, &g_zero_vector_l06);
                effect = cam_moby_create_pal(obj, 1, obj->oclass, i, obj->position, obj->rot, velocity, 255, 30.0f, 15.0f);
                effect->update = moby_fade_out_update_pal;
            }
            SetDeathBits_pal(obj, 0, 3);
            DeleteMoby(obj);
            return;
        }
        default:
            break;
        }
        actor_tick_timers_spawn_dust_pal(obj);
    }
    return;
}
