#include "structs/hero.h"
#include "names.h"

extern int g_current_map_index;
extern int ref_L18_002E42F8_00;
extern char g_ground_query_height[];
extern float math_fabs(float);
extern void BuildOffsetVectorPair(void *, void *, int, float, float);
extern int CollLine(void *, void *, int, void *, int);
extern short GetCollHitMaterial(void);
extern int hero_l18_set_move_state(int, int);
extern int hero_play_sound(int, int);

/* Same body as func_L00_002C8E10 plus a mode-4 early exit before the resident checks. */
/* Checks whether the hero has walked off a ledge and, if so, starts the falling state. */
int hero_check_ledge_fall(void)
{
    float start[4], end[4];
    float range;
    Hero *hero = &g_hero;
    int falling;

    if (hero->state.current == HERO_STATE_FATAL_FALL || hero->state.current == HERO_STATE_DROWN)
        return 0;
    falling = 0;
    if (hero->in_water) {
        int motion = hero->state.control_mode;
        if (motion == 0x11) {
            if (hero->state.step != 1 && hero->motion.displacement[2] > 0.0f
                    && hero->motion.pos[2] > hero->water_surface_z - 0.4f)
                falling = 1;
        } else if (motion != 0x12 && motion != 3) {
            range = 0.2f;
            if (range < math_fabs(hero->motion.velocity[2]) + 0.07f)
                range = math_fabs(hero->motion.velocity[2]) + 0.07f;
            if (math_fabs(hero->water_surface_z - (hero->motion.pos[2] + 0.45f)) < range
                    && (hero->state.control_mode != HERO_MODE_JUMP || hero->past_jump_apex)
                    && hero->water_depth > 0.8f && hero->motion.displacement[2] < 0.0f)
                falling = 1;
            {
                Hero *q = &g_hero;

                if (q->motion.pos[2] < q->water_surface_z - 0.8f
                        && (q->state.control_mode != HERO_MODE_JUMP || q->past_jump_apex))
                    falling = 1;
            }
        }
    }
    hero = &g_hero;
    range = 0.27f;
    if (range < math_fabs(hero->motion.velocity[2]) + 0.07f)
        math_fabs(hero->motion.velocity[2]);
    if (hero->state.current == HERO_STATE_WATER_JUMP && hero->past_jump_apex
            && hero->motion.pos[2] < hero->water_surface_z - 0.7f)
        falling = 1;
    {
        Hero *g = &g_hero;

        if (g->vehicle_mode == 4) {
            if (falling) {
                g->health.hp = 0;
                hero_l18_set_move_state(HERO_STATE_DEATH_145, 1);
                return 1;
            }
            return 0;
        }
    }
    if (g_current_map_index != 0xC) {
        Hero *resident = &g_hero;
        int motion = resident->state.control_mode;
        if (motion != 0x11 && motion != 0x12 && motion != 7
                && resident->state.current != HERO_STATE_WATER_JUMP && (ref_L18_002E42F8_00 & 15) == 0) {
            float distance = 4.0f;
            if (ref_L18_002E42F8_00 % 0x3F == 0)
                distance = 16.0f;
            BuildOffsetVectorPair(start, end, 0, distance, 1.3f);
            if (CollLine(start, end, 2, resident->moby, 0)) {
                resident->ground_type = GetCollHitMaterial();
                if (resident->ground_type == GROUND_WATER) {
                    start[2] = *(float *)g_ground_query_height - 0.01f;
                    if (!CollLine(start, end, 2, resident->moby, 0)) {
                        if (resident->state.control_mode == HERO_MODE_DYING || resident->health.hp == 0)
                            hero_l18_set_move_state(HERO_STATE_DROWN, 1);
                        else
                            hero_l18_set_move_state(HERO_STATE_SWIM_IDLE, 1);
                        return 1;
                    }
                }
            }
        }
    }
    if (falling) {
        Hero *fallState = &g_hero;
        if (fallState->state.control_mode == HERO_MODE_DYING || fallState->health.hp == 0)
            hero_l18_set_move_state(HERO_STATE_DROWN, 1);
        else
            hero_l18_set_move_state(HERO_STATE_WATER_SURFACE_ENTRY, 1);
        hero_play_sound(3, 0);
    }
    return falling;
}
