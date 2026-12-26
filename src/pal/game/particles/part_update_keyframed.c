#include "common.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/render.h"

/* part_update_keyframed_pal, the PAL copy of part_update_keyframed: the same C, where wrap (control- becomes scale - 1.0f) (({e}) * 1.2f); rename FastVecScale becomes FastVecScale; rename FastVecAdd becomes FastVecAdd; rename IntToFloat becomes IntToFloat. */
#include "structs/hero.h"
/* Copy the xyz components and clear the fourth word. Adapted from RAC1. */

extern int coll_process_hit(float, void *, int, int, int);

extern unsigned char *g_part_tex_drifting, *g_part_tex_spark_trail_table;
extern int rand(void);
extern int color_decrease_alpha(void *, int);

/* Qwen draft (branch qwen/autonomy, c8b09022), checked by tools/check.py */
void part_kill(void *);

int FastDecTimer(short *);

extern int func_00282978_9(char *p);

extern void func_002B9180_13(char *self);


extern int func_00283CF0_6(float f);


typedef struct { unsigned int f0, f4, f8, f12, f16, f20; } T;

struct T {
    float a;
    float b;
    int c;
    int d;
    float e;
};

#ifndef RAC2_T_S16_F570CFB4B
#define RAC2_T_S16_F570CFB4B
#endif

#ifndef RAC2_T_OBJ_F7CACD225
#define RAC2_T_OBJ_F7CACD225
#endif

#ifndef RAC2_T_VEC16_F9A4B4D8B
#define RAC2_T_VEC16_F9A4B4D8B
#endif

#ifndef RAC2_T_V4_FC3CB9262
#define RAC2_T_V4_FC3CB9262
#endif

/* Advances one object: the halfword at offset 10 is capped at 12 and, when the
   sub-object's float at 0x30 is below the object's float at 0x18, the word at
   offset 4 is cleared; the packed byte in that word is then rescaled by the
   halfword, the float at offset 12 grows by 840.0f and is limited by the
   sub-object's float at 0x3C, the object's vector is moved by the sub-object's
   motion triple and the last pair of floats is written back from the angle
   kept in the sub-object. */
extern void *part_spawn_ripple(void *, float, void *, float, int);
extern float g_camera_eye_state[];
/* Adapted from RAC1 effect_particle_updates.c; measured against RAC2 retail. */
/* Adapted from RAC1 effect_particle_updates.c; measured against RAC2 retail. */
/* Updates one byte-addressed object by packing a converted short-ratio value with three bytes, applying the bound helper sequence to three stored floats, and accumulating one byte and one float. */
extern int rand(void);
extern unsigned char *g_part_tex_drifting;

void *part_spawn_ripple(void *position, float size, void *owner, float spin, int color);


/* Tests the halfword at offset 10 through a helper; on zero it stores a scaled int at offset 4 and a 210000.0f-scaled interpolation of two floats at offset 12, otherwise calls a second helper. */
/* Move a particle while tweening its size and alpha, then apply gravity. */
extern int coll_process_hit(float, void *, int, int, int);


#ifndef RAC2_T_VEC16_F5621621C
#define RAC2_T_VEC16_F5621621C
#endif

/* Updates one object: it copies its vector into a local, adds the two motion
   floats and hands the result with the motion's third float to a helper, then
   bails out through the second helper when the halfword at offset 10 is
   taken. Otherwise it packs a colour from the halfword and pushes the object
   through a vector helper with the table at g_nearby_mobys. The two words the
   first helper writes (n and f) are the retail's scratch out-parameters: it
   never reads them back. The words at offsets 0x20 and 0x34 are 32-bit in the
   object and the helpers take them as pointers, so they are cast on the way
   out. */

/* A drifting spark: moves by its velocity, spins, slows its fall and fades over its last
   64 frames; it frees itself when the count runs out. */
/* rac1-decomp src/overlays/shared/alpha_fade_particle_updates.c: func_002C2FD8 */
/* spawns particle type 0x3B from a position, colour index and flags */

/* Creates a particle at POS moving by VEL; in mode 1 it also keeps its offset from the
   resident view origin. */
/* advances three floats of a sub-object by a resident offset triple, calls a three-pointer update, subtracts the offsets back out, rejects the result when any coordinate leaves the 2.0..1021.0 band, and otherwise rescales a 24-bit handle by the ratio of two helper lookups over a signed halfword index */
/* Advances a spark, stops it on collision, and decays its RGBA channels. */
/* Updates an attached spark and emits children; mode 1 orbits its owner.
 * The interleaved prototype preserves each EE argument register bank. */
/* Follows a selected attachment, randomizes its rotation, and fades by lifetime. */

/* decrements a signed short counter and, at zero, rotates a 24-bit identifier beside it and reloads the counter; calls a helper when the identifier's top byte is clear */
/* Pulls toward a target, blends colour by distance, then advances through
 * three timed movement/fade phases. */
extern int func_00283CF0_6(float f);
extern int func_00282978_9(char *p);
extern void func_002B9180_13(char *self);

/* The particle update: the quad at 0x20 is copied to the stack, the value of
   the helper at 0xA is divided by the copy's fourth float, the two scaled
   results are packed into the word at 4 and the byte at 8. */
/* Adapted from RAC1 effect_particle_updates.c; measured against RAC2 retail. */

/* If a probe call on a sub-object returns zero, folds a byte counter into the top byte of a packed word, rebuilds a 16-byte vector from two sub-records for a helper, then clamps a running float against a limit and accumulates two sub-record fields into the object. */
typedef struct {
    int *colors;
    short *sizes;
    short *times;
    short last_index;
    short reserved0E;
    short lifetime;
    short reserved12;
    float scale;
} ParticleKeyframes;

/* Keyframed particle: moves with drag, then blends its colour and size between the keyframes
   by elapsed time. (PAL: 1.2f scaled drag) */
void part_update_keyframed_pal(char *self)
{
    char *motion = self + 0x20;
    ParticleKeyframes *keyframes = *(ParticleKeyframes **)(motion + 0x10);
    short elapsed;
    float duration, factor;
    FastVecScale(motion, motion, (((keyframes->scale - 1.0f)) * 1.2f) + 1.0f);
    FastVecAdd(self + 0x10, self + 0x10, motion);
    *(unsigned char *)(self + 8) += *(unsigned char *)(motion + 0x18);
    elapsed = keyframes->lifetime - *(short *)(self + 0xA);
    if (keyframes->times[*(short *)(motion + 0x14) + 1] < elapsed &&
        *(short *)(motion + 0x14) < keyframes->last_index)
        ++*(short *)(motion + 0x14);
    duration = IntToFloat(keyframes->times[*(short *)(motion + 0x14) + 1] -
        keyframes->times[*(short *)(motion + 0x14)]);
    factor = (float)(elapsed -
        keyframes->times[*(short *)(motion + 0x14)]) / duration;
    *(int *)(self + 4) = color_tween(
        keyframes->colors[*(short *)(motion + 0x14)],
        keyframes->colors[*(short *)(motion + 0x14) + 1], factor);
    *(float *)(self + 0xC) =
        ((float)keyframes->sizes[*(short *)(motion + 0x14)] +
         factor * (float)(keyframes->sizes[*(short *)(motion + 0x14) + 1] - keyframes->sizes[*(short *)(motion + 0x14)])) * 1000.0f;
    if (FastDecTimer((short *)(self + 0xA)))
        part_kill(self);
}

/* Follows a sound emitter's moby: fades its volume byte (the top byte of +4) up by 4
   toward the target while the moby is visible and active, else down by 4 to zero,
   then places the emitter at the moby (or at its joint, pulled 0.4 of the way toward
   the camera). A dead or dying moby (state 0xFE/0xFD) or none lets the emitter finish
   and frees it. */
extern float g_camera_eye_state[];
extern int color_decrease_alpha(void *, int);

/* Follows the particle's target (or one of its joints): the alpha fades towards the limit
   while the target is shown and out otherwise; a missing or dying target fades the particle
   out and frees it. The second read of the colour word is the retail copy kept by GCSE. */
/* Delay movement and the size/alpha tween until the secondary timer fires. */
