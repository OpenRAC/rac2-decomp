/* gorn_path_marker_course_update: path-marker course step of a Gorn stage object. Its own unit:
 * the $gp-relative state needs -G8, and retail clears the stack vector at 0($sp)
 * with a materialised por zero (-frac2-zero-ti-por). */
#include "common.h"
#include "enums/text_id.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "moby_classes.h"
#include "pvars/gorn_controller.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/text.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/camera.h"
#include "game/particles.h"
#include "structs/space_mission.h"

typedef struct { int pointCount; int pad[3]; Vec4 point[1]; } PathRoute;
extern SpaceMissionState g_space_mission_state_l15 NOT_SDA;
extern LevelPath *g_paths_l15[] NOT_SDA;
extern int g_gorn_course_timer MACRO_ADDR;
extern Moby *g_moby_pool_start_l15 MACRO_ADDR;
extern CameraSystem g_camera_l15 NOT_SDA;
extern int g_current_map_index;
extern unsigned char g_platinum_bolts[];
extern void gorn_finish_challenge_stage(void *, int), ResetGornStageCounters(void *);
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
/* Runs the Gorn path-marker course: spawns marker rings along a path and scores each one the player or camera reaches. */
void gorn_path_marker_course_update(Moby *moby)
{
    Vec4 up, camera, fromHero, fromCamera;
    GornControllerVars *vars = moby->pvars;
    Moby *object;
    Moby *hero;
    PathRoute *path;
    char **list;
    float heroDot, cameraDot;
    int object_count, i;
    unsigned short objectFlags;
    char *oldFirst;
    up.q = 0;
    up.f[2] = 1;
    if (!init) {
        first = 0; next = 0;
        oldCamera = oldHero = -1;
        init = 1;
        g_gorn_course_progress_flag = 0; index = 0; misses = 0;
        g_gorn_course_timer = 0; g_space_mission_state_l15.cease_fire = 0;
        music_Unpause();
        if (effect) DeleteMoby(effect);
        space_reset_enemy_kinds(); effect = 0;
        space_set_is_race(1);
        g_space_mission_state_l15.race_path = vars->path;
        space_set_no_enemies(0);
        list = space_get_enemy_kinds(); object_count = cam_is_look_skipped();
        for (i = 0; i < object_count; i++) if (((Moby *)list[i])->oclass == MOBY_CLASS_FOLLOW_POINT_ROUTE) space_spawn_enemy_group(list[i], 1);
        path = (PathRoute *)g_paths_l15[vars->path];
        while ((!first || !next) && index != path->pointCount) {
            if (path->point[index].f[3] != -1) {
            object = CreateMoby(MOBY_CLASS_COURSE_GATE);
            object->update_dist = 0xFF;
            objectFlags = object->flags;
            oldFirst = first;
            object->draw_dist = 0x1FF;
            object->flags = objectFlags | 0x100;
            if (!oldFirst) first = object; else next = object;
            if (index == path->pointCount - 1) {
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
    if (!first && !next && !waiting) { gorn_finish_challenge_stage(moby, 3); return; }
    if (level_get_saved_value_b(space_find_enemy_kind(MOBY_CLASS_FOLLOW_POINT_ROUTE))) {
        waiting = 1;
        if (fast_dec_word_timer((int *)&vars->timer_64)) { waiting = 0; vars->timer_64 = 240; ResetGornStageCounters(moby); space_reset_enemy_kinds(); }
        else ui_show_help_short_l00(GetLocalizedString(TEXT_YOU_LOST_THE_RACE), -1);
    } else if (misses >= 12) {
        waiting = 1;
        if (!fast_dec_word_timer((int *)&vars->timer_64)) ui_show_help_short_l00(GetLocalizedString(TEXT_YOU_LOST_THE_RACE), -1);
        else { waiting = 0; vars->timer_64 = 240; ResetGornStageCounters(moby); space_reset_enemy_kinds(); }
    }
    if (waiting) return;
    count = g_gorn_course_timer + 1;
    if (count < 2) return;
    hero = &g_moby_pool_start_l15[vars->linked_moby];
    qcopy(&camera, g_camera_l15.pos);
    FastVecSub(&fromCamera, &camera, first + 0x10);
    vec_scale_to_length(&fromCamera, &fromCamera, 1);
    FastVecSub(&fromHero, hero->position, first + 0x10);
    vec_scale_to_length(&fromHero, &fromHero, 1);
    heroDot = FastVecDot(first + 0xC0, &fromHero);
    cameraDot = FastVecDot(first + 0xC0, &fromCamera);
    if ((heroDot != oldHero && heroDot > 0) || (cameraDot != oldCamera && cameraDot > 0)) {
        path = (PathRoute *)g_paths_l15[vars->path];
        if (fast_vec_dist(&camera, first + 0x10) <= 1.25f || fast_vec_dist(hero->position, first + 0x10) <= 1.25f) {
            snd_play_from_class_bank(15, 0, moby, 0xFBF); space_add_ship_speed(0.5f);
        } else { space_add_ship_speed(-0.75f); misses++; }
        DeleteMoby(first); first = next; next = 0;
        while (!next && index != path->pointCount) {
            if (path->point[index].f[3] != -1) {
            object = CreateMoby(MOBY_CLASS_COURSE_GATE);
            object->update_dist = 0xFF; object->draw_dist = 0x1FF; object->flags |= MOBY_OWN_MATRIX;
            next = object;
            if (index == path->pointCount - 1) {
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
    oldHero = heroDot; oldCamera = cameraDot;
    if (first) {
        effect_set_enabled(first, 1);
        if (next) effect_set_color(first, 0x40008000);
        else effect_set_color(first, 0x4000C6FF);
    }
    if (next) { effect_set_enabled(next, 1); effect_set_color(next, 0x40808000); }
    else if (!misses && !effect && !g_platinum_bolts[g_current_map_index * 4]) effect = pickup_spawn_if_not_taken(first + 0x10, 0, -1, -1);
}
