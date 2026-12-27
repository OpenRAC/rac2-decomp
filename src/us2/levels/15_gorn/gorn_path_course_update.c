/* gorn_path_course_update_us2: path-marker course step of a Gorn stage object. Its own unit:
 * the $gp-relative state needs -G8, and retail clears the stack vector at 0($sp)
 * with a materialised por zero (-frac2-zero-ti-por). */
#include "common.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/text.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/particles.h"
#include "globals/gorn_challenge_vars.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GornPathCourseUpdateVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0xC];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 pad_34[0x30];
    /* 0x64 */ s32 timer;
} GornPathCourseUpdateVars;

typedef struct { int pointCount; int pad[3]; Vec4 point[1]; } PathRoute;
typedef struct { char pad[0x2C]; int reset; char gap[8]; int route; } PathPhase;
extern GornChallengeVars g_level_challenge_state_l15 NOT_SDA;
extern LevelPath *g_paths_l15[] NOT_SDA;
extern int g_gorn_course_timer MACRO_ADDR;
extern Moby *g_moby_pool_start_l15 MACRO_ADDR;
extern CameraSystem g_camera_l15 NOT_SDA;
extern int g_current_map_index;
extern unsigned char g_level_progress_flags[];
extern void gorn_finish_challenge_stage_us2(void *, int), ResetGornStageCounters(void *);
extern void pad_set_raw_input_value(unsigned int);
extern int level_l00_call_module_handler_with_arg_9_us2(void *, int);
extern int g_mission_initialized_l15 __attribute__((sda));
extern char * g_gate_first_l15 __attribute__((sda));
extern char * g_gate_second_l15 __attribute__((sda));
extern char * g_gorn_path_effect __attribute__((sda));
extern float g_gorn_old_hero_value __attribute__((sda));
extern float g_gorn_old_camera_value __attribute__((sda));
extern int g_gorn_course_progress_flag __attribute__((sda));
extern int g_gorn_course_marker_index __attribute__((sda));
extern int g_gorn_course_miss_count __attribute__((sda));
extern int g_gorn_path_waiting_flag __attribute__((sda));
/* Retail reads this counter absolutely and writes the same address via $gp: g_gorn_course_timer through a second small-data declaration. */
extern int D_L15_001B3698_1 __attribute__((sda));
/* Gorn path-marker course stage (USA v2.00): spawns the path markers one after another and
   scores each as the hero or camera passes it, restarting after too many misses. */
void gorn_path_course_update_us2(Moby *moby)
{
    Vec4 up, camera, from_hero, from_camera;
    GornPathCourseUpdateVars *vars = moby->pvars;
    Moby *marker;
    Moby *hero_moby;
    LevelPath *path;
    char **list;
    float hero_dot, camera_dot;
    int count, i;
    unsigned short marker_flags;
    char *old_first;
    up.q = 0;
    up.f[2] = 1;
    if (!g_mission_initialized_l15) {
        g_gate_first_l15 = 0; g_gate_second_l15 = 0;
        g_gorn_old_camera_value = g_gorn_old_hero_value = -1;
        g_mission_initialized_l15 = 1;
        g_gorn_course_progress_flag = 0; g_gorn_course_marker_index = 0; g_gorn_course_miss_count = 0;
        g_gorn_course_timer = 0; g_level_challenge_state_l15.timer = 0;
        music_Unpause();
        if (g_gorn_path_effect) DeleteMoby(g_gorn_path_effect);
        entry_init_all_registered(); g_gorn_path_effect = 0;
        hero_set_state_value_b(1);
        ((PathPhase *)&g_level_challenge_state_l15)->route = vars->unk_30;
        hero_set_state_value_a(0);
        list = level_get_object_list(); count = level_get_saved_value();
        for (i = 0; i < count; i++) if (*(short *)(list[i] + 0xAA) == 0xF82) entry_spawn_list_objects_with_flag(list[i], 1);
        path = g_paths_l15[vars->unk_30];
        while ((!g_gate_first_l15 || !g_gate_second_l15) && g_gorn_course_marker_index != path->count) {
            if (path->points[g_gorn_course_marker_index].w != -1) {
            marker = CreateMoby(0x114A);
            marker->update_dist = 0xFF;
            marker_flags = marker->flags;
            old_first = g_gate_first_l15;
            marker->draw_dist = 0x1FF;
            marker->flags = marker_flags | 0x100;
            if (!old_first) g_gate_first_l15 = marker; else g_gate_second_l15 = marker;
            if (g_gorn_course_marker_index == path->count - 1) {
                FastVecSub(marker->rot_rows, (Vec4 *)&path->points[g_gorn_course_marker_index - 1], &path->points[g_gorn_course_marker_index]);
                marker->rot_rows[0][3] = 0;
                vec_scale_to_length(marker->rot_rows, marker->rot_rows, -1);
            } else {
                FastVecSub(marker->rot_rows, (Vec4 *)&path->points[g_gorn_course_marker_index + 1], &path->points[g_gorn_course_marker_index]);
                marker->rot_rows[0][3] = 0;
                vec_scale_to_length(marker->rot_rows, marker->rot_rows, 1);
            }
            FastVecCross(marker->rot_rows[1], marker->rot_rows, &up);
            vec_scale_to_length(marker->rot_rows[1], marker->rot_rows[1], 1);
            FastVecCross(marker->rot_rows[2], marker->rot_rows[1], marker->rot_rows);
            qcopy(marker->position, &path->points[g_gorn_course_marker_index]);
            marker->position[3] = 0;
            }
            g_gorn_course_marker_index++;
        }
    }
    if (!g_gate_first_l15 && !g_gate_second_l15 && !g_gorn_path_waiting_flag) { gorn_finish_challenge_stage_us2(moby, 3); return; }
    if (level_get_saved_value_b(level_find_object_by_class_id(MOBY_CLASS_FOLLOW_POINT_ROUTE))) {
        g_gorn_path_waiting_flag = 1;
        if (fast_dec_word_timer(&vars->timer)) { g_gorn_path_waiting_flag = 0; vars->timer = 240; ResetGornStageCounters(moby); entry_init_all_registered(); }
        else { pad_set_raw_input_value(10); level_l00_call_module_handler_with_arg_9_us2(GetLocalizedString(0x3074), -1); }
    } else if (g_gorn_course_miss_count >= 12) {
        g_gorn_path_waiting_flag = 1;
        if (!fast_dec_word_timer(&vars->timer)) { pad_set_raw_input_value(10); level_l00_call_module_handler_with_arg_9_us2(GetLocalizedString(0x3074), -1); }
        else { g_gorn_path_waiting_flag = 0; vars->timer = 240; ResetGornStageCounters(moby); entry_init_all_registered(); }
    }
    if (g_gorn_path_waiting_flag) return;
    D_L15_001B3698_1 = g_gorn_course_timer + 1;
    if (D_L15_001B3698_1 < 2) return;
    hero_moby = &g_moby_pool_start_l15[vars->unk_20];
    qcopy(&camera, g_camera_l15.pos);
    FastVecSub(&from_camera, &camera, g_gate_first_l15 + 0x10);
    vec_scale_to_length(&from_camera, &from_camera, 1);
    FastVecSub(&from_hero, hero_moby->position, g_gate_first_l15 + 0x10);
    vec_scale_to_length(&from_hero, &from_hero, 1);
    hero_dot = FastVecDot(g_gate_first_l15 + 0xC0, &from_hero);
    camera_dot = FastVecDot(g_gate_first_l15 + 0xC0, &from_camera);
    if ((hero_dot != g_gorn_old_hero_value && hero_dot > 0) || (camera_dot != g_gorn_old_camera_value && camera_dot > 0)) {
        path = g_paths_l15[vars->unk_30];
        if (fast_vec_dist(&camera, g_gate_first_l15 + 0x10) <= 1.25f || fast_vec_dist(hero_moby->position, g_gate_first_l15 + 0x10) <= 1.25f) {
            snd_play_from_class_bank(15, 0, moby, 0xFBF); hero_add_clamped_stat(0.5f);
        } else { hero_add_clamped_stat(-0.75f); g_gorn_course_miss_count++; }
        DeleteMoby(g_gate_first_l15); g_gate_first_l15 = g_gate_second_l15; g_gate_second_l15 = 0;
        while (!g_gate_second_l15 && g_gorn_course_marker_index != path->count) {
            if (path->points[g_gorn_course_marker_index].w != -1) {
            marker = CreateMoby(0x114A);
            marker->update_dist = 0xFF; marker->draw_dist = 0x1FF; marker->flags |= 0x100;
            g_gate_second_l15 = marker;
            if (g_gorn_course_marker_index == path->count - 1) {
                FastVecSub(marker->rot_rows, (Vec4 *)&path->points[g_gorn_course_marker_index - 1], &path->points[g_gorn_course_marker_index]);
                marker->rot_rows[0][3] = 0;
                vec_scale_to_length(marker->rot_rows, marker->rot_rows, -1);
            } else {
                FastVecSub(marker->rot_rows, (Vec4 *)&path->points[g_gorn_course_marker_index + 1], &path->points[g_gorn_course_marker_index]);
                marker->rot_rows[0][3] = 0;
                vec_scale_to_length(marker->rot_rows, marker->rot_rows, 1);
            }
            FastVecCross(marker->rot_rows[1], marker->rot_rows, &up);
            vec_scale_to_length(marker->rot_rows[1], marker->rot_rows[1], 1);
            FastVecCross(marker->rot_rows[2], marker->rot_rows[1], marker->rot_rows);
            qcopy(marker->position, &path->points[g_gorn_course_marker_index]);
            marker->position[3] = 0;
            }
            g_gorn_course_marker_index++;
        }
    }
    g_gorn_old_hero_value = hero_dot; g_gorn_old_camera_value = camera_dot;
    if (g_gate_first_l15) {
        effect_set_enabled(g_gate_first_l15, 1);
        if (g_gate_second_l15) effect_set_color(g_gate_first_l15, 0x40008000);
        else effect_set_color(g_gate_first_l15, 0x4000C6FF);
    }
    if (g_gate_second_l15) { effect_set_enabled(g_gate_second_l15, 1); effect_set_color(g_gate_second_l15, 0x40808000); }
    else if (!g_gorn_course_miss_count && !g_gorn_path_effect && !g_level_progress_flags[g_current_map_index * 4]) g_gorn_path_effect = pickup_spawn_if_not_taken(g_gate_first_l15 + 0x10, 0, -1, -1);
}
