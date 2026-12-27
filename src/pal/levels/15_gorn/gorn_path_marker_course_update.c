#include "common.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "game/text.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"

#include "moby_classes.h"
#include "pvars/gorn_controller.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "globals/gorn_challenge_vars.h"

typedef struct { int point_count; int pad[3]; Vec4 point[1]; } PathRoute;
typedef struct { char pad[0x2C]; int reset; char gap[8]; int route; } PathPhase;
extern GornChallengeVars g_level_challenge_state_l15 NOT_SDA;
extern LevelPath *g_paths_l15[] NOT_SDA;
extern int g_gorn_course_timer MACRO_ADDR;
extern Moby *g_moby_pool_start_l15 MACRO_ADDR;
extern CameraSystem g_camera_l15 NOT_SDA;
extern int g_current_map_index;
extern unsigned char g_level_progress_flags[];
extern void entry_spawn_list_objects_with_flag_pal(char *, int);
extern void gorn_finish_challenge_stage_pal(void *, int), ResetGornStageCounters(void *);
extern int level_l00_call_module_handler_with_arg_9_pal(void *, int);
extern char *pickup_spawn_if_not_taken_pal(void *, int, int, int);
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
extern int D_L15_001B3698_1 __attribute__((sda));
#define init D_L15_001B1534
#define first D_L15_001B1584
#define next D_L15_001B1588
#define effect g_gorn_path_effect
#define oldHero g_gorn_old_hero_value
#define oldCamera g_gorn_old_camera_value
#define index g_gorn_course_marker_index
#define misses g_gorn_course_miss_count
#define waiting g_gorn_path_waiting_flag
#define count D_L15_001B3698_1

/* Gorn path challenge: lays out ring markers along a route, scores the hero and camera passing each one, and ends the stage when they run out. */
void gorn_path_marker_course_update_pal(Moby *self)
{
    Vec4 up, camera, from_hero, from_camera;
    GornControllerVars *state = self->pvars;
    Moby *object;
    Moby *hero;
    PathRoute *path;
    char **list;
    float hero_dot, camera_dot;
    int n, i;
    unsigned short object_flags;
    char *old_first;
    up.q = 0;
    up.f[2] = 1;
    if (!init) {
        first = 0; next = 0;
        oldCamera = oldHero = -1;
        init = 1;
        g_gorn_course_progress_flag = 0; index = 0; misses = 0;
        g_gorn_course_timer = 0; g_level_challenge_state_l15.timer = 0;
        music_Unpause();
        if (effect) DeleteMoby(effect);
        entry_init_all_registered(); effect = 0;
        hero_set_state_value_b(1);
        ((PathPhase *)&g_level_challenge_state_l15)->route = state->path;
        hero_set_state_value_a(0);
        list = level_get_object_list(); n = level_get_saved_value();
        for (i = 0; i < n; i++) if (*(short *)(list[i] + 0xAA) == 0xF82) entry_spawn_list_objects_with_flag_pal(list[i], 1);
        path = (PathRoute *)g_paths_l15[state->path];
        while ((!first || !next) && index != path->point_count) {
            if (path->point[index].f[3] != -1) {
            object = CreateMoby(0x114A);
            object->update_dist = 0xFF;
            object_flags = object->flags;
            old_first = first;
            object->draw_dist = 0x1FF;
            object->flags = object_flags | 0x100;
            if (!old_first) first = object; else next = object;
            if (index == path->point_count - 1) {
                FastVecSub(object->rot_rows, &path->point[index - 1], &path->point[index]);
                object->rot_rows[0][3] = 0;
                vec_scale_to_length(object->rot_rows, object->rot_rows, -1);
            } else {
                FastVecSub(object->rot_rows, &path->point[index + 1], &path->point[index]);
                object->rot_rows[0][3] = 0;
                vec_scale_to_length(object->rot_rows, object->rot_rows, 1);
            }
            FastVecCross(object->rot_rows[1], object->rot_rows, &up);
            vec_scale_to_length(object->rot_rows[1], object->rot_rows[1], 1);
            FastVecCross(object->rot_rows[2], object->rot_rows[1], object->rot_rows);
            qcopy(object->position, &path->point[index]);
            object->position[3] = 0;
            }
            index++;
        }
    }
    if (!first && !next && !waiting) { gorn_finish_challenge_stage_pal(self, 3); return; }
    if (level_get_saved_value_b(level_find_object_by_class_id(MOBY_CLASS_FOLLOW_POINT_ROUTE))) {
        waiting = 1;
        if (fast_dec_word_timer((int *)&state->timer_64)) { waiting = 0; state->timer_64 = 200; ResetGornStageCounters(self); entry_init_all_registered(); }
        else level_l00_call_module_handler_with_arg_9_pal(GetLocalizedString(0x10F6), -1);
    } else if (misses >= 12) {
        waiting = 1;
        if (!fast_dec_word_timer((int *)&state->timer_64)) level_l00_call_module_handler_with_arg_9_pal(GetLocalizedString(0x10F6), -1);
        else { waiting = 0; state->timer_64 = 200; ResetGornStageCounters(self); entry_init_all_registered(); }
    }
    if (waiting) return;
    count = g_gorn_course_timer + 1;
    if (count < 2) return;
    hero = &g_moby_pool_start_l15[state->linked_moby];
    qcopy(&camera, g_camera_l15.pos);
    FastVecSub(&from_camera, &camera, first + 0x10);
    vec_scale_to_length(&from_camera, &from_camera, 1);
    FastVecSub(&from_hero, hero->position, first + 0x10);
    vec_scale_to_length(&from_hero, &from_hero, 1);
    hero_dot = FastVecDot(first + 0xC0, &from_hero);
    camera_dot = FastVecDot(first + 0xC0, &from_camera);
    if ((hero_dot != oldHero && hero_dot > 0) || (camera_dot != oldCamera && camera_dot > 0)) {
        path = (PathRoute *)g_paths_l15[state->path];
        if (fast_vec_dist(&camera, first + 0x10) <= 1.25f || fast_vec_dist(hero->position, first + 0x10) <= 1.25f) {
            snd_play_from_class_bank(15, 0, self, 0xFBF); hero_add_clamped_stat(0.5f);
        } else { hero_add_clamped_stat(-0.75f); misses++; }
        DeleteMoby(first); first = next; next = 0;
        while (!next && index != path->point_count) {
            if (path->point[index].f[3] != -1) {
            object = CreateMoby(0x114A);
            object->update_dist = 0xFF; object->draw_dist = 0x1FF; object->flags |= 0x100;
            next = object;
            if (index == path->point_count - 1) {
                FastVecSub(object->rot_rows, &path->point[index - 1], &path->point[index]);
                object->rot_rows[0][3] = 0;
                vec_scale_to_length(object->rot_rows, object->rot_rows, -1);
            } else {
                FastVecSub(object->rot_rows, &path->point[index + 1], &path->point[index]);
                object->rot_rows[0][3] = 0;
                vec_scale_to_length(object->rot_rows, object->rot_rows, 1);
            }
            FastVecCross(object->rot_rows[1], object->rot_rows, &up);
            vec_scale_to_length(object->rot_rows[1], object->rot_rows[1], 1);
            FastVecCross(object->rot_rows[2], object->rot_rows[1], object->rot_rows);
            qcopy(object->position, &path->point[index]);
            object->position[3] = 0;
            }
            index++;
        }
    }
    oldHero = hero_dot; oldCamera = camera_dot;
    if (first) {
        effect_set_enabled(first, 1);
        if (next) effect_set_color(first, 0x40008000);
        else effect_set_color(first, 0x4000C6FF);
    }
    if (next) { effect_set_enabled(next, 1); effect_set_color(next, 0x40808000); }
    else if (!misses && !effect && !g_level_progress_flags[g_current_map_index * 4]) effect = pickup_spawn_if_not_taken_pal(first + 0x10, 0, -1, -1);
}
