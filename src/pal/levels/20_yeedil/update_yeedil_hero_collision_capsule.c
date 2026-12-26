#include "names.h"
/* func_PAL_L20_002C6358, the PAL copy of func_L20_002C63F0: the same C, where lit 0.024f becomes 0.0288f. */
#include "common.h"
#include "structs/hero.h"


/* EE integer and FP argument banks retain their original order. */
extern void UpdateYeedilHeroCollisionCapsule_pal(void);

typedef struct {
    unsigned char pad0[440];
    int state_timer;
    unsigned char pad1bc[148];
    float capsule_top;
    float capsule_bottom;
    float top_target;
    float bottom_target;
    float radius_target;
    float radius;
    float radius_velocity;
    unsigned char pad26c[27];
    unsigned char wall_hit;
    unsigned char pad288[184];
    int field340;
    unsigned char pad344[346];
    unsigned char past_jump_apex;
    unsigned char pad49f[13];
    short takeoff_frame;
    unsigned char pad4ae[10];
    float field4b8;
    unsigned char pad4bc[4054];
    unsigned char field1492;
    unsigned char pad1493[1];
    unsigned char base_condition;
    unsigned char pad1495[3583];
    int move_state;
    unsigned char pad2298[4];
    int control_mode;
    unsigned char pad22a0[4];
    int previous_control_mode;
    unsigned char pad22a8[8];
    int field22b0;
    unsigned char vehicle_mode;
} HeroCapsuleState;
extern float ApproachValue(float *, float, float);
extern float vec_distance_xy(char *, char *);
extern float math_spring_float_to_goal(float *, float *, float, float, float, float);

/* func_L20_002B7A48 is defined in L20_002B7A48-selector.c. */

/*W23E*/

/* func_L20_002B93E0 is defined in L20_002B7A48-g8.c (it reaches data through $gp). */

/* func_L20_002C5A48 is defined in L20_002C5A48-qcopy.c (its copies need the grouped-copy profile). */

/* func_L20_002C5D00 is defined in L20_002B7A48-g8.c (it reaches data through $gp). */

/* Grows or shrinks the hero collision capsule toward the size its current pose needs. (PAL: faster approach rate) */
void UpdateYeedilHeroCollisionCapsule_pal(void)
{
    Hero *hero = &g_hero;
    switch (hero->vehicle_mode) {
    case HERO_AS_CLANK:
        hero->capsule_top_target = 0.5999999642372131f;
        hero->capsule_bottom_target = 0.45000001788139343f;
        hero->capsule_radius_target = 0.3f;
        break;
    case HERO_AS_RATCHET:
    case 4:
        hero->capsule_top_target = 0.8f;
        hero->capsule_bottom_target = 0.7f;
        hero->capsule_radius_target = 0.44999998807907104f;
        break;
    }
    if (g_hero.state.control_mode == HERO_MODE_JUMP) {
        if (g_hero.takeoff_frame < g_hero.state_timer && !g_hero.past_jump_apex)
            g_hero.capsule_bottom_target = g_hero.jump_capsule_bottom;
    } else if (g_hero.state.current == HERO_STATE_FALL) {
        g_hero.capsule_bottom_target = 0.5f;
    } else if (g_hero.state.current == HERO_STATE_CROUCH) {
        g_hero.capsule_top_target = 0.3500000238418579f;
    } else if ((unsigned)(g_hero.state.control_mode - 17) < 2) {
        g_hero.capsule_top_target = 0.0f;
        g_hero.capsule_bottom_target = 0.0f;
    } else if (g_hero.on_ice_ground && g_hero.grounded_frames) {
        g_hero.capsule_top_target = 0.8f;
        g_hero.capsule_bottom_target = 0.9f;
    } else if (g_hero.state.current == HERO_STATE_FREEZE_IN_WATER) {
        g_hero.capsule_radius_target = 0.8f;
    }
    if (!g_hero.wall_hit || g_hero.state.prev_control_mode == HERO_MODE_WATER_SURFACE ||
        g_hero.state.prev2_control_mode == HERO_MODE_WATER_SURFACE ||
        (g_hero.vehicle_mode == HERO_AS_RATCHET && g_hero.capsule_bottom < 0.53f) ||
        g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.in_water ||
        vec_distance_xy((char *)&(*(HeroCapsuleState *)((u8 *)&g_hero)) + 0x240, (char *)&(*(HeroCapsuleState *)((u8 *)&g_hero)) + 0x80) >
            g_hero.capsule_radius * 0.5f) {
        ApproachValue(&g_hero.capsule_top, g_hero.capsule_top_target, 0.024f);
        ApproachValue(&g_hero.capsule_bottom, g_hero.capsule_bottom_target, 0.024f);
        math_spring_float_to_goal(&g_hero.capsule_radius, &g_hero.capsule_radius_velocity,
                     g_hero.capsule_radius_target, 0.028800001f, 0.43200004f, 0.080000006f);
    }
}

