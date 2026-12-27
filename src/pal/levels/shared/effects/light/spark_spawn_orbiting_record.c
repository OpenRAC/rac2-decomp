#include "common.h"
#include "units.h"
#include "structs/point_light.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "structs/camera.h"
#include "globals/orbit_spark_entry.h"

/* spark_spawn_orbiting_record_pal, the PAL copy of spark_spawn_orbiting_record: the same C. */
#include "pvars/moving_effect.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/orbit_spark.h"
#include "structs/particle.h"

extern void part_spawn_spark_burst_2_l00(float *, float *, int, int);
extern void spark_spawn_orbit(char *, char *);

/* The 128-bit unit four of these bodies copy whole. */
/* Measured partial layouts; original type and game roles are unknown. */

/* Measured partial layouts; original type and game roles are unknown. */
/* Pass the owner and its pointer at offset 0x68 to the explicitly bound helper; original game role is unknown. */
/* Calls the measured no-argument callee. */
/* Implemented in update_moving_effect_state.c. */

/* Integrates motion, reflects a collision, updates the light and emits trail slots. */
/* Opens the block, lays seven oriented sprites over it from two helper draws and the shared
   colour word, then runs the two slot-table passes and closes the block. */
extern int g_spark_slot_records[];

/* Claims the first free one of the thirty 0xA0-byte records at g_spark_slot_records for self:
   counts it in self's data, copies self's position, draws three triples from the ranges
   below, stores count, target and the timer, and starts it at target (offset through
   moby_forward_position_call when moby_get_target_info finds target's info). */
void spark_spawn_orbiting_record_pal(Moby *self, Moby *target, int count)
{
    char *pool = (char *)g_spark_slot_records;
    char *position = self->position;
    char *target_position = target->position;
    MovingEffectVars *data = self->pvars;
    OrbitSpark *p;
    TargetInfo *info;
    float v[4];
    int i;
    for (i = 0; i < 30; i++) {
        p = (OrbitSpark *)(pool + i * 0xA0);
        if (p->owner == 0) {
            float max_angle, min_angle;
            float max_scale, min_scale;
            float max_dist, min_dist;
            p->owner = self;
            data->delay++;
            qcopy(p->start, position);
            min_angle = -PI;
            max_angle = PI;
            min_scale = 0.001f;
            max_scale = 0.005f;
            min_dist = 3.25f;
            max_dist = 4.75f;
            p->angle_a[0] = math_random_float_range(min_angle, max_angle);
            p->angle_a[1] = math_random_float_range(min_angle, max_angle);
            p->angle_a[2] = math_random_float_range(min_angle, max_angle);
            p->angle_b[0] = math_random_float_range(min_angle, max_angle);
            p->angle_b[1] = math_random_float_range(min_angle, max_angle);
            p->angle_b[2] = math_random_float_range(min_angle, max_angle);
            p->turn_a[0] = math_random_signed_float_range(min_scale, max_scale);
            p->turn_a[1] = math_random_signed_float_range(min_scale, max_scale);
            p->turn_a[2] = math_random_signed_float_range(min_scale, max_scale);
            p->turn_b[0] = math_random_signed_float_range(min_scale, max_scale);
            p->turn_b[1] = math_random_signed_float_range(min_scale, max_scale);
            p->turn_b[2] = math_random_signed_float_range(min_scale, max_scale);
            p->radius_a[0] = math_random_float_range(min_dist, max_dist);
            p->radius_a[1] = math_random_float_range(min_dist, max_dist);
            p->radius_a[2] = math_random_float_range(min_dist, max_dist);
            p->radius_b[0] = math_random_float_range(min_dist, max_dist);
            p->radius_b[1] = math_random_float_range(min_dist, max_dist);
            p->radius_b[2] = math_random_float_range(min_dist, max_dist);
            vec_clear_128(p);
            vec_clear_128(p->start_wobble);
            p->time_left = count;
            p->flight_time = count;
            p->target = target;
            p->has_arrived = 0;
            p->linger = 17;
            info = moby_get_target_info(target);
            if (info) {
                moby_forward_position_call(target, v, 1);
                FastVecScale(v, v, info->aim_height);
                FastVecAdd(p->end, v, target->position);
            } else {
                qcopy(p->end, target_position);
            }
            break;
        }
    }
}

/* resets a state record: zero words, plus/minus one float flags and two 64-bit fields in the retail store order */
/* Derives a 16-byte element at index-1 from its index-2 and index-3 neighbours through two bound helpers; original game role is unknown. */
/* Implemented in gfx_draw_two_color_ribbon.c. */

/* Claims the first free record of the sixteen 0xB0-byte records at g_orbit_spark_records, keeps the
   owner's pointer in it and fills the drawn values. The base and the output pointer are kept
   in their own variables, and the two owner words are stored in the order 0x9C, 0x98, so that
   cc1 keeps the table base and the output pointer in registers and fills the delay slots the
   way retail does. */
void spark_spawn_orbit(char *owner, char *arg1);

/* Near miss: nonmatching/levels/func_L00_003BCDC0.c - every instruction present but the
   loop test is `sltu` here against retail's `slt`, and the base is derived from the end
   pointer instead of being materialised on its own. */

/* Emits count pairs of sparks at position, moving along direction turned by a random rotation;
   position is jittered a little before each pair. Both arms of the random-bit test are the same
   code: retail keeps the test, so it stays. */
void part_spawn_spark_burst_2_l00(float *position, float *direction, int count, int color);

/* Normalises and combines two temporary vectors from a state block, dispatches on the combined result and conditionally scales the output vector. */
/* Read the word at offset 0x 18 through the pointer stored at owner offset 0x 68. */
/* The four floats are declared before the two other arguments, which sets the order this caller
   evaluates them in (the registers are the same either way). */

/* Copies the caller's 16-byte block into a stack scratch area, runs the three-argument starter on
   it, then fills the scratch area's upper half from the state block's 0xB4 float and the pair
   helper before folding the starter's result against the state's own reading of that float. One
   `char scratch[0x50]` gives retail's frame. The 16-byte clear is retail's `sq $zero,0($sp)`:
   with the scheduling barrier of zero_ti_store_barrier.py it takes retail's place, and so does
   the prologue's save order. */
/* shared native body of family a04928c6 */
/* Twenty rounds of four bound helpers on three 16-byte scratch vectors, the first of which
   starts as the second argument's record; each round ends with the eleven-argument emitter. */
/* Two-state gate on the record's byte 0x20 (the same body as turn_record_update_l09, which
   the level 09 file already carries). In state 0, as long as the live word the sub-object
   opens with is not -1, the record is stamped 0xFF, the shared eight-argument starter is
   run on the sub-object's track block and the record flips to state 1. In state 1 the
   sub-object's first float is scaled by 2*pi/21600 (a per-frame 1/100 s turn rate) and
   folded into the record's own angle before its track block is stepped again. */
/* When the context flag at offset 0x24 is nonzero, pass scale 1.0, the context, its vector at offset 0x10 and mode zero to the bound helper; original game role is unknown. */
/* The 0x68 context block starts with two words and a halfword that this body clears. */
/* Runs 20 local iterations; the first two calls each pass integer 2 to the same bound target; on each non-null final result, stores a short at +10, an int at +36, and bytes at +42 and +43. */
/* Implemented in L00_003C58E8.c. */

/* one float gate followed by five integer gates; every failing gate */
