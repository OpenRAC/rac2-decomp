#include "common.h"
#include "enums/level.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "game/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/collision.h"

extern int g_current_map_index;
extern int g_level_frame_count;
extern char g_ground_query_height[];

/* Same body as hero_check_fall_transition plus a mode-4 early exit before the resident checks. */
/* Checks whether the hero has walked off a ledge and, if so, starts the falling state. */
int hero_check_ledge_fall(void)
{
    float start[4], end[4];
    float range;
    int falling;

    if (g_hero.state.current == HERO_STATE_FATAL_FALL || g_hero.state.current == HERO_STATE_DROWN)
        return 0;
    falling = 0;
    if (g_hero.in_water) {
        int motion = g_hero.state.control_mode;
        if (motion == HERO_MODE_SWIM) {
            if (g_hero.state.step != 1 && g_hero.motion.displacement[2] > 0.0f
                    && g_hero.motion.pos[2] > g_hero.water_surface_z - 0.4f)
                falling = 1;
        } else if (motion != HERO_MODE_WATER_SURFACE && motion != HERO_MODE_LEDGE) {
            range = 0.2f;
            if (range < math_fabs(g_hero.motion.velocity[2]) + 0.07f)
                range = math_fabs(g_hero.motion.velocity[2]) + 0.07f;
            if (math_fabs(g_hero.water_surface_z - (g_hero.motion.pos[2] + 0.45f)) < range
                    && (g_hero.state.control_mode != HERO_MODE_JUMP || g_hero.past_jump_apex)
                    && g_hero.water_depth > 0.8f && g_hero.motion.displacement[2] < 0.0f)
                falling = 1;

            if (g_hero.motion.pos[2] < g_hero.water_surface_z - 0.8f
                    && (g_hero.state.control_mode != HERO_MODE_JUMP || g_hero.past_jump_apex))
                falling = 1;
        }
    }
    range = 0.27f;
    if (range < math_fabs(g_hero.motion.velocity[2]) + 0.07f)
        math_fabs(g_hero.motion.velocity[2]);
    if (g_hero.state.current == HERO_STATE_WATER_JUMP && g_hero.past_jump_apex
            && g_hero.motion.pos[2] < g_hero.water_surface_z - 0.7f)
        falling = 1;

    if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT) {
        if (falling) {
            g_hero.health.hp = 0;
            hero_set_move_state_l18(HERO_STATE_RECEIVER_BOT_DYING, 1);
            return 1;
        }
        return 0;
    }
    if (g_current_map_index != LEVEL_TODANO) {
        int motion = g_hero.state.control_mode;
        if (motion != HERO_MODE_SWIM && motion != HERO_MODE_WATER_SURFACE && motion != HERO_MODE_HURT
                && g_hero.state.current != HERO_STATE_WATER_JUMP && (g_level_frame_count & 15) == 0) {
            float distance = 4.0f;
            if (g_level_frame_count % 0x3F == 0)
                distance = 16.0f;
            BuildOffsetVectorPair(start, end, 0, distance, 1.3f);
            if (CollLine(start, end, 2, g_hero.moby, 0)) {
                g_hero.ground_type = GetCollHitMaterial();
                if (g_hero.ground_type == GROUND_WATER) {
                    start[2] = *(float *)g_ground_query_height - 0.01f;
                    if (!CollLine(start, end, 2, g_hero.moby, 0)) {
                        if (g_hero.state.control_mode == HERO_MODE_DYING || g_hero.health.hp == 0)
                            hero_set_move_state_l18(HERO_STATE_DROWN, 1);
                        else
                            hero_set_move_state_l18(HERO_STATE_SWIM_IDLE, 1);
                        return 1;
                    }
                }
            }
        }
    }
    if (falling) {
        if (g_hero.state.control_mode == HERO_MODE_DYING || g_hero.health.hp == 0)
            hero_set_move_state_l18(HERO_STATE_DROWN, 1);
        else
            hero_set_move_state_l18(HERO_STATE_WATER_SURFACE_ENTRY, 1);
        hero_play_sound(3, 0);
    }
    return falling;
}
