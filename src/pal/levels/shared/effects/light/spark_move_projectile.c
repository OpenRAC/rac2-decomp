#include "common.h"
#include "structs/camera_view.h"
#include "structs/point_light.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/ui.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/audio.h"
/* spark_move_projectile_pal, the PAL copy of spark_move_projectile: the same C, where rename part_l00_spawn_spark_burst_2 becomes part_l00_spawn_spark_burst_2_pal; scale (char *)math_random_int_range(8, 20); rename FastVecScale becomes FastVecScale; rename vec_scale_to_length becomes vec_scale_to_length; rename FastVecSub becomes FastVecSub; rename math_random_float_range becomes math_random_float_range; rename math_random_int_range becomes math_random_int_range. */
#include "pvars/moving_effect.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern char *g_hit_l00_result;
extern char g_collision_position[];
extern PointLight g_light_table[];
extern void part_l00_spawn_spark_burst_2_pal(float *, float *, int, int);
extern void spark_spawn_orbit(char *, char *);


extern CameraShake g_camera_l00_state;

/* The 128-bit unit four of these bodies copy whole. */
/* Measured partial layouts; original type and game roles are unknown. */
#ifndef RAC2_T_VEC16_FC936841D
#define RAC2_T_VEC16_FC936841D
#endif

/* Measured partial layouts; original type and game roles are unknown. */


/* Pass the owner and its pointer at offset 0x68 to the explicitly bound helper; original game role is unknown. */
/* Calls the measured no-argument callee. */
/* Implemented in update_moving_effect_state.c. */

/* Integrates motion, reflects a collision, updates the light and emits trail slots. */
char *spark_move_projectile_pal(Moby *self)
{
    float saved[4] __attribute__((aligned(16)));
    float normal[4] __attribute__((aligned(16)));
    float projection[4] __attribute__((aligned(16)));
    float remainder[4] __attribute__((aligned(16)));
    MovingEffectVars *ctx = self->pvars;
    char *hit = 0;
    Moby *collided;
    PointLight *light;
    int light_index;
    float amount;
    self->rot[0] = FastAddRotations(self->rot[0], 0.062831864f);
    self->rot[1] = fast_subtract_rotations(self->rot[1], 0.015707966f);
    *(int *)&self->rot[3] = 0;
    euler_rotation_basis(self->rot_rows, self->rot);
    qcopy(saved, self->position);
    FastVecAdd(self->position, ctx, self->position);
    part_steer_effect_direction(ctx->effect_slot, ctx, 0);
    vec_transform_or_copy(self->position, self->position);
    shop_trigger_current_state_effect(ctx, ctx);
    if (FastVecLength(ctx) != 0.0f && FastVecLength(ctx->velocity) != 0.0f)
        mat_build_rotation_toward_vector(ctx, ctx, ctx->velocity, 0, 0.075f);
    if (coll_test_point(self->position, 0, self, ctx->radius)) {
        collided = g_hit_l00_result;
        if (collided && collided != g_hero.moby && collided->oclass != 0x5CA)
            hit = (collided->flags & MOBY_IS_TARGET) ? collided : 0;
        qcopy(self->position, g_collision_position);
        FastVecScale((char *)normal, g_collision_position + 0x10, 0.0009765625f);
        vec_scale_to_length(normal, normal, 1.0f);
        reflect_vector(ctx, ctx, normal);
        amount = FastVecDot(ctx, normal);
        FastVecScale((char *)projection, (char *)normal, amount);
        FastVecSub(remainder, (float *)ctx, (char *)projection);
        FastVecScale(ctx, (char *)projection, 0.85f);
        FastVecAdd(ctx, remainder, ctx);
        FastVecScale(ctx->velocity, ctx->velocity, 0.95f);
        part_l00_spawn_spark_burst_2_pal(g_collision_position - 0x10, normal, 6, 0x72FF);
        part_l00_spawn_spark_burst_2_pal(g_collision_position - 0x10, normal, 6, 0xFF0000);
        PlayMobySound(1, 0, self);
    }
    light_index = ctx->light_index;
    if (light_index != -1) {
        light = g_light_table + light_index;
        qcopy(light->position, self->position);
        light->position[3] = 4.0f;
        light->red = 0.25f;
        light->green = 0.14f;
        light->blue = 1.0f;
        light->pad_0C = 0;
        amount = math_random_float_range(-0.1f, 0.1f);
        light->red += amount;
        light->green += amount;
        light->blue += amount;
    }
    if (self->position[0] < 2.0f || self->position[0] > 1021.0f ||
        self->position[1] < 2.0f || self->position[1] > 1021.0f ||
        self->position[2] < 2.0f || self->position[2] > 1021.0f) {
        qcopy(self->position, saved);
        self->state = 3;
    }
    if (ctx->trail_count < 8)
        spark_spawn_orbit(self, (((int)((char *)math_random_int_range(8, 20)) * 5 + 2) / 6));
    return hit;
}

/* Opens the block, lays seven oriented sprites over it from two helper draws and the shared
   colour word, then runs the two slot-table passes and closes the block. */
/* Claims the first free one of the thirty 0xA0-byte records at g_spark_slot_records for self:
   counts it in self's data, copies self's position, draws three triples from the ranges
   below, stores count, target and the timer, and starts it at target (offset through
   moby_forward_position_call when moby_get_target_info finds target's info). */
/* resets a state record: zero words, plus/minus one float flags and two 64-bit fields in the retail store order */
/* Derives a 16-byte element at index-1 from its index-2 and index-3 neighbours through two bound helpers; original game role is unknown. */
/* Implemented in gfx_draw_two_color_ribbon.c. */

/* Measured partial layout of one 0xB0-byte record of the table at g_orbit_spark_records. */
typedef struct Slot {
    unsigned char prefix_00[0x50];
    float f_50;
    float f_54;
    float f_58;
    float f_5C;
    float f_60;
    float f_64;
    float f_68;
    float f_6C;
    float f_70;
    float f_74;
    float f_78;
    float f_7C;
    float f_80;
    float f_84;
    float f_88;
    float f_8C;
    float f_90;
    float f_94;
    void *w_98;
    void *w_9C;
    void *owner_A0;
    unsigned char tail_A4[0xC];
} Slot;

extern Slot g_orbit_spark_records[];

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
void part_l00_spawn_spark_burst_2_pal(float *position, float *direction, int count, int color);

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
/* Two-state gate on the record's byte 0x20 (the same body as turn_record_update, which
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
