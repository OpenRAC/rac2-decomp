#include "common.h"
#include "structs/path.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "globals/race_challenge_entry.h"
#include "globals/route_path_entry.h"

typedef struct {
    u8 pad000[0x14];
    s32 f14;
    u8 pad018[0x1A0 - 0x18];
    s32 f1A0;
    s32 objectIndex;
    u8 pad1A8[0x314 - 0x1A8];
    s32 f314;
    s32 animFrame;
    u8 pad31C[0x654 - 0x31C];
    s32 pathPoint;
    f32 pathOffset;
    s32 pathTimer;
    u8 pad660[0x6A0 - 0x660];
    f32 pos[4];
    u8 pad6B0[0x6D0 - 0x6B0];
    RoutePathEntry *route;
    s32 f6D4;
    f32 routeSpeed;
    u8 pad6DC[0x6E0 - 0x6DC];
    s32 homeRoute;
    s32 links[5];
    s32 altLinks[4];
    s32 f708;
    s32 f70C;
    s32 switchTimer;
    u8 pad714[4];
    s32 switching;
} RouteState;

extern s32 g_current_map_index;
extern LevelPath *g_paths_l04[];
/* Object table, 0x100 bytes per object. */
extern u8 *g_racer_route_moby_base __attribute__((sda));
extern s32 g_racer_route_bike_mode __attribute__((sda));
extern s32 g_racer_route_race_index __attribute__((sda));
extern RaceChallengeEntry g_race_challenge_table[];

/* The EE ABI assigns the float and integer argument banks independently. */

/* Selects linked routes near the object and returns completed routes to the main route. */
void UpdateLinkedRouteSelection(Moby *object)
{
    f32 delta[4] __attribute__((aligned(16)));
    RouteState *state = object->pvars;
    LevelPath *route;
    s32 allowed = 1, i;
    f32 amount;

    if (state->homeRoute == -1)
        return;

    if (g_current_map_index == LEVEL_JOBA) {
        if (state->route == g_paths_l04[state->homeRoute] && state->animFrame >= 186 &&
            state->animFrame < 205 && state->f70C >= 5) {
            state->route = (RoutePathEntry *)g_paths_l04[state->f708];
            state->pathPoint = 0;
            state->pathOffset = 0;
            state->routeSpeed = 4.0f;
            anim_sample_key_track(4.0f, state->route->length, state->route, &state->pathPoint, &state->f6D4, state->pos);
            state->pathTimer = -1000;
        }
        if (!state->switching && state->f314 == -1 && state->animFrame >= 44 && state->animFrame < 51) {
            if (((RouteState *)((Moby *)(g_racer_route_moby_base + (state->objectIndex << 8)))->pvars)->f14 == 0) {
                state->route = (RoutePathEntry *)g_paths_l04[state->links[1]];
                amount = IntToFloat(FindNearestRoutePointIndex(object, state->route, 0)) * state->route->length;
                state->routeSpeed = amount + (g_racer_route_bike_mode ? 20.0f : 5.0f);
                anim_sample_key_track(state->routeSpeed, state->route->length, state->route, &state->pathPoint, &state->f6D4, state->pos);
                state->pathOffset += math_random_float_range(-0.25f, 0.25f);
                if (state->pathOffset > 1.5f)
                    state->pathOffset = 1.5f;
                if (state->pathOffset < -1.5f)
                    state->pathOffset = -1.5f;
                state->pathTimer = FloatToInt(math_random_float_range(3.0f, 6.0f) * 60.0f);
                state->switching = 1;
                state->switchTimer = 180;
            } else {
                state->switching = 1;
                state->switchTimer = 180;
            }
            allowed = 0;
        }
    }

    if (g_current_map_index == LEVEL_BARLOW) {
        if (state->route == g_paths_l04[state->homeRoute] && state->animFrame >= 426 &&
            state->animFrame < 432 && state->f70C >= 6 && IsPointInCuboid(object->position, state->f1A0)) {
            state->route = (RoutePathEntry *)g_paths_l04[state->f708];
            state->pathPoint = 0;
            state->pathOffset = 0;
            state->routeSpeed = 2.0f;
            anim_sample_key_track(2.0f, state->route->length, state->route, &state->pathPoint, &state->f6D4, state->pos);
            state->pathTimer = -1000;
        }
        if (state->route == g_paths_l04[state->altLinks[0]] && state->animFrame >= 171 &&
            state->animFrame < 175 && state->f70C >= 4) {
            state->route = (RoutePathEntry *)g_paths_l04[state->homeRoute];
            amount = IntToFloat(FindNearestRoutePointIndex(object, state->route, 0)) * state->route->length;
            state->routeSpeed = amount + (g_racer_route_bike_mode ? 20.0f : 5.0f);
            anim_sample_key_track(state->routeSpeed, state->route->length, state->route, &state->pathPoint, &state->f6D4, state->pos);
        }
    }

    if (fast_dec_word_timer(&state->switchTimer) && !state->switching && allowed &&
        state->route == (RoutePathEntry *)g_paths_l04[state->homeRoute]) {
        for (i = 0; i < 5; i++) {
            if (state->links[i] != -1) {
                route = g_paths_l04[state->links[i]];
                FastVecSub(delta, route->points, state->pos);
                if (vector_length_sq(delta) < 25.0f) {
                    if (math_random_int_below(2) == 0)
                        state->route = route;
                    else
                        state->switchTimer = 120;
                }
            }
        }
        if (g_race_challenge_table[g_racer_route_race_index].flags & RACE_LONG_COURSE) {
            for (i = 0; i < 4; i++) {
                if (state->altLinks[i] != -1) {
                    route = g_paths_l04[state->altLinks[i]];
                    FastVecSub(delta, route->points, state->pos);
                    if (vector_length_sq(delta) < 25.0f) {
                        if (math_random_int_below(2) == 0)
                            state->route = route;
                        else
                            state->switchTimer = 120;
                    }
                }
            }
        }
        if (state->route != (RoutePathEntry *)g_paths_l04[state->homeRoute]) {
            amount = IntToFloat(FindNearestRoutePointIndex(object, state->route, 0)) * state->route->length;
            state->routeSpeed = amount + (g_racer_route_bike_mode ? 20.0f : 5.0f);
            anim_sample_key_track(state->routeSpeed, state->route->length, state->route, &state->pathPoint, &state->f6D4, state->pos);
            state->pathOffset += math_random_float_range(-0.25f, 0.25f);
            if (state->pathOffset > 1.5f)
                state->pathOffset = 1.5f;
            if (state->pathOffset < -1.5f)
                state->pathOffset = -1.5f;
            state->pathTimer = FloatToInt(math_random_float_range(3.0f, 6.0f) * 60.0f);
        }
    } else if (state->route != g_paths_l04[state->homeRoute] && state->pathPoint == state->route->count - 1) {
        state->route = (RoutePathEntry *)g_paths_l04[state->homeRoute];
        amount = IntToFloat(FindNearestRoutePointIndex(object, state->route, 0)) * state->route->length;
        state->routeSpeed = amount + (g_racer_route_bike_mode ? 20.0f : 5.0f);
        anim_sample_key_track(state->routeSpeed, state->route->length, state->route, &state->pathPoint, &state->f6D4, state->pos);
        state->pathOffset += math_random_float_range(-0.25f, 0.25f);
        if (state->pathOffset > 1.5f)
            state->pathOffset = 1.5f;
        if (state->pathOffset < -1.5f)
            state->pathOffset = -1.5f;
        state->pathTimer = FloatToInt(math_random_float_range(3.0f, 6.0f) * 60.0f);
    }

    if (state->switchTimer <= 0)
        state->switching = 0;
}
