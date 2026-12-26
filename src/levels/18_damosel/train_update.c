/* Per-frame update of the grelbin-style effect moby (L18, L19 and L20): a seven-state switch that
   blends the instance's colors and vectors from the state timer, steps the timer, and
   handles the hero hit loop and the sound slots. Needs -g and -ffast-math (min/max). */
#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));
typedef union { u8 b[0x2600]; s8 c[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; void *ptr[0x980]; s64 d[0x4C0]; TI128 q[0x260]; } Hero;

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
    f32 home_position[4];
    f32 home_rotation[4];
    f32 velocity[4];
    f32 v90[4];
    f32 parent_offset[4];
    s32 path_id;
    s32 start_cuboid;
    s32 end_cuboid;
    s32 loops;
    f32 fC0;
    s32 color;
    s32 parent_index;
    s32 iCC;
    f32 speed;
    s32 camera_region;
    f32 path_progress;
    f32 path_step;
    s32 hero_hit_timer;
    s32 voice_slot;
} PvVars;

/* one 0x100-byte record of the level's moby-class table at D_L18_001B281C */
typedef struct {
    u8 pad0[0x10];
    f32 pos[4];
    u8 pad20[3];
    u8 alpha;
    u8 pad24[0x10];
    u16 flags;
    u8 pad36[0x62];
    s32 i98;
    u8 pad9C[0x24];
    f32 mat[4][4];
} ClassRec;

extern char g_hero_state[];
extern u8 g_sound_state[];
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
extern s32 hero_l18_set_move_state(int, int);

/* Updates the train: it rides its rail path or follows another object, speeds up
   and slows down, falls when released, and plays its sounds and effects. */
void train_l18_update(char *moby)
{
    f32 pos[4] __attribute__((aligned(16)));
    f32 rot[4] __attribute__((aligned(16)));
    f32 vm[3][4] __attribute__((aligned(16)));
    PvVars *vars;
    char *path;
    char *class_def;
    ClassRec *class_table;
    ClassRec *class_table2;
    char *src;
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

    vars = *(PvVars **)(moby + 0x68);
    qcopy(pos, moby + 0x10);
    qcopy(rot, moby + 0xF0);
    if (vars->camera_region != -1 && coll_point_inside_region(g_camera_l18_position, vars->camera_region) != 0) {
        protopet_start_enter_anim(moby, 0);
    }
    if (vars->hero_hit_timer > 0) {
        fast_dec_word_timer(&vars->hero_hit_timer);
        if (vars->hero_hit_timer < 2) {
            hero_record_play_counters();
        }
    }
    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        qcopy(vars->home_position, moby + 0x10);
        qcopy(vars->home_rotation, moby + 0xF0);
        if (vars->path_id != -1) {
            vars->path_progress = 0.0f;
            path = g_path_l18_table[vars->path_id];
            r = 1.0f / fast_vec_dist(path + 0x10, path + 0x20);
            vars->path_step = r * (0.016666668f * vars->speed);
            qcopy(moby + 0x10, path + 0x10);
            vars->hero_hit_timer = -1;
        }
        if (*(s16 *)(moby + 0xAA) != MOBY_CLASS_TRAIN && *(s16 *)(moby + 0xAA) != 0x11CF /* moby class 4559 */) {
            vars->i8 = 0;
        }
        if (vars->parent_index != -1) {
            FastVecSub(vars->parent_offset, moby + 0x10, g_moby_l18_table[0][vars->parent_index].pos);
            invert_rotation_matrix(vm[0], (float *)g_moby_l18_table[0][vars->parent_index].mat);
            matrix_mul_vec3(vars->parent_offset, vars->parent_offset, vm[0]);
        }
        if (vars->start_cuboid != -1) {
            *(u16 *)(moby + 0x34) |= 1;
            moby_set_state(moby, 4, -1);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    /* Waits until the hero enters the start cuboid. */
    case 4:
        if (flag_set_first_pending(moby) != 0) {
            *(u16 *)(moby + 0x34) |= 1;
        }
        if (IsPointInCuboid(g_hero_state + 0x80, vars->start_cuboid) != 0) {
            if (vars->parent_index == -1) {
                *(u16 *)(moby + 0x34) |= 0x100;
                vec_scale_to_length(moby + 0xC0, moby + 0xC0, 0.03234f);
                moby_set_state(moby, 7, -1);
            } else {
                moby_set_state(moby, 1, -1);
            }
        }
        break;
    case 1:
        if (flag_set_first_pending(moby) != 0) {
            vec_scale_to_length(vars->velocity, moby + 0xC0, vars->speed * 0.016666668f);
        }
        if (vars->path_id != -1) {
            path_sample_position(g_path_l18_table[vars->path_id], 0, moby + 0x10, moby + 0xF0, 0, vars->path_progress);
            vars->path_progress = vars->path_progress + vars->path_step;
        } else {
            if (vars->parent_index != -1) {
                class_table = g_moby_l18_table[0];
                *(u16 *)(moby + 0x34) = class_table[vars->parent_index].flags;
                *(u8 *)(moby + 0x23) = class_table[vars->parent_index].alpha;
                class_table2 = g_moby_l18_table[0];
                *(u16 *)(moby + 0x34) = class_table2[vars->parent_index].flags;
                *(int *)(moby + 0x98) = class_table2[vars->parent_index].i98;
                parent_index = vars->parent_index;
                for (k = 0; k < 4; k++) {
                    qcopy(moby + 0xC0 + k * 16, class_table2[parent_index].mat[k]);
                }
                matrix_mul_vec3(vm[0], vars->parent_offset, moby + 0xC0);
                FastVecAdd(moby + 0x10, vm[0], g_moby_l18_table[0][vars->parent_index].pos);
            } else {
                FastVecAdd(moby + 0x10, moby + 0x10, vars->velocity);
            }
            if (vars->voice_slot == -1
                || *(char **)((sound = (char *)g_sound_state + vars->voice_slot * 0x70) + 0x88) != moby
                || *(u8 *)(sound + 0x74) == 0) {
                vars->voice_slot = snd_play_from_class_bank(0, 4, moby, 0xD5C);
            }
            if (vars->end_cuboid != -1 && vars->parent_index == -1 && IsPointInCuboid(moby + 0x10, vars->end_cuboid) != 0) {
                if (vars->voice_slot != -1) {
                    sound = (char *)g_sound_state + vars->voice_slot * 0x70;
                    if (*(char **)(sound + 0x88) == moby && *(u8 *)(sound + 0x74) != 0) {
                        snd_stop_voice(vars->voice_slot);
                    }
                }
                vars->voice_slot = -1;
                if (*(s16 *)(moby + 0xAA) == MOBY_CLASS_TRAIN || *(s16 *)(moby + 0xAA) == 0x11CF /* moby class 4559 */) {
                    moby_set_state(moby, 5, -1);
                } else {
                    moby_set_state(moby, 6, -1);
                }
            }
        }
        if (*(s16 *)(moby + 0xAA) == MOBY_CLASS_TRAIN) {
            matrix_mul_vec3(vm[0], g_train_offset_vector_a, moby + 0xC0);
            FastVecAdd(vm[0], vm[0], moby + 0x10);
            hit_count = coll_process_hit(g_train_l18_hit_radius, vm[0], 0, moby, 0);
            if (hit_count != 0) {
                for (j = 0; j < hit_count; j++) {
                    target = g_nearby_hit_targets[j];
                    if (target == ((Hero *)g_hero_state)->ptr[0x2290 / 4]) {
                        FastVecScale(vm[1], moby + 0xC0, -g_train_push_speed_back);
                        vm[1][2] = g_train_push_speed_back * 4.0f;
                        vm[1][3] = 5627.9248f;
                        hero_l18_set_move_state(0, 1);
                        hit_strength = (f32)g_player_stats[0] * 30.0f;
                        moby_queue_hit(target, moby, 0x10001, g_hero_state + 0x80, vm[1], hit_strength > 100.0f ? hit_strength : 100.0f);
                        vars->hero_hit_timer = g_train_timer_start;
                        SpawnExplosion(g_hero_state + 0x80, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1.0f, 20.0f, 1, 1, 0, 0);
                    } else {
                        FastVecScale(vm[1], moby + 0xC0, g_train_push_speed_forward);
                        vm[1][3] = 5627.9248f;
                        vm[1][2] = g_train_push_speed_forward * 4.0f;
                        moby_queue_hit(target, moby, 0x10001, target + 0x10, vm[1], 50.0f);
                    }
                }
            }
            part_spawn_upward(moby);
            if (*(u8 *)(moby + 0x31) != 0 && (g_frame_l18_counter & 0xF) == (((int)moby >> 8) & 0xF)) {
                for (i = 0; i < g_train_flash_count; i++) {
                    matrix_mul_vec3(vm[1], g_train_offset_vector_b, moby + 0xC0);
                    FastVecAdd(vm[1], vm[1], moby + 0x10);
                    flash_speed = math_random_float_range(g_train_l18_speed_min, g_train_l18_speed_max) * 0.016666668f;
                    vec_scale_to_length(vm[2], moby + 0xD0, math_random_int_below(2) != 0 ? -flash_speed : flash_speed);
                    vm[2][2] = math_random_float_range(-0.083333336f, 0.016666668f);
                    vm[2][3] = -0.008333334f;
                    part_spawn_white_flash(vm[1], vm[2], 0, math_random_float_range(g_train_flash_scale_min, g_train_flash_scale_max));
                }
            }
        }
        break;
    /* Released: turns and falls away. */
    case 5:
        flag_set_first_pending(moby);
        r = g_train_turn_angle * 0.00029088825f;
        vars->velocity[2] = vars->velocity[2] - g_train_sink_rate * 0.00027777778f;
        *(f32 *)(moby + 0xF4) = FastAddRotations(*(f32 *)(moby + 0xF4), r);
        FastVecAdd(moby + 0x10, moby + 0x10, vars->velocity);
        break;
    /* End of the line: speeds up while fading out, then either goes back to the start or is
       removed. */
    case 6:
        if (flag_set_first_pending(moby) != 0) {
            *(u8 *)(moby + 0xBC) = 0;
            *(u16 *)(moby + 0x96) = 0;
            *(u16 *)(moby + 0x34) |= 0x100;
            vars->fC0 = g_train_l18_value_low;
            matrix_mul_vec3(vars->v90, g_train_offset_vector_c, moby + 0xC0);
            FastVecAdd(vars->v90, moby + 0x10, vars->v90);
            vec_scale_to_length(vars->velocity, moby + 0xC0, g_train_speed_a * 0.016666668f);
            *(u16 *)(moby + 0x34) |= 8;
            snd_play_from_class_bank(1, 0, moby, 0xD5C);
            if (*(u8 *)(moby + 0x31) != 0) {
                part_spawn_spray(moby);
            }
        } else if (*(u8 *)(moby + 0xBC) == 0) {
            FastVecScale(moby + 0xC0, moby + 0xC0, g_train_l18_accel_by_video[g_is_pal_video[0] != 0] * 0.016666668f + 1.0f);
            vars->fC0 = g_train_l18_value_low + (g_train_l18_value_mid[0] - g_train_l18_value_low) * (IntToFloat(moby_timer(moby)) / g_train_phase_one_frames);
            vars->color = FastTweenColor(IntToFloat(moby_timer(moby)) / g_train_phase_one_frames, g_train_color_table[0], g_train_color_table[1]);
            if (g_train_phase_one_frames < (f32)moby_timer(moby)) {
                *(u8 *)(moby + 0xBC) = 1;
                vec_scale_to_length(vars->velocity, moby + 0xC0, g_train_speed_b * 0.016666668f);
                *(u16 *)(moby + 0x96) = 0;
            }
        } else if (*(u8 *)(moby + 0xBC) == 1) {
            FastVecScale(moby + 0xC0, moby + 0xC0, 1.0f - g_train_l18_drag_by_video[g_is_pal_video[0] != 0] * 0.016666668f);
            vars->fC0 = g_train_l18_value_mid[0] + (g_train_l18_value_high[0] - g_train_l18_value_mid[0]) * (IntToFloat(moby_timer(moby)) / g_train_phase_two_frames);
            vars->color = FastTweenColor(IntToFloat(moby_timer(moby)) / g_train_phase_two_frames, g_train_color_table[1], g_train_color_table[2]);
            *(u8 *)(moby + 0x23) = FloatToInt((1.0f - IntToFloat(moby_timer(moby)) / g_train_phase_two_frames) * 128.0f);
            if (g_train_phase_two_frames < (f32)moby_timer(moby) || *(f32 *)(moby + 0xE8) < 0.0f) {
                if (vars->loops != 0) {
                    vars->path_progress = 0.0f;
                    qcopy(moby + 0x10, vars->home_position);
                    qcopy(moby + 0xF0, vars->home_rotation);
                    moby_set_state(moby, 7, -1);
                } else {
                    *(u16 *)(moby + 0x34) &= ~0x100;
                    protopet_start_enter_anim(moby, 1);
                }
            }
        }
        if (*(u8 *)(moby + 0x31) != 0) {
            gfx_queue_draw_callback(g_train_draw_callback_b, moby);
            gfx_queue_draw_callback(g_train_draw_callback_a, moby);
            gfx_add_draw_callback_first(g_train_draw_callback_first, moby);
        }
        FastVecAdd(moby + 0x10, moby + 0x10, vars->velocity);
        break;
    /* Reappears, fading in while it slows to its normal speed. */
    case 7:
        if (flag_set_first_pending(moby) != 0) {
            *(u8 *)(moby + 0xBC) = 1;
            *(u16 *)(moby + 0x96) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) & ~1) | 0x100;
            vars->fC0 = g_train_l18_value_low;
            *(u8 *)(moby + 0x23) = 0;
            for (i = 0; i < 3; i++) {
                vec_scale_to_length(vm[i], moby + 0xC0 + i * 0x10, 1.0f);
            }
            matrix_mul_vec3(vars->v90, g_train_offset_vector_d, vm[0]);
            FastVecScale(vars->v90, vars->v90, IntToFloat(vars->iCC) + 1.0f);
            FastVecAdd(vars->v90, moby + 0x10, vars->v90);
            vec_scale_to_length(vars->velocity, moby + 0xC0, (IntToFloat(vars->iCC) + 1.0f) * (0.016666668f * g_train_speed_by_video[g_is_pal_video[0] != 0]));
            *(u16 *)(moby + 0x34) |= 8;
            if (*(u8 *)(moby + 0x31) != 0) {
                part_spawn_spray(moby);
            }
            snd_play_from_class_bank(1, 0, moby, 0xD5C);
        } else if (*(u8 *)(moby + 0xBC) == 1) {
            FastVecScale(moby + 0xC0, moby + 0xC0, 1.0f / (1.0f - g_train_l18_drag_by_video[g_is_pal_video[0] != 0] * 0.016666668f));
            vars->fC0 = g_train_l18_value_high[0] + (g_train_l18_value_mid[0] - g_train_l18_value_high[0]) * (IntToFloat(moby_timer(moby)) / g_train_phase_two_frames);
            vars->color = FastTweenColor(IntToFloat(moby_timer(moby)) / g_train_phase_two_frames, g_train_color_table[2], g_train_color_table[1]);
            *(u8 *)(moby + 0x23) = FloatToInt(IntToFloat(moby_timer(moby)) * 128.0f / g_train_phase_two_frames);
            if (g_train_phase_two_frames < (f32)moby_timer(moby) || *(f32 *)(moby + 0xE8) < 0.0f) {
                *(u8 *)(moby + 0x23) = 0x80;
                *(u8 *)(moby + 0xBC) = 0;
                *(u16 *)(moby + 0x34) &= ~8;
                vec_scale_to_length(vars->velocity, moby + 0xC0, vars->speed * 0.016666668f);
                *(u16 *)(moby + 0x96) = 0;
            }
        } else if (*(u8 *)(moby + 0xBC) == 0) {
            FastVecScale(moby + 0xC0, moby + 0xC0, 1.0f / (g_train_l18_accel_by_video[g_is_pal_video[0] != 0] * 0.016666668f + 1.0f));
            vars->fC0 = g_train_l18_value_mid[0] + (g_train_l18_value_low - g_train_l18_value_mid[0]) * (IntToFloat(moby_timer(moby)) / g_train_phase_one_frames);
            vars->color = FastTweenColor(IntToFloat(moby_timer(moby)) / g_train_phase_one_frames, g_train_color_table[1], g_train_color_table[0]);
            if (g_train_phase_one_frames < (f32)moby_timer(moby)) {
                *(u16 *)(moby + 0x34) &= ~0x100;
                moby_set_state(moby, 1, -1);
            }
        }
        if (vars->voice_slot == -1
            || *(char **)((sound = (char *)g_sound_state + vars->voice_slot * 0x70) + 0x88) != moby
            || *(u8 *)(sound + 0x74) == 0) {
            vars->voice_slot = snd_play_from_class_bank(0, 4, moby, 0xD5C);
        }
        if (*(u8 *)(moby + 0x31) != 0) {
            gfx_queue_draw_callback(g_train_draw_callback_b, moby);
            gfx_queue_draw_callback(g_train_draw_callback_a, moby);
            gfx_add_draw_callback_first(g_train_draw_callback_first, moby);
        }
        FastVecAdd(moby + 0x10, moby + 0x10, vars->velocity);
        break;
    case 2:
        if (vars->camera_region != -1 && coll_point_inside_region(g_camera_l18_position, vars->camera_region) == 0) {
            class_def = *(char **)(moby + 0x24);
            saved_state = *(u8 *)(moby + 0x94);
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) & 0xFFBE) | 0x1000;
            *(int *)(moby + 0x98) = *(int *)(class_def + 0x10);
            *(int *)(moby + 0x98) = *(int *)(class_def + 0x10);
            *(u8 *)(moby + 0x20) = saved_state;
        }
        break;
    }
    FastVecSub(vm[0], moby + 0x10, pos);
    mat_combine_and_store(vars->v20, vm[0], rot, moby + 0xF0);
    if (*(f32 *)(moby + 0x18) < 85.0f && *(u8 *)(moby + 0x20) == 5) {
        SpawnExplosion(moby + 0x10, 0, 5, 0, 5, 0x14, 0, 0, 4.0f, 0.0f, 1, 0, 0, 0);
        protopet_start_enter_anim(moby, 1);
    }
    if (moby_timer(moby) < 0xFFFF) {
        *(u16 *)(moby + 0x96) = moby_timer(moby) + 1;
    }
    
}
