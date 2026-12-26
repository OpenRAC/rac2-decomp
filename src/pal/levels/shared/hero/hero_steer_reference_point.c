#include "names.h"
/* func_PAL_L00_002B9508, the PAL copy of func_L00_002B9598: the same C, where rename-macro func_L00_002B4458 becomes func_PAL_L00_002B4380; lit 0.2f becomes 0.28800002f; rename func_00282CC0_3 becomes func_00282CC0; rename func_00282C88_5 becomes func_00282C88; rename func_00282E20_3 becomes func_00282E20; rename func_00282CF0_3 becomes func_00282CF0; rename func_00283248_5 becomes func_00283248; rename func_00282D30_4 becomes func_00282D30. */
#include "common.h"
#include "structs/hero.h"

#ifndef RAC2_T_TI_F41EB487E
#define RAC2_T_TI_F41EB487E
typedef int Quadword __attribute__((mode(TI)));
#endif

extern void FastVecScale(void *a, void *b, float value);

extern void FastVecSub(void *a, void *b, void *c);

extern void FastVecAdd(void *a, void *b, void *c);

#ifndef RAC2_T_VEC4_F41EB487E
#define RAC2_T_VEC4_F41EB487E
#endif

#ifndef RAC2_T_RESIDENTSTATE_F41EB487E
#define RAC2_T_RESIDENTSTATE_F41EB487E
#endif


extern void vec_clear_128(void *a);

extern float fast_arc_tan(float a, float b);

extern float vec_length_xy(void *p);

typedef struct {
    u8 pad0[0x88];
    float f88;
    u8 pad8c[0xc];
    float f98;
    u8 pad9c[0x54];
    float vf0[4];
    u8 pad100[0x40];
    float v140[4];
    u8 pad150[0x20];
    float f170;
    u8 pad174[0x2c];
    float f1a0;
    u8 pad1a4[0xc];
    float f1b0;
    u8 pad1b4[0x4];
    int f1b8;
    u8 pad1bc[0xe4];
    float v2a0[4];
    u8 pad2b0[0x68];
    float f318;
    u8 pad31c[0x4];
    float f320;
    float f324;
    u8 pad328[0xd8];
    float f400;
    float f404;
    u8 pad408[0x658];
    float va60[4];
    float fa70;
    u8 pada74[0x1820];
    int f2294;
    u8 pad2298[0x220];
    float f24b8;
} State9598;
extern void hero_resolve_stick_direction(int, float);
extern void hero_steer_heading(int, float, float, float);
extern void hero_build_move_impulse(float, float);
extern void ref_L00_002B9598_0(int);
extern float FastCos(float);
extern float FastSin(float);
extern float FastVecDot(void *, void *);
extern float FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, float);
extern float math_fabs(float);
extern int g_hero_state_flags;

/* initialises three 16-byte records, folds a resident 32-byte quad into the first of them, then for the stored mode 2 runs a four-argument fallback and for mode 1 with a short or low field re-copies the resident quad; finally scales and copies the two remaining records through three more calls */
/* reads a scalar through DATA0 and, when it exceeds 0.001f, re-normalises the vector at DATA0 (and DATA0-112) from the elapsed float, clamping the amount at zero; otherwise it runs the plain refresh entry point. */
void hero_steer_reference_point_pal(void)
{
    float desired[4] __attribute__((aligned(16)));
    float original[4] __attribute__((aligned(16)));
    float previous[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float correction[4] __attribute__((aligned(16)));
    float x, limit, t, angle, scale, step, length, adjustment;
    hero_resolve_stick_direction(0, 1.0f);
    hero_steer_heading(0, 0.028800001f, 0.28800002f, 0.07330384f);
    if (g_hero.state.current == HERO_STATE_WRENCH_COMBO) {
        if (g_hero.stick_magnitude < 0.2f) g_hero.motion.move_yaw = g_hero.motion.rot[2];
        g_hero.target_speed = 0.4f;
    } else if (g_hero.state.current == HERO_STATE_WRENCH_THROW) g_hero.target_speed = 0.0f;
    desired[0] = FastCos(g_hero.motion.move_yaw) * g_hero.target_speed * 0.11800001f;
    desired[1] = FastSin(g_hero.motion.move_yaw) * g_hero.target_speed * 0.11800001f;
    desired[2] = 0.0f;
    qcopy_nc(original, desired);
    if (g_hero.impulse_speed > 0.0f) {
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy_nc(previous, (g_hero.move_impulse));
        FastVecAdd(desired, desired, (g_hero.move_impulse));
        vec_clear_128((g_hero.move_impulse));
    }
    x = -(g_hero.motion.velocity[0] * desired[0] + g_hero.motion.velocity[1] * desired[1]);
    if (x > 0.0f) {
        x /= vec_length_xy(desired);
        x /= vec_length_xy((g_hero.motion.velocity));
    }
    if (x > 1.0f) x = 1.0f;
    if (x < 0.0f) x = 0.0f;
    limit = g_hero.target_speed * 0.00098f;
    limit += x * 0.00080000004f;
    if (g_hero_state_flags) limit = 0.00044000003f;
    if (g_hero.state.current == HERO_STATE_WRENCH_COMBO && g_hero.state_timer < 12 && g_hero.motion.full_speed < 0.060000002f)
        limit = 0.0044f;
    if (g_hero.motion.full_speed > 0.11800001f) limit = 0.0052000005f;
    if (g_hero.impulse_speed > 0.0f) {
        x = -FastVecDot(original, previous);
        length = FastVecLength(original);
        if (length > 0.0f) x /= length;
        length = vec_length_xy(previous);
        adjustment = (length - x) / length * 0.0012f;
        if (g_hero.stick_magnitude < 0.3f && adjustment < 0.0012f) adjustment = 0.0012f;
        if (limit < adjustment) limit = adjustment;
    }
    FastVecSub(delta, desired, (g_hero.motion.resolved_velocity_xy));
    delta[2] = 0.0f;
    if (FastVecLength(delta) > limit) vec_scale_to_length(delta, delta, limit);
    FastVecAdd((g_hero.motion.velocity), (g_hero.motion.resolved_velocity_xy), delta);
    if (g_hero.ground_slope > 0.087266475f) {
        angle = fast_arc_tan(g_hero.ground_normal[0], g_hero.ground_normal[1]);
        scale = g_hero.ground_slope * 0.20371832f;
        step = g_hero.ground_slope * 0.004329014f;
        delta[0] = FastCos(angle) * scale;
        delta[1] = FastSin(angle) * scale;
        delta[2] = 0.0f;
        FastVecSub(correction, delta, (g_hero.motion.velocity));
        correction[2] = 0.0f;
        if (FastVecLength(correction) > step) vec_scale_to_length(correction, correction, step);
        FastVecAdd((g_hero.motion.velocity), (g_hero.motion.velocity), correction);
    }
    qcopy_nc(delta, (g_hero.motion.velocity));
    delta[2] = 0.0f;
    ((State9598 *)&g_hero)->f400 = FastVecDot(delta, desired);
    t = FastVecLength(desired);
    if (t > 0.0f) *(float *)((char *)&g_hero + 0x400) /= t * 0.11800001f;
    ref_L00_002B9598_0(0);
    if (g_hero.ice_ground_pitch < 0.017453294f && g_hero.ground_pitch > 0.087266475f)
        FastVecScale((g_hero.motion.velocity), (g_hero.motion.velocity), FastCos(g_hero.ground_pitch));
    g_hero.ice_ground_pitch = g_hero.ground_pitch;
    if (math_fabs(g_hero.motion.pos[2] - g_hero.ground_z) < 0.15f) g_hero.motion.pos[2] = g_hero.ground_z;
}

/* The resident block the slot table lives in, and the two vector helpers. */
extern float fast_arc_tan(float a, float b);

/* Transform the direction into resident space and return its selected angle delta. */
/* The resident id this forwards, and the helper it calls. */
/* Forward the sound index, flags and resident object pointer; return the result. */
/* Claims the first free slot of the eight 8-byte entries at resident +0x23EC: a slot whose
   leading short is clear takes the three arguments, a pending marker and its two extra
   fields, and the search stops at the first one taken. */
/* The eight 8-byte entries func_L00_002B9C58 claims at resident +0x23EC. */
/* Ticks the timer of each of the eight entries; one whose timer reports 2 is cleared and
   fires: id 0x16 calls func_L00_002A61C8 with the resident byte at +0x149D, any other id
   goes to func_L00_002B9B88 with the entry's argument. */
/* The resident block, as far as func_L00_002B9D60 touches it. */
/* Reset the hero position and direction, the resident movement state and the related level objects. */
/* queries a resident table with a stack request and blends a vector back into the resident record */
/* The resident fields func_L00_002BA508 reads and writes. */


/* The level vector at +0x150 of the block func_L00_002BA410 queries. */
extern void vec_clear_128(void *m);
/* Once per hero state, set up the object at resident +0x1220 (the special case uses a stored angle
   and the level vector at +0x150 of the block func_L00_002BA410 queries, otherwise the unit scale
   and the parent transform) and pass the composed transform to the object at +0xF0.
   Does nothing once the byte at +0x123A is set. */
