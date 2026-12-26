#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "structs/camera.h"
/* gorn_ship_fire_double_shot_pal, the PAL copy of gorn_path_mover_fire_shots: the same C, where scale math_random_int_range(0x14, 0x3C). */
#include "pvars/gorn_ship.h"
#include "structs/moby.h"
#include "structs/flight_motion.h"

/* Measured prefixes with integer/float views of the same game records. */
extern void gorn_path_mover_init(char *);
/* ---- shared declarations ---- */

/* Sets the level's four effect blocks up: the screen context first, then, when
   the level's own record says the object is idle, the four blocks of the
   effect data, each with its own size and colour. */
extern void gorn_ship_init(char *);
extern void gorn_ship_spawn_damage_effects(void *);
extern s32 g_gorn_ship_damage_joints[] SDATA(g_gorn_ship_damage_joints);
extern s32 g_gorn_ship_part_joints[] SDATA(g_gorn_ship_part_joints);
/* The particle helper has a different catalogue body in PAL. */
void gorn_ship_spawn_damage_effects(void *object);

extern CameraSystem g_camera_l15_state;

void gorn_ship_init(char *object);

extern void SpawnSpaceProjectile(void *, int, int, float, int, float, float, float,
                              int, int, int);

/* The mover's own state decides whether the shot happens: the level's record
   must exist and be ready, and the mover's own counter must be idle.  The two
   shots take the slots after the counter, and the counter wraps at three. */
void gorn_ship_fire_double_shot_pal(char *object) {
    Moby *moby = object;
    GornShipVars *vars;
    FlightMotion *motion;
    int burst_index;

    vars = moby->pvars;
    motion = moby_get_motion_data(object);
    if (motion == 0) {
        return;
    }
    if (motion->target == 0) {
        return;
    }
    if (vars->fire_delay != 0) {
        return;
    }
    PlayMobySound(2, 0, moby);
    SpawnSpaceProjectile(moby, 0x600000CF, 1, 1.0f, 0, 2.0f, 1.5f, 1.5f, 0x1E,
                     vars->shot_index * 2 + 4, 0);
    SpawnSpaceProjectile(moby, 0x600000CF, 1, 1.0f, 0, 2.0f, 1.5f, 1.5f, 0x1E,
                     vars->shot_index * 2 + 5, 0);
    vars->fire_delay = PAL_FRAMES(math_random_int_range(0x14, 0x3C));
    burst_index = vars->shot_index + 1;
    vars->shot_index = burst_index;
    if (burst_index >= 3) {
        vars->shot_index = 0;
    }
}

/* Advance through the path points, pausing when an odd encoded action supplies
   a duration in seconds. The path has a 16-byte header and 16-byte points. */
void gorn_path_mover_init(char *object);

/* The level's id lists: the number of groups, the table of the groups' lists (a pointer, read
   through $gp in a branch delay slot and as a bare lui/lw elsewhere: `sda` arrays of unknown size
   give that), the base of the 64-byte records of the first walk, the base of the 32-byte records
   of the second, and the table that maps a record's byte at +0x1D to a class. */

/* State 0 looks for the group of the level's id lists that holds the 64-byte record closest to
   the object (first walk, distances below 9999.0; the group index goes to the state's first word
   and the function ends when there is none), sets the object's aim from two random values
   (math_random_float_range, math_random_angle) and the record list at state + 0x40, removes the object when the
   state's byte at +0x8A is zero, and otherwise walks the chosen group's 32-byte records
   (second walk): records of class 0xD34 and 0xD33 get their id written into the record list with
   the payload at state + 0x680 and state + 0x6A0 (level_set_record_payload_by_key).  It then picks two random
   angular speeds (the second gets the sign opposite to the first) and goes to state 1, which
   keeps aiming and turns the two angles at +0x688 and +0x6A8.  Both walks keep the second
   `p != 0` guard before the `p[-1]` read and the second walk has a pointer variable of its own
   (one shared variable swaps two callee-saved registers).  Measured: object + 0xC0 and object + 0xF0
   formed in locals ahead of the second walk make loop.c hoist the two class constants out of it
   (two more saved registers); written at their use after the walk, as below, they stay in the
   loop.  The sign test is a store followed by a conditional store, which gives retail's
   `bc1f` with the first store in its slot and lets the constant 1 be shared by both stores. */
