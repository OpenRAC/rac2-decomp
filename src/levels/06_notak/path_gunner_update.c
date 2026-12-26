#include "common.h"
#include "pvars/notak_path_gunner.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern void moby_set_state(char *, int, int);
extern int IsPointInCuboid(char *, int);
extern void anim_start_blended(char *, int, int, int);
extern void STUB_printf(char *);
extern float fast_arc_tan(float, float);

extern int follower_init_and_check_hits(char *);
extern int moby_dispatch_action_by_kind(char *, char *);
/* Callers set a mode in $a1 after the four floats; each EE register bank keeps its order. */
extern int actor_move_toward_goal(char *, float, float, float, float, int);
extern char g_str_path_gunner_debug[];
extern char *g_path_list[];

extern void DrawPath(void *, int, unsigned int, int, int, float);
extern int vec_find_point_nearest_wanted_distance(void *, void *, float);
extern int Spline_AdvanceByDistance(void *, void *, int *, float *, int, float);
extern unsigned char *effect_create_timed(void *, void *, int, unsigned int, int, int, int, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void matrix_from_basis_rows(void *, void *);
extern void transform_vector(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void euler_rotation_basis(void *, void *);
extern float vec_distance_xy(void *, void *);
extern float FastVecLength(void *);
extern float IntToFloat(int);
extern float math_wrap_angle_to_pi(float);
extern float FastSin(float);
extern float FastCos(float);
extern float FastAddRotations(float, float);
extern int actor_move_local_axes(char *, int, void *, void *, float, float, float, float,
                            float, float, float, float, float, float);
extern void moby_transform_joint_point(void *, int, void *);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern float moby_get_anim_value(void *);
extern void *part_spawn_spinning_effect_moby(void *, void *, void *, int, int, float);
extern char *part_spawn_blast_effect_moby(void *, void *, void *, float);
extern int PlayMobySound(int, int, void *);
extern void snd_stop_voice(int);
extern void vec_random_direction(void *, float, float);
extern float math_fabs(float);
extern char *cam_moby_create(void *, int, int, int, void *, void *, void *, unsigned char, float, float);
extern void moby_fade_out_update(void);
extern void SetDeathBits(void *, int, int);
extern void DeleteMoby(void *);
extern void actor_tick_timers_spawn_dust(void *);
extern char g_up_vector[] MACRO_ADDR;
extern char g_hero_l06_position[];
extern char g_effect_vector[] MACRO_ADDR;
extern SoundVoices g_sound_state;
extern char *g_region_table MACRO_ADDR;
extern int g_game_l06_frame_counter MACRO_ADDR;

/* A level path: a count in the first quadword, then the points. */
typedef struct {
    int count;
    int pad[3];
    float points[1][4];
} L06Path;

/* A path or object basis: three axes and the inverse computed from them. */
typedef struct {
    float direction[4];
    float side[4];
    float up[4];
    float inverse[16];
} L06Basis;

/* Updates a gunner that follows a path, tracks the hero and fires shots; it blows up with a burst of debris when it dies. */
void path_gunner_update(Moby *moby)
{
    NotakPathGunnerVars *vars = moby->pvars;
    unsigned int state;
    int hit_flags;
    if (follower_init_and_check_hits(moby)) {
        DeleteMoby(moby);
    } else {
        switch ((unsigned char)(s8)moby->behavior) {
        case 0:
            state = (unsigned char)(s8)moby->state;
            if (vars->start_behavior > 0) {
                if (state < 3) {
                    moby_set_state(moby, 2, 1);
                } else if (state < 8) {
                    if (IsPointInCuboid(moby->position, vars->cuboid_index)) {
                        if (vars->cuboid != -1) moby_set_state(moby, 6, 1);
                        else moby_set_state(moby, 5, 1);
                    } else {
                        if (vars->cuboid != -1) moby_set_state(moby, 4, 1);
                        else moby_set_state(moby, 3, 1);
                    }
                }
            } else if (state >= 4) {
                if (state < 8) {
                    if (IsPointInCuboid(moby->position, vars->cuboid_index)) {
                        if (vars->cuboid != -1) moby_set_state(moby, 6, 1);
                        else moby_set_state(moby, 5, 1);
                    } else {
                        if (vars->cuboid != -1) moby_set_state(moby, 4, 1);
                        else moby_set_state(moby, 3, 1);
                    }
                }
            }
            vars->stuck_frames = 0;
            break;
        case 1:
            vars->stuck_frames = 0;
            if (vars->start_behavior != 1) {
                if (vars->start_behavior == 2) {
                    if ((unsigned int)((unsigned char)(s8)moby->state - 3) < 5) moby->behavior = 2;
                } else if ((unsigned int)((unsigned char)(s8)moby->state - 3) < 5) {
                    if (vars->cuboid != -1) moby_set_state(moby, 4, 1);
                    else moby_set_state(moby, 3, 1);
                }
            }
            break;
        case 2:
            vars->stuck_frames = 0;
            if (vars->start_behavior == 1) moby->behavior = 1;
            else if (vars->start_behavior == 0) moby->behavior = 0;
            break;
        case 3:
            ++vars->stuck_frames;
            hit_flags = moby_dispatch_action_by_kind(moby, &vars->reaction.fade.timer);
            if (hit_flags & 1) {
                moby_set_state(moby, 8, -1);
            } else if (hit_flags & 2) {
                if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 10);
                vars->stuck_frames = 0;
                qzero(vars->movement);
                moby->behavior = 0;
            }
            break;
        }
        switch ((unsigned char)(s8)moby->state) {
        case 0:
            STUB_printf(g_str_path_gunner_debug);
            break;
        case 2: {
            char *path;
            if (actor_move_toward_goal(moby, 12.0f, 12.0f,
                                 fast_arc_tan(vars->goal[0] - moby->position[0],
                                             vars->goal[1] - moby->position[1]),
                                 0.0f, 0)) {
                path = g_path_list[vars->current_path];
                ++vars->desired;
                if (vars->desired >= *(int *)path) {
                    if (vars->cuboid == -1) {
                        vars->desired = 0;
                        qcopy(vars->goal, g_path_list[vars->path] + 0x10);
                        qcopy(vars->path_goal, vars->goal);
                        moby_set_state(moby, 3, -1);
                    } else moby_set_state(moby, 4, -1);
                } else qcopy(vars->goal, ((L06Path *)path)->points[vars->desired]);
            }
            break;
        }
        case 3: {
            /* Its own block: these stack slots are free again for the next case. */
            {
                L06Basis basis;
                float offset[4], target[4], test[4];
                L06Basis basis2;
                int index;
                float fraction, distance, yaw;
                char *path, *up;
                int node;
                DrawPath(moby, vars->path, 0x80808080, 4, 1, 0.75f);
                path = g_path_list[vars->path];
                node = vec_find_point_nearest_wanted_distance(vars->point, path, 0.0f);
                if (node > 0)
                    FastVecSub(basis.direction, path + ((node << 4) + 0x10), path + (node << 4));
                else
                    FastVecSub(basis.direction, path + ((node << 4) + 0x20), path + ((node << 4) + 0x10));
                up = g_up_vector;
                vec_scale_to_length(basis.direction, basis.direction, 1.0f);
                qcopy(basis.up, up);
                FastVecCross(basis.side, basis.direction, basis.up);
                matrix_from_basis_rows(basis.inverse, basis.direction);
                FastVecSub(offset, vars->point, path + ((node << 4) + 0x10));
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
                while (index > 0 && vec_distance_xy(vars->point, path + ((index << 4) + 0x10)) < 6.0f)
                    --index;
                distance = vec_distance_xy(vars->point, path + ((index << 4) + 0x10)) - 6.0f;
                fraction = 0.0f;
                effect_create_timed(path + ((index << 4) + 0x10), moby, 2, 0x80000080, 0x7F, 20, 255, 0.33f);
                Spline_AdvanceByDistance(path, target, &index, &fraction, 0, distance);
                effect_create_timed(target, moby, 3, 0x80008000, 0x7F, 20, 255, 1.0f);
                yaw = fast_arc_tan(vars->point[0] - moby->position[0],
                                   vars->point[1] - moby->position[1]);
                if (vec_distance_xy(moby->position, vars->point) > 8.0f)
                    yaw = FastAddRotations(yaw, FastSin(math_wrap_angle_to_pi(IntToFloat(g_game_l06_frame_counter) * 0.02f)) * 0.7853982448577881f);
                index = vec_find_point_nearest_wanted_distance(target, path, 0.0f);
                if (actor_move_toward_goal(moby, 12.0f, 6.0f, yaw, 0.0f, 1)) {
                    int desired = index;
                    if (desired < vars->desired) ++desired;
                    else --desired;
                    if (desired < 0) desired = 0;
                    if (desired < vars->desired) {
                        --vars->desired;
                        qcopy(vars->path_goal, ((L06Path *)path)->points[vars->desired]);
                    } else if (desired > vars->desired) {
                        ++vars->desired;
                        qcopy(vars->path_goal, ((L06Path *)path)->points[vars->desired]);
                    } else {
                        qcopy(vars->path_goal, target);
                        vars->desired = desired;
                    }
                    if (vars->desired > *(int *)path - 1)
                        vars->desired = *(int *)path - 1;
                    else if (vars->desired < 0)
                        vars->desired = 0;
                }
                node = vars->desired;
                if (node > 0)
                    FastVecSub(basis2.direction, path + ((node << 4) + 0x10), path + (node << 4));
                else
                    FastVecSub(basis2.direction, path + ((node << 4) + 0x20), path + ((node << 4) + 0x10));
                vec_scale_to_length(basis2.direction, basis2.direction, 1.0f);
                qcopy(basis2.up, g_up_vector);
                FastVecCross(basis2.side, basis2.direction, basis2.up);
                offset[0] = 0.0f;
                offset[2] = 0.0f;
                if (offset[1] > vars->max_side_offset) offset[1] = vars->max_side_offset;
                else if (offset[1] < -vars->max_side_offset) offset[1] = -vars->max_side_offset;
                matrix_mul_vec3(offset, offset, basis2.direction);
                FastVecAdd(vars->goal, vars->path_goal, offset);
                effect_create_timed(vars->goal, moby, 5, 0x80800080, 0x7F, 30, 255, 1.2f);
            }
            break;
        }
        case 4:
        case 6: {
            /* Its own block: these stack slots are free again for the next case. */
            {
                float local[4];
                L06Basis basis;
                float target[4], offset[4], velocity[4], acceleration[4], shot[4], joint[4];
                float width, height, distance, phase;
                char *record = g_region_table + (vars->cuboid << 7);
                FastVecSub(local, vars->aim.position, record + 0x30);
                euler_rotation_basis(basis.direction, record + 0x70);
                matrix_from_basis_rows(basis.inverse, basis.direction);
                transform_vector(local, local, basis.inverse);
                local[0] -= 6.0f;
                width = FastVecLength(record);
                height = FastVecLength(record + 0x10);
                if (local[0] > width) local[0] = width;
                else if (local[0] < -width) local[0] = -width;
                if (local[1] > height) local[1] = height;
                else if (local[1] < -height) local[1] = -height;
                local[2] = 0.0f;
                matrix_mul_vec3(local, local, basis.direction);
                FastVecAdd(vars->goal, record + 0x30, local);
                if (vars->start_behavior == 0) {
                    char *path = g_path_list[vars->current_path];
                    qcopy(vars->goal, ((L06Path *)path)->points[*(int *)path - 1]);
                }
                if (vec_distance_xy(moby->position, vars->aim.moby->position) < 13.0f) {
                    target[0] = FastCos(*(float *)(record + 0x78)) * 8.0f;
                    target[1] = FastSin(*(float *)(record + 0x78)) * 8.0f;
                    target[2] = 0.0f;
                    FastVecAdd(target, moby->position, target);
                    *(VecQuad *)vars->goal = *(VecQuad *)target;
                }
                if (vars->holds_position) qcopy(vars->goal, moby->position);
                vars->goal[2] = *(float *)(record + 0x38) + 1.0f;
                if ((unsigned char)(s8)moby->state == 6)
                    fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                vars->aim.position[1] - moby->position[1]);
                actor_move_local_axes(moby, 1, basis.direction, basis.inverse,
                    fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                vars->aim.position[1] - moby->position[1]),
                    0.0f, 5.0f, 12.0f, 10.0f, 10.0f, 10.0f, 10.0f, 0.02f, 6.0f);
                distance = vec_distance_xy(moby->position, vars->aim.position);
                moby_transform_joint_to_world(moby, 4, target);
                FastVecSub(offset, vars->aim.position, vars->aim.position);
                FastVecScale(offset, offset, 0.0f);
                FastVecAdd(offset, offset, vars->aim.position);
                vars->joint1_turn.goal[1] = fast_arc_tan(vec_distance_xy(vars->aim.position, target), target[2] - vars->aim.position[2]);
                moby_update_eased_node(moby, &vars->joint1_turn, 1, 0.03f, 0.3f);
                if (distance < vars->blast_scale * 20.0f) {
                    if (moby->next_seq != 4) {
                        moby->anim_speed = 0.5f;
                        if (moby->next_seq != 3) anim_start_blended(moby, 3, 0, 10);
                    } else if ((unsigned char)(s8)moby->seq == moby->next_seq && ((s8)moby->anim_flags & MOBY_ANIM_ENDED)) {
                        moby->anim_speed = 0.5f;
                        anim_start_blended(moby, 3, 0, 10);
                    }
                    moby_transform_joint_point(moby, 1, joint);
                    vec_scale_to_length(velocity, joint, 0.3333333432674408f);
                    FastVecAdd(velocity, velocity, vars->movement);
                    FastVecScale(acceleration, velocity, 1.0f / IntToFloat(6));
                    if ((unsigned char)(s8)moby->seq == 3) {
                        phase = moby_get_anim_value(moby);
                        if (phase >= 4.0f) {
                            if (phase < 4.4f) {
                                FastVecSub(shot, vars->aim.position, target);
                                vec_scale_to_length(shot, shot, 0.3333333432674408f);
                                part_spawn_spinning_effect_moby(moby, shot, target, 0, 0, vars->shot_speed);
                                vars->shot_count += 1.0f;
                            }
                        }
                        if (vars->shot_count == 4.0f) {
                            vars->shot_count = 0.0f;
                            if (moby->next_seq != 4) anim_start_blended(moby, 4, 0, 10);
                            moby->anim_speed = 0.5f;
                        }
                    }
                } else {
                    moby->anim_speed = 1.0f;
                    if (moby->next_seq != 0) anim_start_blended(moby, 0, 0, 10);
                }
            }
            break;
        }
        case 8: {
            float local[4], direction[4], velocity[4];
            char *rec, *effect;
            int i;
            /* Retail reads sp+0x10 here without initializing it on this path. */
            FastVecSub(direction, g_hero_l06_position, local);
            vec_scale_to_length(direction, direction, 1.0f);
            part_spawn_blast_effect_moby(moby, moby->position, direction, 5.0f);
            PlayMobySound(3, 0, moby);
            if (vars->sound != -1) {
                rec = VOICE_ROW(vars->sound);
                if ((char *)((VoicePoolRow *)rec)->voice.moby == moby && ((VoicePoolRow *)rec)->voice.state)
                    snd_stop_voice(vars->sound);
            }
            vars->sound = -1;
            for (i = 0; i < 6; ++i) {
                vec_random_direction(velocity, 0.13333334028720856f, 0.20000001788139343f);
                velocity[2] = math_fabs(velocity[2]) * 2.5f;
                FastVecAdd(velocity, velocity, g_effect_vector);
                effect = cam_moby_create(moby, 1, moby->oclass, i, moby->position, moby->rot, velocity, 255, 30.0f, 15.0f);
                *(void (**)(void))(effect + 0x64) = moby_fade_out_update;
            }
            SetDeathBits(moby, 0, 3);
            DeleteMoby(moby);
            return;
        }
        default:
            break;
        }
        actor_tick_timers_spawn_dust(moby);
    }
    return;
}
