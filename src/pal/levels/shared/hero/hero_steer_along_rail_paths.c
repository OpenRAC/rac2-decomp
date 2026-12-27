#include "common.h"
#include "structs/path.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
extern LevelPath *g_paths_l00[];
typedef struct { int paths[20]; float velocity[4]; float speed, radius; int initialized, pad6C, count; } RailState;
/* Precomputes path segment lengths and steers the hero along the nearest active path. */
typedef struct { float f[4]; } PV; typedef struct { char h[16]; PV p[1]; } PC;
void hero_steer_along_rail_paths_pal(Moby *actor) {
    RailState *state = actor->pvars;
    float previous[4], point[4], delta[4], step[4];
    int segment, best_segment;
    float t, best_t;
    LevelPath *curve;
    LevelPath *best_curve;
    int i, j, path;
    float distance, best_distance, advance, length;
    if (!state || state->paths[0] == -1 || state->count == 0) return;
    if (state->initialized == 0) {
        state->initialized = 1;
        for (path = 0; path < state->count; path++) {
            LevelPath *init_curve = g_paths_l00[state->paths[path]];
            j = 0;
            if (j < init_curve->count - 1) {
                float *lengths = &init_curve->points[0].w;
                char *next = (char *)&init_curve->points[1];
                char *current = (char *)init_curve->points;
                do {
                    *lengths = fast_vec_dist(current, next);
                    j++;
                    next += 16;
                    lengths += 4;
                    current += 16;
                } while (j < init_curve->count - 1);
            }
            init_curve->points[j].w = fast_vec_dist((char *)&init_curve->points[j], init_curve->points);
        }
        actor->update_dist = 0xFF;
    }
    if (g_hero.state.control_mode != HERO_MODE_SLIDE) return;
    best_curve = 0;
    best_distance = 9999.0f;
    for (i = 0; i < state->count; i++) {
        curve = g_paths_l00[state->paths[i]];
        find_nearest_path_point(curve, g_hero.motion.pos, point, &segment, &t, 0, 999.0f, 5.0f, 0.0f);
        distance = fast_vec_dist(g_hero.motion.pos, point);
        if (distance < best_distance) {
            best_curve = curve;
            qcopy(previous, point);
            best_distance = distance;
            best_segment = segment;
            best_t = t;
        }
    }
    if (!best_curve) return;
    advance = 3.7f - (float)g_hero.state_timer * 0.02f;
    if (advance < 0.7f) advance = 0.7f;
    {
        int result = Spline_AdvanceByDistance(best_curve, point, &best_segment, &best_t, 0, advance);
        if (state->radius < best_distance) return;
        if (!result) {
            FastVecSub(step, point, previous);
            FastVecSub(delta, point, g_hero.motion.pos);
            g_hero.slide_pitch = fast_arc_tan(vec_length_xy(step), step[2]);
            g_hero.slide_yaw = fast_arc_tan(delta[0], delta[1]);
            delta[2] = 0;
            ApproachValue(&g_hero.slide_speed, state->speed, 0.0052000005f);
            length = FastVecLength(delta);
            if (length > 0.001f) vec_scale_to_length(g_hero.motion.platform_delta, delta, g_hero.slide_speed);
            g_hero.motion.platform_delta[3] = 0;
            qcopy(state->velocity, g_hero.motion.platform_delta);
            if (g_hero.slide_timer < 25) g_hero.slide_timer = 25;
        } else {
            FastVecScale(state->velocity, state->velocity, 0.98800004f);
            qcopy(g_hero.motion.platform_delta, state->velocity);
            g_hero.motion.platform_delta[3] = 0;
        }
    }
}
