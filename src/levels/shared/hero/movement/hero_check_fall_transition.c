#include "structs/hero.h"
#include "names.h"
extern int g_current_map_index;
extern int g_frame_l00_counter;
extern char g_hero_ground_height[];
extern float math_fabs(float);
extern void BuildOffsetVectorPair(void *, void *, int, float, float);
extern int CollLine(void *, void *, int, void *, int);
extern short GetCollHitMaterial(void);
extern int hero_l00_set_move_state(int, int);
extern int hero_play_sound(int, int);

/* Decide whether the resident should transition after falling or leaving support. */
int hero_check_fall_transition(void)
{
    float start[4], end[4];
    float range;
    Hero *p = &g_hero;
    int falling;

    if (p->state.current == HERO_STATE_FATAL_FALL || p->state.current == HERO_STATE_DROWN)
        return 0;
    falling = 0;
    if (p->in_water) {
        int motion = p->state.control_mode;
        if (motion == 0x11) {
            if (p->state.step != 1 && p->motion.displacement[2] > 0.0f
                    && p->motion.pos[2] > p->water_surface_z - 0.4f)
                falling = 1;
        } else if (motion != 0x12 && motion != 3) {
            range = 0.2f;
            if (range < math_fabs(p->motion.velocity[2]) + 0.07f)
                range = math_fabs(p->motion.velocity[2]) + 0.07f;
            if (math_fabs(p->water_surface_z - (p->motion.pos[2] + 0.45f)) < range
                    && (p->state.control_mode != HERO_MODE_JUMP || p->past_jump_apex)
                    && p->water_depth > 0.8f && p->motion.displacement[2] < 0.0f)
                falling = 1;
            {
                Hero *q = &g_hero;

                if (q->motion.pos[2] < q->water_surface_z - 0.8f
                        && (q->state.control_mode != HERO_MODE_JUMP || q->past_jump_apex))
                    falling = 1;
            }
        }
    }
    p = &g_hero;
    range = 0.27f;
    if (range < math_fabs(p->motion.velocity[2]) + 0.07f)
        math_fabs(p->motion.velocity[2]);
    if (p->state.current == HERO_STATE_WATER_JUMP && p->past_jump_apex
            && p->motion.pos[2] < p->water_surface_z - 0.7f)
        falling = 1;
    if (g_current_map_index != 0xC) {
        Hero *resident = &g_hero;
        int motion = resident->state.control_mode;
        if (motion != 0x11 && motion != 0x12 && motion != 7
                && resident->state.current != HERO_STATE_WATER_JUMP && (g_frame_l00_counter & 15) == 0) {
            float distance = 4.0f;
            if (g_frame_l00_counter % 0x3F == 0)
                distance = 16.0f;
            BuildOffsetVectorPair(start, end, 0, distance, 1.3f);
            if (CollLine(start, end, 2, resident->moby, 0)) {
                resident->ground_type = GetCollHitMaterial();
                if (resident->ground_type == GROUND_WATER) {
                    start[2] = *(float *)g_hero_ground_height - 0.01f;
                    if (!CollLine(start, end, 2, resident->moby, 0)) {
                        if (resident->state.control_mode == HERO_MODE_DYING || resident->health.hp == 0)
                            hero_l00_set_move_state(HERO_STATE_DROWN, 1);
                        else
                            hero_l00_set_move_state(HERO_STATE_SWIM_IDLE, 1);
                        return 1;
                    }
                }
            }
        }
    }
    if (falling) {
        Hero *fallState = &g_hero;
        if (fallState->state.control_mode == HERO_MODE_DYING || fallState->health.hp == 0)
            hero_l00_set_move_state(HERO_STATE_DROWN, 1);
        else
            hero_l00_set_move_state(HERO_STATE_WATER_SURFACE_ENTRY, 1);
        hero_play_sound(3, 0);
    }
    return falling;
}
