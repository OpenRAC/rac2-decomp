#include "common.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "enums/level.h"
#include "pvars/enemy_hoverbike.h"
#include "pvars/hoverbike_racer.h"
#include "structs/moby.h"
#include "structs/path.h"
#include "globals/race_challenge_entry.h"
/* UpdateRacerRouteChoice_pal, the PAL copy of UpdateRacerRouteChoice: the same C, where the sway timer of 60 frames
   per unit becomes (x * 300 + 2) / 6 and the branch cooldowns 180 and 120 become 150 and 100.
   In a unit of its own: it needs -frac2-gcse-unsplit-edges (config/cflags.txt), so gcse leaves the
   reload of the main route index at the label of the rejoin test. */

extern LevelPath *g_paths_l04[];
extern RaceChallengeEntry g_race_challenge_table[];
extern int g_current_race_index MACRO_ADDR;
extern Moby *g_moby_pool_start_l04 MACRO_ADDR;
extern int g_current_map_index MACRO_ADDR;
extern char g_linked_level_number_d[];     /* an absolute symbol: 4 in level 04 */


/* Starts its last route from its first point at the given speed. */
#define START_LAST_ROUTE(speed) \
    { \
        LevelPath *route_ = D_L04_001FE340[vars->last_route]; \
 \
        vars->route_key = 0; \
        vars->route = route_; \
        vars->side_offset = 0.0f; \
        vars->route_distance = speed; \
        anim_sample_key_track(speed, route_->points[0].w, route_, &vars->route_key, &vars->route_fraction, vars->route_point); \
        vars->side_offset_time = -1000; \
    }

/* Joins the current route at the point nearest the object, a little ahead of it. */
#define JOIN_ROUTE(path_) \
    { \
        float base_ = IntToFloat(FindNearestRoutePointIndex(self, path_, 0)) * vars->route->points[0].w; \
        float ahead_; \
 \
        if (vars->near_hero != 0) { \
            ahead_ = base_ + 15.0f; \
        } else { \
            ahead_ = base_ + 5.0f; \
        } \
        vars->route_distance = ahead_; \
        anim_sample_key_track(ahead_, vars->route->points[0].w, vars->route, &vars->route_key, &vars->route_fraction, \
                      vars->route_point); \
    }

/* Picks a new sideways wobble and the time until the next one. */
#define SWAY() \
    { \
        vars->side_offset += math_random_float_range(-0.25f, 0.25f); \
        if (vars->side_offset > 1.5f) { \
            vars->side_offset = 1.5f; \
        } \
        if (vars->side_offset < -1.5f) { \
            vars->side_offset = -1.5f; \
        } \
    }
#define NEXT_SWAY() (vars->side_offset_time = FloatToInt((math_random_float_range(3.0f, 6.0f) * 300.0f + 2.0f) * 0.16666667f))
#define WOBBLE() { SWAY(); NEXT_SWAY(); }

/* A racer's route choice in Barlow and Joba: takes the shortcuts at the scripted points,
   turns onto a nearby branch route at random, and rejoins its main route at the end of a
   branch. */
void UpdateRacerRouteChoice_pal(Moby *self)
{
    float delta[4];
    EnemyHoverbikeVars *vars;
    HoverbikeRacerVars *leader_vars;
    int i; /* 1 while a branch route may still be picked this frame, then the branch index */

    vars = self->pvars;
    i = 1;
    leader_vars = vars->target->pvars;

    if (vars->path == -1) {
        return;
    }
    if (g_current_map_index == LEVEL_JOBA) {
        if (vars->route == g_paths_l04[vars->path] && vars->course_point >= 0xBA && vars->course_point < 0xCD
            && vars->crash_count >= 5) {
            START_LAST_ROUTE(4.0f);
        }
        if (vars->has_chosen_route == 0 && vars->course_path == -1 && vars->course_point >= 0x2C && vars->course_point < 0x33) {
            s32 *shortcut_vars = ((Moby *)((u8 *)g_moby_pool_start_l04 + (leader_vars->shortcut_moby << 8)))->pvars;

            if (shortcut_vars[5] == 0) {
                if (math_random_float_range(0.0f, 1.0f) < 0.9f - (float)(10 - vars->skill) * 0.03f) {
                    LevelPath *route = g_paths_l04[vars->branches[1]];

                    vars->route = route;
                    JOIN_ROUTE(route);
                    SWAY();
                    i = 0;
                    NEXT_SWAY();
                    vars->has_chosen_route = 1;
                    vars->route_choice_frames = 150;
                } else {
                    i = 0;
                }
            } else {
                if (math_random_float_range(0.0f, 1.0f) < 0.9f) {
                    vars->has_chosen_route = 1;
                    vars->route_choice_frames = 150;
                }
                i = 0;
            }
        }
    }
    if ((int)g_linked_level_number_d == 40 || g_current_map_index == LEVEL_BARLOW) {
        if (vars->route == g_paths_l04[vars->path] && vars->course_point >= 0x1AA && vars->course_point < 0x1B3
            && vars->crash_count >= 2 && IsPointInCuboid(self->position, leader_vars->last_route_cuboid) != 0) {
            START_LAST_ROUTE(2.0f);
        }
        if (vars->route == g_paths_l04[vars->extra_branches[0]] && vars->course_point >= 0xAB && vars->course_point < 0xAF
            && vars->crash_count >= 4) {
            LevelPath *route = g_paths_l04[vars->path];

            vars->route = route;
            JOIN_ROUTE(route);
        }
    }
    if (fast_dec_byte_timer(&vars->route_choice_frames) != 0 && vars->has_chosen_route == 0 && vars->route == g_paths_l04[vars->path]
        && i) {
        for (i = 0; i < 5; i++) {
            int id = vars->branches[i];

            if (id != -1) {
                LevelPath *branch = g_paths_l04[id];

                FastVecSub(delta, &branch->points[0], vars->route_point);
                if (vector_length_sq(delta) < 25.0f) {
                    if (math_random_int_below(2) == 0) {
                        vars->route = branch;
                    } else {
                        vars->route_choice_frames = 100;
                    }
                }
            }
        }
        if (g_race_challenge_table[g_current_race_index].flags & RACE_LONG_COURSE) {
            for (i = 0; i < 4; i++) {
                int id = vars->extra_branches[i];

                if (id != -1) {
                    LevelPath *branch = g_paths_l04[id];

                    FastVecSub(delta, &branch->points[0], vars->route_point);
                    if (vector_length_sq(delta) < 25.0f) {
                        if (math_random_int_below(2) == 0) {
                            vars->route = branch;
                        } else {
                            vars->route_choice_frames = 100;
                        }
                    }
                }
            }
        }
        if (vars->route != g_paths_l04[vars->path]) {
            JOIN_ROUTE(vars->route);
            WOBBLE();
        }
    } else if (vars->route != g_paths_l04[vars->path] && vars->route_key == vars->route->count - 1) {
        LevelPath *route = g_paths_l04[vars->path];

        vars->route = route;
        JOIN_ROUTE(route);
        WOBBLE();
    }
    if (vars->route_choice_frames == 0) {
        vars->has_chosen_route = 0;
    }
}
