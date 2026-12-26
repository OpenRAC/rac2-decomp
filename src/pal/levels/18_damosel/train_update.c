/* func_PAL_L18_003FF850, the PAL copy of func_L18_003FB708: the same C at 50 Hz (frame constants
   rescaled, tick counts through (x * 5 + 2) / 6).
   Per-frame update of the grelbin-style effect moby (L18, L19 and L20): a seven-state switch that
   blends the instance's colors and vectors from the state timer, steps the timer, and
   handles the hero hit loop and the sound slots. Needs -g and -ffast-math (min/max). */
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/render.h"
#include "game/particles.h"
#include "game/collision.h"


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

/* one 0x100-byte record of the level's moby-class table at D_L18_001B281C */
typedef struct {
    u8 pad0[0x10];
    f32 pos[4];
    u8 pad20[3];
    u8 b23;
    u8 pad24[0x10];
    u16 h34;
    u8 pad36[0x62];
    s32 i98;
    u8 pad9C[0x24];
    f32 mat[4][4];
} ClassRec;

extern int g_player_stats[] __attribute__((sda));
extern int g_is_pal_video[] __attribute__((sda));
extern char g_camera_l18_position[];
extern char *g_path_l18_table[];
extern ClassRec *g_moby_l18_table[] __attribute__((sda));
extern char *g_nearby_hit_targets[];
extern f32 g_train_l18_value_mid[] __attribute__((sda));
extern f32 g_train_l18_value_high[] __attribute__((sda));
extern f32 g_train_sink_rate __attribute__((sda));
extern f32 g_train_turn_angle __attribute__((sda));
extern f32 g_train_offset_vector_a[4] __attribute__((sda));
extern f32 g_train_l18_hit_radius __attribute__((sda));
extern f32 g_train_push_speed_forward __attribute__((sda));
extern f32 g_train_push_speed_back __attribute__((sda));
extern int g_train_timer_start __attribute__((sda));
extern f32 g_train_offset_vector_b[4] __attribute__((sda));
extern int g_train_flash_count __attribute__((sda));
extern f32 g_train_flash_scale_min __attribute__((sda));
extern f32 g_train_flash_scale_max __attribute__((sda));
extern f32 g_train_l18_speed_min __attribute__((sda));
extern f32 g_train_l18_speed_max __attribute__((sda));
extern f32 g_train_speed_a __attribute__((sda));
extern f32 g_train_speed_b __attribute__((sda));
extern f32 g_train_speed_by_video[2] __attribute__((sda));
extern f32 g_train_l18_accel_by_video[2] __attribute__((sda));
extern f32 g_train_phase_one_frames __attribute__((sda));
extern f32 g_train_l18_drag_by_video[2] __attribute__((sda));
extern f32 g_train_phase_two_frames __attribute__((sda));
extern f32 g_train_offset_vector_c[4] __attribute__((sda));
extern f32 g_train_offset_vector_d[4] __attribute__((sda));
extern f32 g_train_l18_value_low __attribute__((sda));
extern int g_train_color_table[] __attribute__((sda));
extern int g_frame_l18_counter __attribute__((sda));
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
extern void moby_queue_hit(void *, void *, int, void *, void *, float);
extern void part_spawn_white_flash(void *, void *, int, float);
extern char *SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void protopet_start_enter_anim(char *, int);
extern void part_spawn_upward(char *);
extern void part_spawn_spray(char *);

/* Updates the train: it rides its rail path or follows another object, speeds up and slows down, falls when released, and plays its sounds and effects. (PAL: 50 Hz timings) */
void train_l18_update_pal(Moby *moby)
{
    f32 pos[4] __attribute__((aligned(16)));
    f32 rot[4] __attribute__((aligned(16)));
    f32 vm[3][4] __attribute__((aligned(16)));
    PvVars *vars;
    char *path;
    char *rec;
    ClassRec *table;
    ClassRec *table2;
    char *src;
    char *voice;
    char *target;
    int hit_count;
    int i;
    int k;
    int record_index;
    int saved_state;
    int j;
    float speed;
    float damage;
    float ratio;

    vars = moby->pvars;
    qcopy(pos, moby->position);
    qcopy(rot, moby->rot);
    if (vars->iD4 != -1 && coll_point_inside_region(g_camera_l18_position, vars->iD4) != 0) {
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
            path = g_path_l18_table[vars->iB0];
            ratio = 1.0f / fast_vec_dist(path + 0x10, path + 0x20);
            vars->fDC = ratio * (0.020000001f * vars->fD0);
            qcopy(moby->position, path + 0x10);
            vars->iE0 = -1;
        }
        if (moby->oclass != MOBY_CLASS_TRAIN && moby->oclass != 0x11CF) {
            vars->i8 = 0;
        }
        if (vars->iC8 != -1) {
            FastVecSub(vars->vA0, moby->position, g_moby_l18_table[0][vars->iC8].pos);
            invert_rotation_matrix(vm[0], (float *)g_moby_l18_table[0][vars->iC8].mat);
            matrix_mul_vec3(vars->vA0, vars->vA0, vm[0]);
        }
        if (vars->iB4 != -1) {
            moby->flags |= 1;
            moby_set_state(moby, 4, -1);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 4:
        if (flag_set_first_pending(moby) != 0) {
            moby->flags |= 1;
        }
        if (IsPointInCuboid(g_hero.motion.pos, vars->iB4) != 0) {
            if (vars->iC8 == -1) {
                moby->flags |= 0x100;
                vec_scale_to_length(moby->rot_rows, moby->rot_rows, 0.03234f);
                moby_set_state(moby, 7, -1);
            } else {
                moby_set_state(moby, 1, -1);
            }
        }
        break;
    case 1:
        if (flag_set_first_pending(moby) != 0) {
            vec_scale_to_length(vars->v80, moby->rot_rows, vars->fD0 * 0.020000001f);
        }
        if (vars->iB0 != -1) {
            path_sample_position(g_path_l18_table[vars->iB0], 0, moby->position, moby->rot, 0, vars->fD8);
            vars->fD8 = vars->fD8 + vars->fDC;
        } else {
            if (vars->iC8 != -1) {
                table = g_moby_l18_table[0];
                moby->flags = table[vars->iC8].h34;
                moby->alpha = table[vars->iC8].b23;
                table2 = g_moby_l18_table[0];
                moby->flags = table2[vars->iC8].h34;
                moby->collision = table2[vars->iC8].i98;
                record_index = vars->iC8;
                for (k = 0; k < 4; k++) {
                    qcopy((char *)moby + 0xC0 + k * 16, table2[record_index].mat[k]);
                }
                matrix_mul_vec3(vm[0], vars->vA0, moby->rot_rows);
                FastVecAdd(moby->position, vm[0], g_moby_l18_table[0][vars->iC8].pos);
            } else {
                FastVecAdd(moby->position, moby->position, vars->v80);
            }
            if (vars->iE4 == -1
                || *(char **)((voice = VOICE_ROW(vars->iE4)) + 0x88) != moby
                || ((VoicePoolRow *)voice)->voice.state == VOICE_FREE) {
                vars->iE4 = snd_play_from_class_bank(0, 4, moby, 0xD5C);
            }
            if (vars->iB8 != -1 && vars->iC8 == -1 && IsPointInCuboid(moby->position, vars->iB8) != 0) {
                if (vars->iE4 != -1) {
                    voice = VOICE_ROW(vars->iE4);
                    if ((char *)((VoicePoolRow *)voice)->voice.moby == moby && ((VoicePoolRow *)voice)->voice.state != VOICE_FREE) {
                        snd_stop_voice(vars->iE4);
                    }
                }
                vars->iE4 = -1;
                if (moby->oclass == MOBY_CLASS_TRAIN || moby->oclass == 0x11CF) {
                    moby_set_state(moby, 5, -1);
                } else {
                    moby_set_state(moby, 6, -1);
                }
            }
        }
        if (moby->oclass == MOBY_CLASS_TRAIN) {
            matrix_mul_vec3(vm[0], g_train_offset_vector_a, moby->rot_rows);
            FastVecAdd(vm[0], vm[0], moby->position);
            hit_count = coll_process_hit(g_train_l18_hit_radius, vm[0], 0, moby, 0);
            if (hit_count != 0) {
                for (j = 0; j < hit_count; j++) {
                    target = g_nearby_hit_targets[j];
                    if (target == g_hero.moby) {
                        FastVecScale(vm[1], moby->rot_rows, -g_train_push_speed_back);
                        vm[1][2] = g_train_push_speed_back * 4.0f;
                        vm[1][3] = HIT_PUSH_MARK;
                        hero_l18_set_move_state(HERO_STATE_IDLE, 1);
                        damage = (f32)g_player_stats[0] * 30.0f;
                        moby_queue_hit(target, moby, 0x10001, g_hero.motion.pos, vm[1], damage > 100.0f ? damage : 100.0f);
                        vars->iE0 = (g_train_timer_start * 5 + 2) / 6;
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
            if (moby->in_view != 0 && (g_frame_l18_counter & 0xF) == (((int)moby >> 8) & 0xF)) {
                for (i = 0; i < g_train_flash_count; i++) {
                    matrix_mul_vec3(vm[1], g_train_offset_vector_b, moby->rot_rows);
                    FastVecAdd(vm[1], vm[1], moby->position);
                    speed = math_random_float_range(g_train_l18_speed_min, g_train_l18_speed_max) * 0.020000001f;
                    vec_scale_to_length(vm[2], moby->rot_rows[1], math_random_int_below(2) != 0 ? -speed : speed);
                    vm[2][2] = math_random_float_range(-0.10000001f, 0.020000001f);
                    vm[2][3] = -0.012f;
                    part_spawn_white_flash(vm[1], vm[2], 0, math_random_float_range(g_train_flash_scale_min, g_train_flash_scale_max));
                }
            }
        }
        break;
    case 5:
        flag_set_first_pending(moby);
        ratio = g_train_turn_angle * 0.0003490659f;
        vars->v80[2] = vars->v80[2] - g_train_sink_rate * 0.00040000002f;
        moby->rot[1] = FastAddRotations(moby->rot[1], ratio);
        FastVecAdd(moby->position, moby->position, vars->v80);
        break;
    case 6:
        if (flag_set_first_pending(moby) != 0) {
            moby->command = 0;
            moby->state_time = 0;
            *(u16 *)((char *)moby + 0x34) |= 0x100;
            vars->fC0 = g_train_l18_value_low;
            matrix_mul_vec3(vars->v90, g_train_offset_vector_c, moby->rot_rows);
            FastVecAdd(vars->v90, moby->position, vars->v90);
            vec_scale_to_length(vars->v80, moby->rot_rows, g_train_speed_a * 0.020000001f);
            moby->flags |= 8;
            snd_play_from_class_bank(1, 0, moby, 0xD5C);
            if (moby->in_view != 0) {
                part_spawn_spray(moby);
            }
        } else if (moby->command == 0) {
            FastVecScale(moby->rot_rows, moby->rot_rows, g_train_l18_accel_by_video[g_is_pal_video[0] != 0] * 0.020000001f + 1.0f);
            vars->fC0 = g_train_l18_value_low + (g_train_l18_value_mid[0] - g_train_l18_value_low) * (IntToFloat(moby_timer(moby)) / ((g_train_phase_one_frames * 5.0f + 2.0f) / 6.0f));
            vars->iC4 = FastTweenColor(IntToFloat(moby_timer(moby)) / ((g_train_phase_one_frames * 5.0f + 2.0f) / 6.0f), g_train_color_table[0], g_train_color_table[1]);
            if (((g_train_phase_one_frames * 5.0f + 2.0f) / 6.0f) < (f32)moby_timer(moby)) {
                moby->command = 1;
                vec_scale_to_length(vars->v80, moby->rot_rows, g_train_speed_b * 0.020000001f);
                moby->state_time = 0;
            }
        } else if (moby->command == 1) {
            FastVecScale(moby->rot_rows, moby->rot_rows, 1.0f - g_train_l18_drag_by_video[g_is_pal_video[0] != 0] * 0.020000001f);
            vars->fC0 = g_train_l18_value_mid[0] + (g_train_l18_value_high[0] - g_train_l18_value_mid[0]) * (IntToFloat(moby_timer(moby)) / ((g_train_phase_two_frames * 5.0f + 2.0f) / 6.0f));
            vars->iC4 = FastTweenColor(IntToFloat(moby_timer(moby)) / ((g_train_phase_two_frames * 5.0f + 2.0f) / 6.0f), g_train_color_table[1], g_train_color_table[2]);
            moby->alpha = FloatToInt((1.0f - IntToFloat(moby_timer(moby)) / ((g_train_phase_two_frames * 5.0f + 2.0f) / 6.0f)) * 128.0f);
            if (g_train_phase_two_frames < (f32)moby_timer(moby) || moby->rot_rows[2][2] < 0.0f) {
                if (vars->iBC != 0) {
                    vars->fD8 = 0.0f;
                    qcopy(moby->position, vars->v60);
                    qcopy(moby->rot, vars->v70);
                    moby_set_state(moby, 7, -1);
                } else {
                    moby->flags &= ~0x100;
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
    case 7:
        if (flag_set_first_pending(moby) != 0) {
            moby->command = 1;
            moby->state_time = 0;
            *(u16 *)((char *)moby + 0x34) = (moby->flags & ~1) | 0x100;
            vars->fC0 = g_train_l18_value_low;
            moby->alpha = 0;
            for (i = 0; i < 3; i++) {
                vec_scale_to_length(vm[i], (char *)moby + 0xC0 + i * 0x10, 1.0f);
            }
            matrix_mul_vec3(vars->v90, g_train_offset_vector_d, vm[0]);
            FastVecScale(vars->v90, vars->v90, IntToFloat(vars->iCC) + 1.0f);
            FastVecAdd(vars->v90, moby->position, vars->v90);
            vec_scale_to_length(vars->v80, moby->rot_rows, (IntToFloat(vars->iCC) + 1.0f) * (0.020000001f * g_train_speed_by_video[g_is_pal_video[0] != 0]));
            moby->flags |= 8;
            if (moby->in_view != 0) {
                part_spawn_spray(moby);
            }
            snd_play_from_class_bank(1, 0, moby, 0xD5C);
        } else if (moby->command == 1) {
            FastVecScale(moby->rot_rows, moby->rot_rows, 1.0f / (1.0f - g_train_l18_drag_by_video[g_is_pal_video[0] != 0] * 0.020000001f));
            vars->fC0 = g_train_l18_value_high[0] + (g_train_l18_value_mid[0] - g_train_l18_value_high[0]) * (IntToFloat(moby_timer(moby)) / ((g_train_phase_two_frames * 5.0f + 2.0f) / 6.0f));
            vars->iC4 = FastTweenColor(IntToFloat(moby_timer(moby)) / ((g_train_phase_two_frames * 5.0f + 2.0f) / 6.0f), g_train_color_table[2], g_train_color_table[1]);
            moby->alpha = FloatToInt(IntToFloat(moby_timer(moby)) * 128.0f / ((g_train_phase_two_frames * 5.0f + 2.0f) / 6.0f));
            if (g_train_phase_two_frames < (f32)moby_timer(moby) || moby->rot_rows[2][2] < 0.0f) {
                moby->alpha = 0x80;
                moby->command = 0;
                moby->flags &= ~8;
                vec_scale_to_length(vars->v80, moby->rot_rows, vars->fD0 * 0.020000001f);
                moby->state_time = 0;
            }
        } else if (moby->command == 0) {
            FastVecScale(moby->rot_rows, moby->rot_rows, 1.0f / (g_train_l18_accel_by_video[g_is_pal_video[0] != 0] * 0.020000001f + 1.0f));
            vars->fC0 = g_train_l18_value_mid[0] + (g_train_l18_value_low - g_train_l18_value_mid[0]) * (IntToFloat(moby_timer(moby)) / ((g_train_phase_one_frames * 5.0f + 2.0f) / 6.0f));
            vars->iC4 = FastTweenColor(IntToFloat(moby_timer(moby)) / ((g_train_phase_one_frames * 5.0f + 2.0f) / 6.0f), g_train_color_table[1], g_train_color_table[0]);
            if (((g_train_phase_one_frames * 5.0f + 2.0f) / 6.0f) < (f32)moby_timer(moby)) {
                moby->flags &= ~0x100;
                moby_set_state(moby, 1, -1);
            }
        }
        if (vars->iE4 == -1
            || *(char **)((voice = VOICE_ROW(vars->iE4)) + 0x88) != moby
            || ((VoicePoolRow *)voice)->voice.state == VOICE_FREE) {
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
        if (vars->iD4 != -1 && coll_point_inside_region(g_camera_l18_position, vars->iD4) == 0) {
            rec = moby->pclass;
            saved_state = moby->prev_state;
            moby->flags = (moby->flags & 0xFFBE) | 0x1000;
            moby->collision = *(int *)(rec + 0x10);
            moby->collision = *(int *)(rec + 0x10);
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
