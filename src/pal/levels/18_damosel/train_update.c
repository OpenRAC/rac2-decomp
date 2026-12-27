/* train_update_l18_pal, the PAL copy of train_update_l18: the same C at 50 Hz (frame constants
   rescaled, tick counts through PAL_FRAMES(x)).
   Per-frame update of the grelbin-style effect moby (L18, L19 and L20): a seven-state switch that
   blends the instance's colors and vectors from the state timer, steps the timer, and
   handles the hero hit loop and the sound slots. Needs -g and -ffast-math (min/max). */
#include "common.h"
#include "structs/path.h"
#include "globals/player_stats.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/render.h"

/* the frame counter of the effect moby, a u16 at +0x96 */
static inline u16 moby_timer(Moby *moby)
{
    return moby->state_time;
}

/* the moby's per-instance variables (m + 0x68) */
typedef struct {
    u8 pad0[8];
    s32 i8;
    u8 padC[0x14];
    f32 v20[4][4];
    f32 v60[4];
    f32 v70[4];
    f32 v80[4];
    f32 v90[4];
    f32 vA0[4];
    s32 iB0;
    s32 iB4;
    s32 iB8;
    s32 iBC;
    f32 fC0;
    s32 iC4;
    s32 iC8;
    s32 iCC;
    f32 fD0;
    s32 iD4;
    f32 fD8;
    f32 fDC;
    s32 iE0;
    s32 iE4;
} PvVars;

extern PlayerStats g_player_stats __attribute__((sda));
extern int g_is_pal_video[] __attribute__((sda));
extern CameraSystem g_camera_l18;
extern LevelPath *g_paths_l18[];
extern Moby *g_moby_pool_start_l18[] __attribute__((sda));
extern char *g_nearby_mobys_l18[];
extern f32 g_train_value_mid_l18[] __attribute__((sda));
extern f32 g_train_value_high_l18[] __attribute__((sda));
extern f32 g_train_sink_rate __attribute__((sda));
extern f32 g_train_turn_angle __attribute__((sda));
extern f32 g_train_offset_vector_a[4] __attribute__((sda));
extern f32 g_train_hit_radius_l18 __attribute__((sda));
extern f32 g_train_push_speed_forward __attribute__((sda));
extern f32 g_train_push_speed_back __attribute__((sda));
extern int g_train_timer_start __attribute__((sda));
extern f32 g_train_offset_vector_b[4] __attribute__((sda));
extern int g_train_flash_count __attribute__((sda));
extern f32 g_train_flash_scale_min __attribute__((sda));
extern f32 g_train_flash_scale_max __attribute__((sda));
extern f32 g_train_speed_min_l18 __attribute__((sda));
extern f32 g_train_speed_max_l18 __attribute__((sda));
extern f32 g_train_speed_a __attribute__((sda));
extern f32 g_train_speed_b __attribute__((sda));
extern f32 g_train_speed_by_video[2] __attribute__((sda));
extern f32 g_train_accel_by_video_l18[2] __attribute__((sda));
extern f32 g_train_phase_one_frames __attribute__((sda));
extern f32 g_train_drag_by_video_l18[2] __attribute__((sda));
extern f32 g_train_phase_two_frames __attribute__((sda));
extern f32 g_train_offset_vector_c[4] __attribute__((sda));
extern f32 g_train_offset_vector_d[4] __attribute__((sda));
extern f32 g_train_value_low_l18 __attribute__((sda));
extern int g_train_color_table[] __attribute__((sda));
extern int g_level_frame_count_l18 __attribute__((sda));
extern char g_train_draw_callback_b[];
extern char g_train_draw_callback_a[];
extern char g_train_draw_callback_first[];

extern int coll_process_hit(float, void *, int, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern float fast_vec_dist(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern float FastAddRotations(float, float);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern int FastTweenColor(float, int, int);
extern int math_random_int_below(int);
extern float math_random_float_range(float, float);
extern char *SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void protopet_start_enter_anim(char *, int);

/* Updates the train: it rides its rail path or follows another object, speeds up and slows down, falls when released, and plays its sounds and effects. (PAL: 50 Hz timings) */
void train_update_l18_pal(Moby *moby)
{
    f32 pos[4] __attribute__((aligned(16)));
    f32 rot[4] __attribute__((aligned(16)));
    f32 vm[3][4] __attribute__((aligned(16)));
    PvVars *vars;
    LevelPath *path;
    MobyClass *class_def;
    Moby *class_table;
    Moby *class_table2;
    char *sound;
    char *target;
    int hit_count;
    int i;
    int k;
    int parent_index;
    int saved_state;
    int j;
    float flash_speed;
    float hit_strength;
    float r;

    vars = moby->pvars;
    qcopy(pos, moby->position);
    qcopy(rot, moby->rot);
    if (vars->iD4 != -1 && coll_point_inside_region((char *)g_camera_l18.pos, vars->iD4) != 0) {
        protopet_start_enter_anim(moby, 0);
    }
    if (vars->iE0 > 0) {
        fast_dec_word_timer(&vars->iE0);
        if (vars->iE0 < 2) {
            hero_record_play_counters();
        }
    }
    switch (moby->state) {
    case 0:
        qcopy(vars->v60, moby->position);
        qcopy(vars->v70, moby->rot);
        if (vars->iB0 != -1) {
            vars->fD8 = 0.0f;
            path = g_paths_l18[vars->iB0];
            r = 1.0f / fast_vec_dist((char *)path->points, &path->points[1]);
            vars->fDC = r * (PAL_SPEED(PER_SEC(1)) * vars->fD0);
            qcopy(moby->position, path->points);
            vars->iE0 = -1;
        }
        if (moby->oclass != MOBY_CLASS_TRAIN && moby->oclass != MOBY_CLASS_TRAIN_3) {
            vars->i8 = 0;
        }
        if (vars->iC8 != -1) {
            FastVecSub(vars->vA0, moby->position, g_moby_pool_start_l18[0][vars->iC8].position);
            invert_rotation_matrix(vm[0], g_moby_pool_start_l18[0][vars->iC8].rot_rows);
            matrix_mul_vec3(vars->vA0, vars->vA0, vm[0]);
        }
        if (vars->iB4 != -1) {
            moby->flags |= MOBY_HIDDEN;
            moby_set_state(moby, 4, -1);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    /* Waits until the hero enters the start cuboid. */
    case 4:
        if (moby_enters_state(moby) != 0) {
            moby->flags |= MOBY_HIDDEN;
        }
        if (IsPointInCuboid(g_hero.motion.pos, vars->iB4) != 0) {
            if (vars->iC8 == -1) {
                moby->flags |= MOBY_OWN_MATRIX;
                vec_scale_to_length(moby->rot_rows, moby->rot_rows, 0.03234f);
                moby_set_state(moby, 7, -1);
            } else {
                moby_set_state(moby, 1, -1);
            }
        }
        break;
    case 1:
        if (moby_enters_state(moby) != 0) {
            vec_scale_to_length(vars->v80, moby->rot_rows, vars->fD0 * PAL_SPEED(PER_SEC(1)));
        }
        if (vars->iB0 != -1) {
            path_sample_position(g_paths_l18[vars->iB0], 0, moby->position, moby->rot, 0, vars->fD8);
            vars->fD8 = vars->fD8 + vars->fDC;
        } else {
            if (vars->iC8 != -1) {
                class_table = g_moby_pool_start_l18[0];
                moby->flags = class_table[vars->iC8].flags;
                moby->alpha = class_table[vars->iC8].alpha;
                class_table2 = g_moby_pool_start_l18[0];
                moby->flags = class_table2[vars->iC8].flags;
                moby->collision = class_table2[vars->iC8].collision;
                parent_index = vars->iC8;
                for (k = 0; k < 4; k++) {
                    qcopy((u8 *)moby + 0xC0 + k * 16, class_table2[parent_index].rot_rows[k]);
                }
                matrix_mul_vec3(vm[0], vars->vA0, moby->rot_rows);
                FastVecAdd(moby->position, vm[0], g_moby_pool_start_l18[0][vars->iC8].position);
            } else {
                FastVecAdd(moby->position, moby->position, vars->v80);
            }
            if (vars->iE4 == -1
                || *(char **)((sound = VOICE_ROW(vars->iE4)) + 0x88) != moby
                || ((VoicePoolRow *)sound)->voice.state == VOICE_FREE) {
                vars->iE4 = snd_play_from_class_bank(0, 4, moby, 0xD5C);
            }
            if (vars->iB8 != -1 && vars->iC8 == -1 && IsPointInCuboid(moby->position, vars->iB8) != 0) {
                if (vars->iE4 != -1) {
                    sound = VOICE_ROW(vars->iE4);
                    if ((char *)((VoicePoolRow *)sound)->voice.moby == moby && ((VoicePoolRow *)sound)->voice.state != VOICE_FREE) {
                        snd_stop_voice(vars->iE4);
                    }
                }
                vars->iE4 = -1;
                if (moby->oclass == MOBY_CLASS_TRAIN || moby->oclass == MOBY_CLASS_TRAIN_3) {
                    moby_set_state(moby, 5, -1);
                } else {
                    moby_set_state(moby, 6, -1);
                }
            }
        }
        if (moby->oclass == MOBY_CLASS_TRAIN) {
            matrix_mul_vec3(vm[0], g_train_offset_vector_a, moby->rot_rows);
            FastVecAdd(vm[0], vm[0], moby->position);
            hit_count = coll_process_hit(g_train_hit_radius_l18, vm[0], 0, moby, 0);
            if (hit_count != 0) {
                for (j = 0; j < hit_count; j++) {
                    target = g_nearby_mobys_l18[j];
                    if (target == g_hero.moby) {
                        FastVecScale(vm[1], moby->rot_rows, -g_train_push_speed_back);
                        vm[1][2] = g_train_push_speed_back * 4.0f;
                        vm[1][3] = HIT_PUSH_MARK;
                        hero_set_move_state_l18(HERO_STATE_IDLE, 1);
                        hit_strength = (f32)g_player_stats.max_health * 30.0f;
                        moby_queue_hit(target, moby, 0x10001, g_hero.motion.pos, vm[1], hit_strength > 100.0f ? hit_strength : 100.0f);
                        vars->iE0 = PAL_FRAMES(g_train_timer_start);
                        SpawnExplosion(g_hero.motion.pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1.0f, 20.0f, 1, 1, 0, 0);
                    } else {
                        FastVecScale(vm[1], moby->rot_rows, g_train_push_speed_forward);
                        vm[1][3] = HIT_PUSH_MARK;
                        vm[1][2] = g_train_push_speed_forward * 4.0f;
                        moby_queue_hit(target, moby, 0x10001, target + 0x10, vm[1], 50.0f);
                    }
                }
            }
            part_spawn_upward(moby);
            if (moby->in_view != 0 && (g_level_frame_count_l18 & 0xF) == (((int)moby >> 8) & 0xF)) {
                for (i = 0; i < g_train_flash_count; i++) {
                    matrix_mul_vec3(vm[1], g_train_offset_vector_b, moby->rot_rows);
                    FastVecAdd(vm[1], vm[1], moby->position);
                    flash_speed = math_random_float_range(g_train_speed_min_l18, g_train_speed_max_l18) * PAL_SPEED(PER_SEC(1));
                    vec_scale_to_length(vm[2], moby->rot_rows[1], math_random_int_below(2) != 0 ? -flash_speed : flash_speed);
                    vm[2][2] = math_random_float_range(-PAL_SPEED(PER_SEC(5)), PAL_SPEED(PER_SEC(1)));
                    vm[2][3] = -0.012f;
                    part_spawn_white_flash(vm[1], vm[2], 0, math_random_float_range(g_train_flash_scale_min, g_train_flash_scale_max));
                }
            }
        }
        break;
    /* Released: turns and falls away. */
    case 5:
        moby_enters_state(moby);
        r = g_train_turn_angle * PAL_SPEED(DEG_PER_SEC(1));
        vars->v80[2] = vars->v80[2] - g_train_sink_rate * PAL_ACCEL(PER_SEC_SQ(1));
        moby->rot[1] = FastAddRotations(moby->rot[1], r);
        FastVecAdd(moby->position, moby->position, vars->v80);
        break;
    /* End of the line: speeds up while fading out, then either goes back to the start or is
       removed. */
    case 6:
        if (moby_enters_state(moby) != 0) {
            moby->command = 0;
            moby->state_time = 0;
            *(u16 *)((u8 *)moby + 0x34) |= 0x100;
            vars->fC0 = g_train_value_low_l18;
            matrix_mul_vec3(vars->v90, g_train_offset_vector_c, moby->rot_rows);
            FastVecAdd(vars->v90, moby->position, vars->v90);
            vec_scale_to_length(vars->v80, moby->rot_rows, g_train_speed_a * PAL_SPEED(PER_SEC(1)));
            moby->flags |= MOBY_SEE_THROUGH;
            snd_play_from_class_bank(1, 0, moby, 0xD5C);
            if (moby->in_view != 0) {
                part_spawn_spray(moby);
            }
        } else if (moby->command == 0) {
            FastVecScale(moby->rot_rows, moby->rot_rows, g_train_accel_by_video_l18[g_is_pal_video[0] != 0] * PAL_SPEED(PER_SEC(1)) + 1.0f);
            vars->fC0 = g_train_value_low_l18 + (g_train_value_mid_l18[0] - g_train_value_low_l18) * (IntToFloat(moby_timer(moby)) / ((g_train_phase_one_frames * 5.0f + 2.0f) / 6.0f));
            vars->iC4 = FastTweenColor(IntToFloat(moby_timer(moby)) / ((g_train_phase_one_frames * 5.0f + 2.0f) / 6.0f), g_train_color_table[0], g_train_color_table[1]);
            if (((g_train_phase_one_frames * 5.0f + 2.0f) / 6.0f) < (f32)moby_timer(moby)) {
                moby->command = 1;
                vec_scale_to_length(vars->v80, moby->rot_rows, g_train_speed_b * PAL_SPEED(PER_SEC(1)));
                moby->state_time = 0;
            }
        } else if (moby->command == 1) {
            FastVecScale(moby->rot_rows, moby->rot_rows, 1.0f - g_train_drag_by_video_l18[g_is_pal_video[0] != 0] * PAL_SPEED(PER_SEC(1)));
            vars->fC0 = g_train_value_mid_l18[0] + (g_train_value_high_l18[0] - g_train_value_mid_l18[0]) * (IntToFloat(moby_timer(moby)) / ((g_train_phase_two_frames * 5.0f + 2.0f) / 6.0f));
            vars->iC4 = FastTweenColor(IntToFloat(moby_timer(moby)) / ((g_train_phase_two_frames * 5.0f + 2.0f) / 6.0f), g_train_color_table[1], g_train_color_table[2]);
            moby->alpha = FloatToInt((1.0f - IntToFloat(moby_timer(moby)) / ((g_train_phase_two_frames * 5.0f + 2.0f) / 6.0f)) * 128.0f);
            if (g_train_phase_two_frames < (f32)moby_timer(moby) || moby->rot_rows[2][2] < 0.0f) {
                if (vars->iBC != 0) {
                    vars->fD8 = 0.0f;
                    qcopy(moby->position, vars->v60);
                    qcopy(moby->rot, vars->v70);
                    moby_set_state(moby, 7, -1);
                } else {
                    moby->flags &= ~MOBY_OWN_MATRIX;
                    protopet_start_enter_anim(moby, 1);
                }
            }
        }
        if (moby->in_view != 0) {
            gfx_queue_draw_callback(g_train_draw_callback_b, moby);
            gfx_queue_draw_callback(g_train_draw_callback_a, moby);
            gfx_add_draw_callback_first(g_train_draw_callback_first, moby);
        }
        FastVecAdd(moby->position, moby->position, vars->v80);
        break;
    /* Reappears, fading in while it slows to its normal speed. */
    case 7:
        if (moby_enters_state(moby) != 0) {
            moby->command = 1;
            moby->state_time = 0;
            *(u16 *)((u8 *)moby + 0x34) = (moby->flags & ~MOBY_HIDDEN) | MOBY_OWN_MATRIX;
            vars->fC0 = g_train_value_low_l18;
            moby->alpha = 0;
            for (i = 0; i < 3; i++) {
                vec_scale_to_length(vm[i], (u8 *)moby + 0xC0 + i * 0x10, 1.0f);
            }
            matrix_mul_vec3(vars->v90, g_train_offset_vector_d, vm[0]);
            FastVecScale(vars->v90, vars->v90, IntToFloat(vars->iCC) + 1.0f);
            FastVecAdd(vars->v90, moby->position, vars->v90);
            vec_scale_to_length(vars->v80, moby->rot_rows, (IntToFloat(vars->iCC) + 1.0f) * (PAL_SPEED(PER_SEC(1)) * g_train_speed_by_video[g_is_pal_video[0] != 0]));
            moby->flags |= MOBY_SEE_THROUGH;
            if (moby->in_view != 0) {
                part_spawn_spray(moby);
            }
            snd_play_from_class_bank(1, 0, moby, 0xD5C);
        } else if (moby->command == 1) {
            FastVecScale(moby->rot_rows, moby->rot_rows, 1.0f / (1.0f - g_train_drag_by_video_l18[g_is_pal_video[0] != 0] * PAL_SPEED(PER_SEC(1))));
            vars->fC0 = g_train_value_high_l18[0] + (g_train_value_mid_l18[0] - g_train_value_high_l18[0]) * (IntToFloat(moby_timer(moby)) / ((g_train_phase_two_frames * 5.0f + 2.0f) / 6.0f));
            vars->iC4 = FastTweenColor(IntToFloat(moby_timer(moby)) / ((g_train_phase_two_frames * 5.0f + 2.0f) / 6.0f), g_train_color_table[2], g_train_color_table[1]);
            moby->alpha = FloatToInt(IntToFloat(moby_timer(moby)) * 128.0f / ((g_train_phase_two_frames * 5.0f + 2.0f) / 6.0f));
            if (g_train_phase_two_frames < (f32)moby_timer(moby) || moby->rot_rows[2][2] < 0.0f) {
                moby->alpha = 0x80;
                moby->command = 0;
                moby->flags &= ~MOBY_SEE_THROUGH;
                vec_scale_to_length(vars->v80, moby->rot_rows, vars->fD0 * PAL_SPEED(PER_SEC(1)));
                moby->state_time = 0;
            }
        } else if (moby->command == 0) {
            FastVecScale(moby->rot_rows, moby->rot_rows, 1.0f / (g_train_accel_by_video_l18[g_is_pal_video[0] != 0] * PAL_SPEED(PER_SEC(1)) + 1.0f));
            vars->fC0 = g_train_value_mid_l18[0] + (g_train_value_low_l18 - g_train_value_mid_l18[0]) * (IntToFloat(moby_timer(moby)) / ((g_train_phase_one_frames * 5.0f + 2.0f) / 6.0f));
            vars->iC4 = FastTweenColor(IntToFloat(moby_timer(moby)) / ((g_train_phase_one_frames * 5.0f + 2.0f) / 6.0f), g_train_color_table[1], g_train_color_table[0]);
            if (((g_train_phase_one_frames * 5.0f + 2.0f) / 6.0f) < (f32)moby_timer(moby)) {
                moby->flags &= ~MOBY_OWN_MATRIX;
                moby_set_state(moby, 1, -1);
            }
        }
        if (vars->iE4 == -1
            || *(char **)((sound = VOICE_ROW(vars->iE4)) + 0x88) != moby
            || ((VoicePoolRow *)sound)->voice.state == VOICE_FREE) {
            vars->iE4 = snd_play_from_class_bank(0, 4, moby, 0xD5C);
        }
        if (moby->in_view != 0) {
            gfx_queue_draw_callback(g_train_draw_callback_b, moby);
            gfx_queue_draw_callback(g_train_draw_callback_a, moby);
            gfx_add_draw_callback_first(g_train_draw_callback_first, moby);
        }
        FastVecAdd(moby->position, moby->position, vars->v80);
        break;
    case 2:
        if (vars->iD4 != -1 && coll_point_inside_region((char *)g_camera_l18.pos, vars->iD4) == 0) {
            class_def = moby->pclass;
            saved_state = moby->prev_state;
            moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            moby->collision = class_def->collision;
            moby->collision = class_def->collision;
            moby->state = saved_state;
        }
        break;
    }
    FastVecSub(vm[0], moby->position, pos);
    moby_ride_from_poses(vars->v20, vm[0], rot, moby->rot);
    if (moby->position[2] < 85.0f && moby->state == 5) {
        SpawnExplosion(moby->position, 0, 5, 0, 5, 0x14, 0, 0, 4.0f, 0.0f, 1, 0, 0, 0);
        protopet_start_enter_anim(moby, 1);
    }
    if (moby_timer(moby) < 0xFFFF) {
        moby->state_time = moby_timer(moby) + 1;
    }
    
}
