#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "structs/camera.h"
#include "structs/flight_motion.h"

/* gorn_part_spawn_smoke_pal, the PAL copy of gorn_part_spawn_smoke: the same C, where rename SpawnSpinningSparkParticle becomes SpawnSpinningSparkParticle_pal; scale (math_random_int_range(1, 10)); scale math_random_int_range(40, 70). */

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

extern CameraSystem g_camera_l15;
extern unsigned char *g_spinning_particle_bytes_l15;
extern unsigned char *SpawnSpinningSparkParticle_pal(float, float, float, float,
                                   void *, int, void *, int, int);

/* Spawns a puff of smoke particle at a joint of the Gorn ship, thrown away from the hero. (PAL: 50 Hz lifetimes) */
void gorn_part_spawn_smoke_pal(Moby *object, int joint, int unused, float radius) {
    float initial[4], point[4], velocity[4];
    float heading, speed, tilt, yaw;
    Particle *particle;
    unsigned char *data;

    moby_transform_joint_to_world(object, joint, initial);
    heading = fast_arc_tan(g_camera_l15.pos[0] - object->position[0],
                            g_camera_l15.pos[1] - object->position[1]);
    point[0] = initial[0] + math_random_signed_float_range(0, radius);
    point[1] = initial[1] + math_random_signed_float_range(0, radius);
    point[2] = initial[2] + math_random_signed_float_range(0, radius);
    speed = math_random_float_range(radius * PAL_SPEED(PER_SEC_SQ(30)),
                          radius * PAL_SPEED(PER_SEC(1)));
    tilt = math_random_signed_float_range(0, DEG(80));
    yaw = FastAddRotations(heading, math_random_signed_float_range(0, DEG(90)));
    vec_build_spherical_offset(velocity, speed, yaw, tilt);
    particle = SpawnSpinningSparkParticle_pal(0, 1.0f, 1.01f, radius * 210000.0f,
                            point, -1, velocity, 0x307F7F7F, 0);
    if (particle != 0) {
        particle->blend = 0x48;
        particle->timer = PAL_FRAMES(math_random_int_range(40, 70));
        particle->draw_range = FloatToInt(4.0f) + 0x60;
        data = particle->data;
        *(float *)(data + 0x1C) = IntToFloat(((int)((math_random_int_range(1, 10))) * 5 + 2) / 6);
        *(int *)(data + 4) = 3;
        data[0xA] = 0x7F;
        data[0xB] = (*(unsigned char *)(&particle->timer));
        particle->texture = *g_spinning_particle_bytes_l15;
    }
}

void gorn_ship_init(char *object);

/* The mover's own state decides whether the shot happens: the level's record
   must exist and be ready, and the mover's own counter must be idle.  The two
   shots take the slots after the counter, and the counter wraps at three. */
/* Advance through the path points, pausing when an odd encoded action supplies
   a duration in seconds. The path has a 16-byte header and 16-byte points. */
void gorn_path_mover_init(char *a0);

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
   (one shared variable swaps two callee-saved registers).  Measured: a0 + 0xC0 and a0 + 0xF0
   formed in locals ahead of the second walk make loop.c hoist the two class constants out of it
   (two more saved registers); written at their use after the walk, as below, they stay in the
   loop.  The sign test is a store followed by a conditional store, which gives retail's
   `bc1f` with the first store in its slot and lets the constant 1 be shared by both stores. */
