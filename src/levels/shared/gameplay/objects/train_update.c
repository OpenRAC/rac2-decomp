/* Per-frame update of the grelbin-style effect moby (L19 + L20): a seven-state switch that
   blends the instance's colors and vectors from the state timer, steps the timer, and
   handles the hero hit loop and the sound slots. Needs -force and -ffast-math (min/max). */
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"


/* the frame counter of the effect moby, a u16 at +0x96 */
static inline u16 moby_timer(Moby *moby)
{
    return moby->state_time;
}

/* the moby's per-instance variables (moby + 0x68) */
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

/* one 0x100-byte record of the level's moby-class table at D_L19_001B2A1C */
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

extern SoundVoices g_sound_state;
extern int g_player_stats[] __attribute__((sda));
extern int g_is_pal_video[] __attribute__((sda));
extern char g_hero_origin_vec[];
extern char *g_train_path_table[];
extern ClassRec *g_moby_l19_array[] __attribute__((sda));
extern char *g_impact_l19_moby_table[];
extern f32 g_train_l19_value_mid[] __attribute__((sda));
extern f32 g_train_l19_value_high[] __attribute__((sda));
extern f32 g_train_roll_speed __attribute__((sda));
extern f32 g_train_turn_speed __attribute__((sda));
extern f32 g_train_vector_a[4] __attribute__((sda));
extern f32 g_train_l19_hit_radius __attribute__((sda));
extern f32 g_train_scale_pos __attribute__((sda));
extern f32 g_train_scale_neg __attribute__((sda));
extern int g_train_state_value __attribute__((sda));
extern f32 g_train_vector_b[4] __attribute__((sda));
extern int g_train_effect_count __attribute__((sda));
extern f32 g_train_flash_min __attribute__((sda));
extern f32 g_train_flash_max __attribute__((sda));
extern f32 g_train_l19_speed_min __attribute__((sda));
extern f32 g_train_l19_speed_max __attribute__((sda));
extern f32 g_train_length_a __attribute__((sda));
extern f32 g_train_length_b __attribute__((sda));
extern f32 g_train_l19_accel_by_video[2] __attribute__((sda));
extern f32 g_train_stretch_by_video[2] __attribute__((sda));
extern f32 g_train_fade_duration_a __attribute__((sda));
extern f32 g_train_l19_drag_by_video[2] __attribute__((sda));
extern f32 g_train_fade_duration_b __attribute__((sda));
extern f32 g_train_vector_c[4] __attribute__((sda));
extern f32 g_train_vector_d[4] __attribute__((sda));
extern f32 g_train_l19_value_low __attribute__((sda));
extern int g_train_tween_colors[] __attribute__((sda));
extern int g_frame_l19_counter __attribute__((sda));
extern char g_train_draw_data_extra[];
extern char g_train_draw_data_main[];
extern char g_train_draw_data_first[];

extern int coll_process_hit(float, void *, int, void *, void *);
extern int fast_dec_word_timer(void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern float fast_vec_dist(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern void invert_rotation_matrix(float *, float *);
extern float FastAddRotations(float, float);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern int FastTweenColor(float, int, int);
extern void moby_set_state(char *, int, int);
extern int math_random_int_below(int);
extern float math_random_float_range(float, float);
extern void moby_queue_hit(void *, void *, int, void *, void *, float);
extern int IsPointInCuboid(void *, int);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern int flag_set_first_pending(char *);
extern void part_spawn_white_flash(void *, void *, int, float);
extern void path_sample_position(char *, int, void *, void *, int, float);
extern void snd_stop_voice(int);
extern int snd_play_from_class_bank(int, int, char *, int);
extern char *SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void hero_record_play_counters(void);
extern void gfx_add_draw_callback_first(void *, void *);
extern int coll_point_inside_region(void *, int);
extern void gfx_queue_draw_callback(void *, void *);
extern void protopet_start_enter_anim(char *, int);
extern void part_spawn_upward(char *);
extern void part_spawn_spray(char *);
extern s32 hero_l19_set_move_state(int, int);

/* Updates a Train moby: it follows its path or linked object, gets launched or fades in and out in several states, pushes the hero and objects it hits, and spawns sparks. */
void train_l19_update(Moby *moby)
{
    f32 pos[4] __attribute__((aligned(16)));
    f32 rot[4] __attribute__((aligned(16)));
    f32 vecs[3][4] __attribute__((aligned(16)));
    PvVars *vars;
    char *path;
    char *link_rec;
    ClassRec *records;
    ClassRec *records2;
    char *src;
    char *sound;
    char *target;
    int hit_count;
    int i;
    int row;
    int link_index;
    int saved_state;
    int hit_index;
    float speed;
    float force;
    float scale;

    vars = moby->pvars;
    qcopy(pos, moby->position);
    qcopy(rot, moby->rot);
    if (vars->iD4 != -1 && coll_point_inside_region(g_hero_origin_vec, vars->iD4) != 0) {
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
            path = g_train_path_table[vars->iB0];
            scale = 1.0f / fast_vec_dist(path + 0x10, path + 0x20);
            vars->fDC = scale * (0.016666668f * vars->fD0);
            qcopy(moby->position, path + 0x10);
            vars->iE0 = -1;
        }
        if (moby->oclass != MOBY_CLASS_TRAIN && moby->oclass != 0x11CF /* moby class 4559 */) {
            vars->i8 = 0;
        }
        if (vars->iC8 != -1) {
            FastVecSub(vars->vA0, moby->position, g_moby_l19_array[0][vars->iC8].pos);
            invert_rotation_matrix(vecs[0], (float *)g_moby_l19_array[0][vars->iC8].mat);
            matrix_mul_vec3(vars->vA0, vars->vA0, vecs[0]);
        }
        if (vars->iB4 != -1) {
            moby->flags |= MOBY_HIDDEN;
            moby_set_state(moby, 4, -1);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 4:
        if (flag_set_first_pending(moby) != 0) {
            moby->flags |= MOBY_HIDDEN;
        }
        if (IsPointInCuboid(&g_hero.motion, vars->iB4) != 0) {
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
        if (flag_set_first_pending(moby) != 0) {
            vec_scale_to_length(vars->v80, moby->rot_rows, vars->fD0 * 0.016666668f);
        }
        if (vars->iB0 != -1) {
            path_sample_position(g_train_path_table[vars->iB0], 0, moby->position, moby->rot, 0, vars->fD8);
            vars->fD8 = vars->fD8 + vars->fDC;
        } else {
            if (vars->iC8 != -1) {
                records = g_moby_l19_array[0];
                moby->flags = records[vars->iC8].h34;
                moby->alpha = records[vars->iC8].b23;
                records2 = g_moby_l19_array[0];
                moby->flags = records2[vars->iC8].h34;
                moby->collision = records2[vars->iC8].i98;
                link_index = vars->iC8;
                for (row = 0; row < 4; row++) {
                    qcopy((u8 *)moby + 0xC0 + row * 16, records2[link_index].mat[row]);
                }
                matrix_mul_vec3(vecs[0], vars->vA0, moby->rot_rows);
                FastVecAdd(moby->position, vecs[0], g_moby_l19_array[0][vars->iC8].pos);
            } else {
                FastVecAdd(moby->position, moby->position, vars->v80);
            }
            if (vars->iE4 == -1
                || *(char **)((sound = VOICE_ROW(vars->iE4)) + 0x88) != moby
                || ((VoicePoolRow *)sound)->voice.state == VOICE_FREE) {
                vars->iE4 = snd_play_from_class_bank(0, 4, moby, MOBY_CLASS_TRAIN_WITH_RAIL);
            }
            if (vars->iB8 != -1 && vars->iC8 == -1 && IsPointInCuboid(moby->position, vars->iB8) != 0) {
                if (vars->iE4 != -1) {
                    sound = VOICE_ROW(vars->iE4);
                    if ((char *)((VoicePoolRow *)sound)->voice.moby == moby && ((VoicePoolRow *)sound)->voice.state != VOICE_FREE) {
                        snd_stop_voice(vars->iE4);
                    }
                }
                vars->iE4 = -1;
                if (moby->oclass == MOBY_CLASS_TRAIN || moby->oclass == 0x11CF /* moby class 4559 */) {
                    moby_set_state(moby, 5, -1);
                } else {
                    moby_set_state(moby, 6, -1);
                }
            }
        }
        if (moby->oclass == MOBY_CLASS_TRAIN) {
            matrix_mul_vec3(vecs[0], g_train_vector_a, moby->rot_rows);
            FastVecAdd(vecs[0], vecs[0], moby->position);
            hit_count = coll_process_hit(g_train_l19_hit_radius, vecs[0], 0, moby, 0);
            if (hit_count != 0) {
                for (hit_index = 0; hit_index < hit_count; hit_index++) {
                    target = g_impact_l19_moby_table[hit_index];
                    if (target == g_hero.moby) {
                        FastVecScale(vecs[1], moby->rot_rows, -g_train_scale_neg);
                        vecs[1][2] = g_train_scale_neg * 4.0f;
                        vecs[1][3] = HIT_PUSH_MARK;
                        hero_l19_set_move_state(HERO_STATE_IDLE, 1);
                        force = (f32)g_player_stats[0] * 30.0f;
                        moby_queue_hit(target, moby, 0x10001, &g_hero.motion, vecs[1], force > 100.0f ? force : 100.0f);
                        vars->iE0 = g_train_state_value;
                        SpawnExplosion(&g_hero.motion, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1.0f, 20.0f, 1, 1, 0, 0);
                    } else {
                        FastVecScale(vecs[1], moby->rot_rows, g_train_scale_pos);
                        vecs[1][3] = HIT_PUSH_MARK;
                        vecs[1][2] = g_train_scale_pos * 4.0f;
                        moby_queue_hit(target, moby, 0x10001, target + 0x10, vecs[1], 50.0f);
                    }
                }
            }
            part_spawn_upward(moby);
            if (moby->in_view != 0 && (g_frame_l19_counter & 0xF) == (((int)moby >> 8) & 0xF)) {
                for (i = 0; i < g_train_effect_count; i++) {
                    matrix_mul_vec3(vecs[1], g_train_vector_b, moby->rot_rows);
                    FastVecAdd(vecs[1], vecs[1], moby->position);
                    speed = math_random_float_range(g_train_l19_speed_min, g_train_l19_speed_max) * 0.016666668f;
                    vec_scale_to_length(vecs[2], moby->rot_rows[1], math_random_int_below(2) != 0 ? -speed : speed);
                    vecs[2][2] = math_random_float_range(-0.083333336f, 0.016666668f);
                    vecs[2][3] = -0.008333334f;
                    part_spawn_white_flash(vecs[1], vecs[2], 0, math_random_float_range(g_train_flash_min, g_train_flash_max));
                }
            }
        }
        break;
    case 5:
        flag_set_first_pending(moby);
        scale = g_train_turn_speed * 0.00029088825f;
        vars->v80[2] = vars->v80[2] - g_train_roll_speed * 0.00027777778f;
        moby->rot[1] = FastAddRotations(moby->rot[1], scale);
        FastVecAdd(moby->position, moby->position, vars->v80);
        break;
    case 6:
        if (flag_set_first_pending(moby) != 0) {
            moby->command = 0;
            moby->state_time = 0;
            *(u16 *)((u8 *)moby + 0x34) |= 0x100;
            vars->fC0 = g_train_l19_value_low;
            matrix_mul_vec3(vars->v90, g_train_vector_c, moby->rot_rows);
            FastVecAdd(vars->v90, moby->position, vars->v90);
            vec_scale_to_length(vars->v80, moby->rot_rows, g_train_length_a * 0.016666668f);
            moby->flags |= 8;
            snd_play_from_class_bank(1, 0, moby, MOBY_CLASS_TRAIN_WITH_RAIL);
            if (moby->in_view != 0) {
                part_spawn_spray(moby);
            }
        } else if (moby->command == 0) {
            FastVecScale(moby->rot_rows, moby->rot_rows, g_train_stretch_by_video[g_is_pal_video[0] != 0] * 0.016666668f + 1.0f);
            vars->fC0 = g_train_l19_value_low + (g_train_l19_value_mid[0] - g_train_l19_value_low) * (IntToFloat(moby_timer(moby)) / g_train_fade_duration_a);
            vars->iC4 = FastTweenColor(IntToFloat(moby_timer(moby)) / g_train_fade_duration_a, g_train_tween_colors[0], g_train_tween_colors[1]);
            if (g_train_fade_duration_a < (f32)moby_timer(moby)) {
                moby->command = 1;
                vec_scale_to_length(vars->v80, moby->rot_rows, g_train_length_b * 0.016666668f);
                moby->state_time = 0;
            }
        } else if (moby->command == 1) {
            FastVecScale(moby->rot_rows, moby->rot_rows, 1.0f - g_train_l19_drag_by_video[g_is_pal_video[0] != 0] * 0.016666668f);
            vars->fC0 = g_train_l19_value_mid[0] + (g_train_l19_value_high[0] - g_train_l19_value_mid[0]) * (IntToFloat(moby_timer(moby)) / g_train_fade_duration_b);
            vars->iC4 = FastTweenColor(IntToFloat(moby_timer(moby)) / g_train_fade_duration_b, g_train_tween_colors[1], g_train_tween_colors[2]);
            moby->alpha = FloatToInt((1.0f - IntToFloat(moby_timer(moby)) / g_train_fade_duration_b) * 128.0f);
            if (g_train_fade_duration_b < (f32)moby_timer(moby) || moby->rot_rows[2][2] < 0.0f) {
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
            gfx_queue_draw_callback(g_train_draw_data_extra, moby);
            gfx_queue_draw_callback(g_train_draw_data_main, moby);
            gfx_add_draw_callback_first(g_train_draw_data_first, moby);
        }
        FastVecAdd(moby->position, moby->position, vars->v80);
        break;
    case 7:
        if (flag_set_first_pending(moby) != 0) {
            moby->command = 1;
            moby->state_time = 0;
            *(u16 *)((u8 *)moby + 0x34) = (moby->flags & ~MOBY_HIDDEN) | MOBY_OWN_MATRIX;
            vars->fC0 = g_train_l19_value_low;
            moby->alpha = 0;
            for (i = 0; i < 3; i++) {
                vec_scale_to_length(vecs[i], (u8 *)moby + 0xC0 + i * 0x10, 1.0f);
            }
            matrix_mul_vec3(vars->v90, g_train_vector_d, vecs[0]);
            FastVecScale(vars->v90, vars->v90, IntToFloat(vars->iCC) + 1.0f);
            FastVecAdd(vars->v90, moby->position, vars->v90);
            vec_scale_to_length(vars->v80, moby->rot_rows, (IntToFloat(vars->iCC) + 1.0f) * (0.016666668f * g_train_l19_accel_by_video[g_is_pal_video[0] != 0]));
            moby->flags |= 8;
            if (moby->in_view != 0) {
                part_spawn_spray(moby);
            }
            snd_play_from_class_bank(1, 0, moby, MOBY_CLASS_TRAIN_WITH_RAIL);
        } else if (moby->command == 1) {
            FastVecScale(moby->rot_rows, moby->rot_rows, 1.0f / (1.0f - g_train_l19_drag_by_video[g_is_pal_video[0] != 0] * 0.016666668f));
            vars->fC0 = g_train_l19_value_high[0] + (g_train_l19_value_mid[0] - g_train_l19_value_high[0]) * (IntToFloat(moby_timer(moby)) / g_train_fade_duration_b);
            vars->iC4 = FastTweenColor(IntToFloat(moby_timer(moby)) / g_train_fade_duration_b, g_train_tween_colors[2], g_train_tween_colors[1]);
            moby->alpha = FloatToInt(IntToFloat(moby_timer(moby)) * 128.0f / g_train_fade_duration_b);
            if (g_train_fade_duration_b < (f32)moby_timer(moby) || moby->rot_rows[2][2] < 0.0f) {
                moby->alpha = 0x80;
                moby->command = 0;
                moby->flags &= ~8;
                vec_scale_to_length(vars->v80, moby->rot_rows, vars->fD0 * 0.016666668f);
                moby->state_time = 0;
            }
        } else if (moby->command == 0) {
            FastVecScale(moby->rot_rows, moby->rot_rows, 1.0f / (g_train_stretch_by_video[g_is_pal_video[0] != 0] * 0.016666668f + 1.0f));
            vars->fC0 = g_train_l19_value_mid[0] + (g_train_l19_value_low - g_train_l19_value_mid[0]) * (IntToFloat(moby_timer(moby)) / g_train_fade_duration_a);
            vars->iC4 = FastTweenColor(IntToFloat(moby_timer(moby)) / g_train_fade_duration_a, g_train_tween_colors[1], g_train_tween_colors[0]);
            if (g_train_fade_duration_a < (f32)moby_timer(moby)) {
                moby->flags &= ~MOBY_OWN_MATRIX;
                moby_set_state(moby, 1, -1);
            }
        }
        if (vars->iE4 == -1
            || *(char **)((sound = VOICE_ROW(vars->iE4)) + 0x88) != moby
            || ((VoicePoolRow *)sound)->voice.state == VOICE_FREE) {
            vars->iE4 = snd_play_from_class_bank(0, 4, moby, MOBY_CLASS_TRAIN_WITH_RAIL);
        }
        if (moby->in_view != 0) {
            gfx_queue_draw_callback(g_train_draw_data_extra, moby);
            gfx_queue_draw_callback(g_train_draw_data_main, moby);
            gfx_add_draw_callback_first(g_train_draw_data_first, moby);
        }
        FastVecAdd(moby->position, moby->position, vars->v80);
        break;
    case 2:
        if (vars->iD4 != -1 && coll_point_inside_region(g_hero_origin_vec, vars->iD4) == 0) {
            link_rec = moby->pclass;
            saved_state = moby->prev_state;
            moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            moby->collision = *(int *)(link_rec + 0x10);
            moby->collision = *(int *)(link_rec + 0x10);
            moby->state = saved_state;
        }
        break;
    }
    FastVecSub(vecs[0], moby->position, pos);
    mat_combine_and_store(vars->v20, vecs[0], rot, moby->rot);
    if (moby->position[2] < 85.0f && moby->state == 5) {
        SpawnExplosion(moby->position, 0, 5, 0, 5, 0x14, 0, 0, 4.0f, 0.0f, 1, 0, 0, 0);
        protopet_start_enter_anim(moby, 1);
    }
    if (moby_timer(moby) < 0xFFFF) {
        moby->state_time = moby_timer(moby) + 1;
    }
    
}
