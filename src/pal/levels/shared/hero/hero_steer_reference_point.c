#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/hero.h"
/* hero_steer_reference_point_pal, the PAL copy of hero_steer_reference_point: the same C, where rename-macro DeflectHeroOffSteepSurface becomes DeflectHeroOffSteepSurface_pal; lit 0.2f becomes 0.28800002f; rename func_00282CC0_3 becomes FastVecAdd; rename func_00282C88_5 becomes vec_clear_128; rename func_00282E20_3 becomes vec_length_xy; rename func_00282CF0_3 becomes FastVecSub; rename func_00283248_5 becomes fast_arc_tan; rename func_00282D30_4 becomes FastVecScale. */
#include "structs/pad.h"
#include "structs/hero.h"
#include "structs/vector.h"
#ifndef RAC2_T_TI_F41EB487E
#define RAC2_T_TI_F41EB487E
#endif

#ifndef RAC2_T_VEC4_F41EB487E
#define RAC2_T_VEC4_F41EB487E
#endif
#ifndef RAC2_T_RESIDENTSTATE_F41EB487E
#define RAC2_T_RESIDENTSTATE_F41EB487E
#endif

extern void ref_L00_002B9598_0(int);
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
    hero_steer_heading(0, PAL_ACCEL(0.02f), PAL_ACCEL(0.2f), 0.07330384f);
    if (g_hero.state.current == HERO_STATE_WRENCH_COMBO) {
        if (g_hero.stick_magnitude < 0.2f) g_hero.motion.move_yaw = g_hero.motion.rot[2];
        g_hero.target_speed = 0.4f;
    } else if (g_hero.state.current == HERO_STATE_WRENCH_THROW) g_hero.target_speed = 0.0f;
    desired[0] = FastCos(g_hero.motion.move_yaw) * g_hero.target_speed * PAL_SPEED(PER_SEC(5.9f));
    desired[1] = FastSin(g_hero.motion.move_yaw) * g_hero.target_speed * PAL_SPEED(PER_SEC(5.9f));
    desired[2] = 0.0f;
    qcopy_nc(original, desired);
    if (g_hero.impulse_speed > 0.0f) {
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy_nc(previous, g_hero.move_impulse);
        FastVecAdd(desired, desired, g_hero.move_impulse);
        vec_clear_128(g_hero.move_impulse);
    }
    x = -(g_hero.motion.velocity[0] * desired[0] + g_hero.motion.velocity[1] * desired[1]);
    if (x > 0.0f) {
        x /= vec_length_xy(desired);
        x /= vec_length_xy(g_hero.motion.velocity);
    }
    if (x > 1.0f) x = 1.0f;
    if (x < 0.0f) x = 0.0f;
    limit = g_hero.target_speed * 0.00098f;
    limit += x * PAL_ACCEL(PER_SEC_SQ(2));
    if (g_pad_state.no_direction) limit = PAL_ACCEL(PER_SEC_SQ(1.1f));
    if (g_hero.state.current == HERO_STATE_WRENCH_COMBO && g_hero.state_timer < 12 && g_hero.motion.full_speed < 0.060000002f)
        limit = 0.0044f;
    if (g_hero.motion.full_speed > PAL_SPEED(PER_SEC(5.9f))) limit = 0.0052000005f;
    if (g_hero.impulse_speed > 0.0f) {
        x = -FastVecDot(original, previous);
        length = FastVecLength(original);
        if (length > 0.0f) x /= length;
        length = vec_length_xy(previous);
        adjustment = (length - x) / length * 0.0012f;
        if (g_hero.stick_magnitude < 0.3f && adjustment < PAL_ACCEL(PER_SEC_SQ(3))) adjustment = PAL_ACCEL(PER_SEC_SQ(3));
        if (limit < adjustment) limit = adjustment;
    }
    FastVecSub(delta, desired, g_hero.motion.resolved_velocity_xy);
    delta[2] = 0.0f;
    if (FastVecLength(delta) > limit) vec_scale_to_length(delta, delta, limit);
    FastVecAdd(g_hero.motion.velocity, g_hero.motion.resolved_velocity_xy, delta);
    if (g_hero.ground_slope > DEG(5)) {
        angle = fast_arc_tan(g_hero.ground_normal[0], g_hero.ground_normal[1]);
        scale = g_hero.ground_slope * PAL_SPEED(0.16976526f);
        step = g_hero.ground_slope * PAL_ACCEL(0.0030062597f);
        delta[0] = FastCos(angle) * scale;
        delta[1] = FastSin(angle) * scale;
        delta[2] = 0.0f;
        FastVecSub(correction, delta, g_hero.motion.velocity);
        correction[2] = 0.0f;
        if (FastVecLength(correction) > step) vec_scale_to_length(correction, correction, step);
        FastVecAdd(g_hero.motion.velocity, g_hero.motion.velocity, correction);
    }
    qcopy_nc(delta, g_hero.motion.velocity);
    delta[2] = 0.0f;
    g_hero.run_blend = FastVecDot(delta, desired);
    t = FastVecLength(desired);
    if (t > 0.0f) g_hero.run_blend /= t * PAL_SPEED(PER_SEC(5.9f));
    ref_L00_002B9598_0(0);
    if (g_hero.ice_ground_pitch < DEG(1) && g_hero.ground_pitch > DEG(5))
        FastVecScale(g_hero.motion.velocity, g_hero.motion.velocity, FastCos(g_hero.ground_pitch));
    g_hero.ice_ground_pitch = g_hero.ground_pitch;
    if (math_fabs(g_hero.motion.pos[2] - g_hero.ground_z) < 0.15f) g_hero.motion.pos[2] = g_hero.ground_z;
}
/* The resident block the slot table lives in, and the two vector helpers. */
/* Transform the direction into resident space and return its selected angle delta. */
/* The resident id this forwards, and the helper it calls. */
/* Forward the sound index, flags and resident object pointer; return the result. */
/* Claims the first free slot of the eight 8-byte entries at resident +0x23EC: a slot whose
   leading short is clear takes the three arguments, a pending marker and its two extra
   fields, and the search stops at the first one taken. */
/* The eight 8-byte entries hero_queue_delayed_event claims at resident +0x23EC. */
/* Ticks the timer of each of the eight entries; one whose timer reports 2 is cleared and
   fires: id 0x16 calls hero_play_footstep_sound_dust with the resident byte at +0x149D, any other id
   goes to hero_play_sound with the entry's argument. */
/* The resident block, as far as hero_reset_position_and_direction touches it. */
/* Reset the hero position and direction, the resident movement state and the related level objects. */
/* queries a resident table with a stack request and blends a vector back into the resident record */
/* The resident fields hero_setup_attached_object_transform reads and writes. */

/* The level vector at +0x150 of the block hero_probe_ground_slope_ahead queries. */
/* Once per hero state, set up the object at resident +0x1220 (the special case uses a stored angle
   and the level vector at +0x150 of the block hero_probe_ground_slope_ahead queries, otherwise the unit scale
   and the parent transform) and pass the composed transform to the object at +0xF0.
   Does nothing once the byte at +0x123A is set. */
