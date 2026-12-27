#include "common.h"
#include "structs/moby.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "game/text.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/particles.h"
#include "moby_classes.h"
#include "structs/space_mission.h"

#include "structs/vector.h"
typedef union {
    struct {
        float x, y, z, w;
    } v;
    VecQuad q;
} GateVec;
typedef struct GatePath {
    int count;
    char pad04[12];
    GateVec points[0];
} GatePath;
typedef struct GateObject {
    char pad00[0x10];
    GateVec position;
    char pad20[0x10];
    u8 opacity, pad31;
    u16 drawFlags, flags;
    char pad36[0x32];
    void *state;
    char pad6c[0x3e];
    short classId;
    char padac[0x14];
    GateVec forward, right, up;
} GateObject;
extern int g_mission_initialized __attribute__((sda));
extern GateObject *g_gate_first __attribute__((sda));
extern GateObject *g_gate_second __attribute__((sda));
extern char *g_gate_pending_moby __attribute__((sda));
extern float g_gate_best_player_dot __attribute__((sda)), g_gate_best_view_dot __attribute__((sda));
extern int g_gate_scan_start_index __attribute__((sda)), g_gate_path_index_l10 __attribute__((sda));
extern int g_gate_frame_counter __attribute__((sda));
extern int g_gate_search_flag __attribute__((sda));
extern int g_mission_time_value MACRO_ADDR;
extern SpaceMissionState g_space_mission_state_l10;
extern LevelPath *g_paths_l10[];
extern Moby *g_moby_pool_start_l10[] __attribute__((sda));
extern CameraSystem g_camera_l10;
extern int g_current_map_index;
extern unsigned char g_platinum_bolts[];
extern void cloud_destroy_leftover_objects(void);
extern void space_spawn_enemy_group_pal(void *, int);
extern void hrugis_finish_mission_reward_pal(void *, int), hrugis_reset_mission_state(void *);
extern int ui_show_help_short_l00_pal(void *, int);
extern char *pickup_spawn_if_not_taken_pal(void *, int, int, int);

/* Updates the gate course mission (PAL): on the first call it resets the state and spawns the first
   two gate mobys along the path; then it checks the hero and the camera against the first gate,
   scoring a pass or a miss, advances the gates and colors them. Ends the mission when none are left. */
void gate_course_update_pal(GateObject *controller)
{
    GateVec up, pos, to_player, to_view;
    char *st = controller->state, *other;
    GatePath *path;
    GateObject *gate;
    GateObject **list;
    int count, i;
    float player_dot, view_dot;

    up.q = 0;
    up.v.z = 1;

    if (!g_mission_initialized) {
        g_gate_best_player_dot = -1;
        g_gate_best_view_dot = -1;
        g_mission_initialized = 1;
        g_gate_first = 0;
        g_gate_second = 0;
        g_gate_scan_start_index = 0;
        g_gate_path_index_l10 = 0;
        g_gate_frame_counter = 0;
        g_mission_time_value = 0;
        g_space_mission_state_l10.cease_fire = 0;
        music_Unpause();
        cloud_destroy_leftover_objects();
        if (g_gate_pending_moby)
            DeleteMoby(g_gate_pending_moby);
        space_reset_enemy_kinds();
        g_gate_pending_moby = 0;
        space_set_is_race(1);
        g_space_mission_state_l10.race_path = *(int *)(st + 0x20);
        space_set_no_enemies(0);
        list = space_get_enemy_kinds();
        count = cam_is_look_skipped();
        for (i = 0; i < count; i++) {
            if (list[i]->classId == MOBY_CLASS_FOLLOW_POINT_ROUTE)
                space_spawn_enemy_group_pal(list[i], 1);
        }
        path = (GatePath *)g_paths_l10[*(int *)(st + 0x20)];
        while ((!g_gate_first || !g_gate_second) && g_gate_path_index_l10 != path->count) {
            if (path->points[g_gate_path_index_l10].v.w != -1) {
                gate = CreateMoby(MOBY_CLASS_COURSE_GATE);
                gate->opacity = 255;
                gate->drawFlags = 0x1ff;
                gate->flags |= 0x100;
                if (!g_gate_first)
                    g_gate_first = gate;
                else
                    g_gate_second = gate;
                if (g_gate_path_index_l10 == path->count - 1) {
                    FastVecSub(&gate->forward, (char *)path + g_gate_path_index_l10 * 16,
                                  (char *)path + (g_gate_path_index_l10 * 16 + 0x10));
                    gate->forward.v.w = 0;
                    vec_scale_to_length(&gate->forward, &gate->forward, -1);
                } else {
                    FastVecSub(&gate->forward, (char *)path + (g_gate_path_index_l10 * 16 + 0x20),
                                  (char *)path + (g_gate_path_index_l10 * 16 + 0x10));
                    gate->forward.v.w = 0;
                    vec_scale_to_length(&gate->forward, &gate->forward, 1);
                }
                FastVecCross(&gate->right, &gate->forward, &up);
                vec_scale_to_length(&gate->right, &gate->right, 1);
                FastVecCross(&gate->up, &gate->right, &gate->forward);
                qcopy(&gate->position, (char *)path + (g_gate_path_index_l10 * 16 + 0x10));
                gate->position.v.w = 0;
            }
            g_gate_path_index_l10++;
        }
    }

    if (!g_gate_first && !g_gate_second && !g_gate_search_flag) {
        hrugis_finish_mission_reward_pal(controller, 3);
        return;
    }

    if (level_get_saved_value_b(space_find_enemy_kind(MOBY_CLASS_FOLLOW_POINT_ROUTE))) {
        g_gate_search_flag = 1;
        if (fast_dec_word_timer((int *)(st + 0x50))) {
            g_gate_search_flag = 0;
            *(int *)(st + 0x50) = 200;
            hrugis_reset_mission_state(controller);
            space_reset_enemy_kinds();
        } else
            goto warning;
    } else if (g_gate_frame_counter >= 12) {
        g_gate_search_flag = 1;
        if (!fast_dec_word_timer((int *)(st + 0x50))) {
        warning:
            ui_show_help_short_l00_pal(GetLocalizedString(0x10F6), -1);
        } else {
            g_gate_search_flag = 0;
            hrugis_reset_mission_state(controller);
            space_reset_enemy_kinds();
            *(int *)(st + 0x50) = 200;
        }
    }

    if (g_gate_search_flag)
        return;
    g_mission_time_value = g_mission_time_value + 1;
    if (g_mission_time_value < 2)
        return;

    other = &g_moby_pool_start_l10[0][*(int *)(st + 0x24)];
    qcopy(&pos, g_camera_l10.pos);
    FastVecSub(&to_view, &pos, &g_gate_first->position);
    vec_scale_to_length(&to_view, &to_view, 1);
    FastVecSub(&to_player, other + 0x10, &g_gate_first->position);
    vec_scale_to_length(&to_player, &to_player, 1);
    player_dot = FastVecDot(&g_gate_first->forward, &to_player);
    view_dot = FastVecDot(&g_gate_first->forward, &to_view);

    if ((player_dot != g_gate_best_player_dot && player_dot > 0) || (view_dot != g_gate_best_view_dot && view_dot > 0)) {
        path = (GatePath *)g_paths_l10[*(int *)(st + 0x20)];
        if (fast_vec_dist(&pos, &g_gate_first->position) <= 1.25f
            || fast_vec_dist(other + 0x10, &g_gate_first->position) <= 1.25f) {
            snd_play_from_class_bank(15, 0, controller, 0xfbf);
            space_add_ship_speed(0.5f);
        } else {
            space_add_ship_speed(-0.75f);
            g_gate_frame_counter++;
        }
        DeleteMoby(g_gate_first);
        g_gate_first = g_gate_second;
        g_gate_second = 0;
        while (!g_gate_second && g_gate_path_index_l10 != path->count) {
            if (path->points[g_gate_path_index_l10].v.w != -1) {
                gate = CreateMoby(MOBY_CLASS_COURSE_GATE);
                gate->opacity = 255;
                gate->drawFlags = 0x1ff;
                gate->flags |= 0x100;
                g_gate_second = gate;
                if (g_gate_path_index_l10 == path->count - 1) {
                    FastVecSub(&gate->forward, (char *)path + g_gate_path_index_l10 * 16,
                                  (char *)path + (g_gate_path_index_l10 * 16 + 0x10));
                    gate->forward.v.w = 0;
                    vec_scale_to_length(&gate->forward, &gate->forward, -1);
                } else {
                    FastVecSub(&gate->forward, (char *)path + (g_gate_path_index_l10 * 16 + 0x20),
                                  (char *)path + (g_gate_path_index_l10 * 16 + 0x10));
                    gate->forward.v.w = 0;
                    vec_scale_to_length(&gate->forward, &gate->forward, 1);
                }
                FastVecCross(&gate->right, &gate->forward, &up);
                vec_scale_to_length(&gate->right, &gate->right, 1);
                FastVecCross(&gate->up, &gate->right, &gate->forward);
                qcopy(&gate->position, (char *)path + (g_gate_path_index_l10 * 16 + 0x10));
                gate->position.v.w = 0;
            }
            g_gate_path_index_l10++;
        }
    }

    g_gate_best_player_dot = player_dot;
    g_gate_best_view_dot = view_dot;

    if (g_gate_first) {
        effect_set_enabled(g_gate_first, 1);
        if (g_gate_second)
            effect_set_color(g_gate_first, 0x40008000);
        else
            effect_set_color(g_gate_first, 0x4000c6ff);
    }

    if (g_gate_second) {
        effect_set_enabled(g_gate_second, 1);
        effect_set_color(g_gate_second, 0x40808000);
    } else if (!g_gate_frame_counter && !g_gate_pending_moby && !g_platinum_bolts[g_current_map_index * 4]) {
        g_gate_pending_moby = pickup_spawn_if_not_taken_pal(&g_gate_first->position, 0, -1, -1);
    }
}
