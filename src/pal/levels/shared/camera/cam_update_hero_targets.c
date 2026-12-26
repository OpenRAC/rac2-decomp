/* cam_update_hero_targets_pal, the PAL copy of cam_update_hero_targets: the same C, where lit 0.024f becomes 0.0288f. */
#include "common.h"
#include "pal_units.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "structs/camera.h"

typedef union { int quad __attribute__((mode(TI))); struct { float x, y, z, w; } f; } HopVector;
#define HOP_PLAYER (*(Hero *)g_hero_l03)
typedef struct {
    unsigned char pad_0[0x158];
    float angle;
    unsigned char pad_15C[0x214];
    HopVector basis;
} HopSavedState;
extern CameraSystem g_camera_l03_state;
#define HOP_SAVED (*(HopSavedState *)&g_camera_l03_state)
/* Object (moby) header: its state pointer and class id. */
/* Particle record returned by SpawnSpinningSparkParticle; its payload follows at 0x20. */
typedef struct {
    unsigned char pad_0[4];
    int mode;
    unsigned char pad_8[2];
    unsigned char alpha;
    unsigned char alpha_copy;
} ParticlePayload;

/* Particle emitter inputs; the two register banks retain their EE argument order. */
extern Particle *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, unsigned int, int);

#define MACRO_ADDR __attribute__((section(".sdata")))

extern unsigned char g_hero_l03[];

extern int r1_D_L02_0015F04C MACRO_ADDR;

extern VecQuad g_default_quad;

/* hero_place_held_object_in_front is in its dedicated zero-vector profile unit. */

/* Picks target values for the hero's camera settings from the hero's state, then eases the current values toward them. (PAL: 50 Hz easing rates) */
void cam_update_hero_targets_pal(void) {
    switch (g_hero_l03[0x22B4]) {
    case 0:
        *(float *)(g_hero_l03 + 0x258) = 0.8f;
        *(float *)(g_hero_l03 + 0x25C) = 0.7f;
        *(float *)(g_hero_l03 + 0x260) = 0.45f;
        break;
    case 1:
        *(float *)(g_hero_l03 + 0x258) = 0.59999996f;
        *(float *)(g_hero_l03 + 0x25C) = 0.45000002f;
        *(float *)(g_hero_l03 + 0x260) = 0.3f;
        break;
    }
    {
        Hero *hero = g_hero_l03;
        if (hero->state.control_mode == HERO_MODE_JUMP) {
            if (hero->takeoff_frame < hero->state_timer && !hero->past_jump_apex)
                hero->capsule_bottom_target = hero->jump_capsule_bottom;
        } else if (hero->state.current == HERO_STATE_FALL) {
            hero->capsule_bottom_target = 0.5f;
        } else if (hero->state.current == HERO_STATE_CROUCH) {
            hero->capsule_top_target = PER_SEC(21);
        } else if (hero->state.current == HERO_STATE_FREEZE_IN_WATER) {
            hero->capsule_radius_target = 0.8f;
        }
    }
    if (!g_hero_l03[0x287] || *(int *)(g_hero_l03 + 0x22A4) == 0x12 ||
        *(int *)(g_hero_l03 + 0x22B0) == 0x12 ||
        (!g_hero_l03[0x22B4] && *(float *)(g_hero_l03 + 0x254) < 0.53f) ||
        *(int *)(g_hero_l03 + 0x229C) == 0x11 || g_hero_l03[0x1494] ||
        vec_distance_xy(g_hero_l03 + 0x240, g_hero_l03 + 0x80) > *(float *)(g_hero_l03 + 0x264) * 0.5f) {
        float *settings = (float *)(g_hero_l03 + 0x250);
        Hero *hero = g_hero_l03;
        ApproachValue(settings, hero->capsule_top_target, 0.024f);
        ApproachValue(settings + 1, hero->capsule_bottom_target, 0.024f);
        math_spring_float_to_goal(settings + 5, settings + 6, hero->capsule_radius_target, PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(4)));
    }
}

/* Per-state airborne steering of the player: velocity, facing and speed targets. */
#undef HOP_PLAYER
#undef HOP_SAVED

/* rac1-decomp src/overlays/shared/camera_001FC308.c: func_L02_001FC308 */
/* Adapted from Lombyte (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/overlays/shared/gameplay/camera/001fc008.c, FUN_L02_001fc008. */
/* Emits two particle groups scaled by the object's transformed basis length. */
extern float (*g_path_l03_entry_table[])[4];

/* Effect state hung off an object: four vertex-table indices, a vertex count and an offset. */
/* Adjusts each vertex of the object's groups relative to a computed centre, then offsets it by the state vector. */
float bot_compute_speed_from_turn(unsigned char *);

/* The level's own copy of the object's tilt routine (moby_aim_body_toward_point), at another address
   in every level that has it. */
/* The position the tilt is measured from: a four-float vector in the boot's resident data. */
/* The level's entity table base, the group count and the table of group id lists (in the
   resident image: the list of group hero ends after its first entry with bit 15 set). */
/* The part of the object's private state (at +0x68) that these walks read: eight group ids at
   +0x200 and the id of an entity at +0x220. */

/* Returns the entity nearest to the object, within 15.0, among its eight groups, that has bit 12
   of its flags at 0x34 set, a value of 5 at 0x46 of the record at 0x24, a height (at 0x18)
   within 1.5 of the object's and that route_check_points accepts, or 0. */
/* Returns the entity of class 0xEF9 nearest to the object, within 15.0, among its eight groups
   (moby_get_count_in_state_two and route_check_points must both accept it), or 0. */
/* Returns the first entity of class 0x97A, in the object's eight groups, that
   moby_check_against_stored_value finds near the object or near the player, or 0. The group table is reached
   through a local pointer: with its address computed once outside the loops, the walk's other
   constants (0x97A, 0xFF, the player's address) all fit loop.c's budget for moving invariants
   out of the walk, as in retail. */
/* Returns the entity of class 0xE87 or 0xE88 in state 1 nearest to the object, within 14.0,
   among its eight groups, or 0. */
/* Returns the entity of class 0xB10, or of class 0xF4D that moby_is_in_state_one accepts (state 1),
   nearest to the object, within 10.0, among its eight groups (entities in state 0xFE or 0xFD are
   skipped), or 0. The group table goes through a local pointer, as in moby_find_entity_nearby: that is
   what leaves 0xFE out of loop.c's budget for hoisting the walk's constants, as in retail. */
float bot_compute_speed_from_turn(unsigned char *a0);
