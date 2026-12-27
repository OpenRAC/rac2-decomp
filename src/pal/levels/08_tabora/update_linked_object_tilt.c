#include "common.h"
#include "pal_units.h"
#include "pvars/linked_object_tilt.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/audio.h"

extern char *g_moby_pool_start_l08;
extern float g_tilt_weight_factor __attribute__((sda)), g_tilt_over_limit_degrees __attribute__((sda)), g_tilt_range_degrees __attribute__((sda));
extern float g_tilt_restore_factor __attribute__((sda)), g_tilt_distance_divisor __attribute__((sda)), g_tilt_hero_trigger_degrees __attribute__((sda)), g_tilt_damp_factor __attribute__((sda));
extern int seesaw_is_linked_switched_on(int);
extern void moby_attach_parts(void *);

/* Seesaw beam: tilts when the hero stands on either end and rocks back toward level, playing a creak sound as it moves (PAL: 50 Hz timings). */
void UpdateLinkedObjectTilt_pal(Moby *object) {
    LinkedObjectTiltVars *state = object->pvars;
    float delta, previous, magnitude;
    float damping;
    int result;
    switch ((unsigned char)(s8)object->state) {
    case 0:
        state->previous_tilt = 0;
        if (state->first_end != -1) {
            char *part = (char *)(((unsigned int)state->first_end << 8) + (unsigned int)g_moby_pool_start_l08);
            int status = (unsigned char)part[0x20];
            if (status != 0xFE) {
                if (status != 0xFD) {
                    state->beam_end_00 = part;
                }
            }
        }
        if (state->second_end != -1) {
            char *part = (char *)(((unsigned int)state->second_end << 8) + (unsigned int)g_moby_pool_start_l08);
            int status = (unsigned char)part[0x20];
            if (status != 0xFE) {
                if (status != 0xFD) {
                    state->beam_end_04 = part;
                }
            }
        }
        state->linked_on = seesaw_is_linked_switched_on(state->moby_index);
        object->state = 1;
        break;
    case 1:
        delta = 0;
        if (g_hero.grounded_frames) {
            if (g_hero.ground_moby == state->beam_end_00) {
                float angular = FastCos(object->rot[1]);
                float distance = vec_distance_xy(g_hero.motion.pos, object->position);
                float coefficient = g_tilt_weight_factor;
                angular *= PAL_ACCEL(DEG_PER_SEC_SQ(1));
                delta = coefficient * angular * distance / g_tilt_distance_divisor;
            }
            if (g_hero.ground_moby == state->beam_end_04) {
                magnitude = FastCos(object->rot[1]);
                delta = -(g_tilt_weight_factor * PAL_ACCEL(DEG_PER_SEC_SQ(1))) * magnitude * vec_distance_xy(g_hero.motion.pos, object->position) / g_tilt_distance_divisor;
            }
        }
        if (g_hero.state.control_mode == HERO_MODE_LEDGE) {
            if (g_hero.ledge_moby == state->beam_end_00) {
                float angular = FastCos(object->rot[1]);
                float distance = vec_distance_xy(g_hero.motion.pos, object->position);
                float coefficient = g_tilt_weight_factor;
                angular *= PAL_ACCEL(DEG_PER_SEC_SQ(1));
                delta = coefficient * angular * distance / g_tilt_distance_divisor;
            }
            if (g_hero.ledge_moby == state->beam_end_04) {
                magnitude = FastCos(object->rot[1]);
                delta = -(g_tilt_weight_factor * PAL_ACCEL(DEG_PER_SEC_SQ(1))) * magnitude * vec_distance_xy(g_hero.motion.pos, object->position) / g_tilt_distance_divisor;
            }
        }
        if (object->rot[1] > g_tilt_over_limit_degrees * DEG(1))
            {
            float offset = object->rot[1] - g_tilt_over_limit_degrees * DEG(1);
            float range = g_tilt_range_degrees * DEG(1);
            offset /= range;
            delta -= g_tilt_restore_factor * (offset * PAL_ACCEL(DEG_PER_SEC_SQ(1)));
        }
        else if (object->rot[1] < -g_tilt_over_limit_degrees * DEG(1))
            {
            float offset = g_tilt_over_limit_degrees * DEG(1) + object->rot[1];
            float range = g_tilt_range_degrees * DEG(1);
            offset /= range;
            delta -= g_tilt_restore_factor * (offset * PAL_ACCEL(DEG_PER_SEC_SQ(1)));
        }
        previous = state->previous_tilt;
        state->previous_tilt += delta;
        object->rot[1] = FastAddRotations(object->rot[1], state->previous_tilt);
        if ((math_fabs(previous) < PAL_SPEED(DEG_PER_SEC(1)) && math_fabs(state->previous_tilt) > PAL_SPEED(DEG_PER_SEC(1))) ||
            (math_fabs(previous) < 0.0017453296f && math_fabs(state->previous_tilt) > 0.0017453296f) ||
            (math_fabs(previous) < 0.0034906592f && math_fabs(state->previous_tilt) > 0.0034906592f))
            PlayMobySound(0, 0, object);
        result = seesaw_is_linked_switched_on(state->moby_index);
        if (math_fabs(object->rot[1]) > g_tilt_hero_trigger_degrees * DEG(1) && result) {
            state->previous_tilt = 0;
            object->state = 2;
        }
        damping = g_tilt_damp_factor;
        state->linked_on = result;
        state->previous_tilt *= damping;
        moby_attach_parts(object);
        break;
    case 2:
        if (!seesaw_is_linked_switched_on(state->moby_index)) object->state = 1;
        break;
    }
}
