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
void UpdateLinkedObjectTilt_pal(Moby *moby) {
    LinkedObjectTiltVars *vars = moby->pvars;
    float tiltAccel, previousTilt, tiltScale;
    float dampFactor;
    int linkedOn;
    switch ((unsigned char)(s8)moby->state) {
    case 0:
        vars->previous_tilt = 0;
        if (vars->first_end != -1) {
            char *beamEnd = (char *)(((unsigned int)vars->first_end << 8) + (unsigned int)g_moby_pool_start_l08);
            int partState = (unsigned char)beamEnd[0x20];
            if (partState != 0xFE) {
                if (partState != 0xFD) {
                    vars->beam_end_00 = beamEnd;
                }
            }
        }
        if (vars->second_end != -1) {
            char *beamEnd = (char *)(((unsigned int)vars->second_end << 8) + (unsigned int)g_moby_pool_start_l08);
            int partState = (unsigned char)beamEnd[0x20];
            if (partState != 0xFE) {
                if (partState != 0xFD) {
                    vars->beam_end_04 = beamEnd;
                }
            }
        }
        vars->linked_on = seesaw_is_linked_switched_on(vars->moby_index);
        moby->state = 1;
        break;
    case 1:
        tiltAccel = 0;
        if (g_hero.grounded_frames) {
            if (g_hero.ground_moby == vars->beam_end_00) {
                float tiltRate = FastCos(moby->rot[1]);
                float heroDistance = vec_distance_xy(g_hero.motion.pos, moby->position);
                float weightFactor = g_tilt_weight_factor;
                tiltRate *= PAL_ACCEL(DEG_PER_SEC_SQ(1));
                tiltAccel = weightFactor * tiltRate * heroDistance / g_tilt_distance_divisor;
            }
            if (g_hero.ground_moby == vars->beam_end_04) {
                tiltScale = FastCos(moby->rot[1]);
                tiltAccel = -(g_tilt_weight_factor * PAL_ACCEL(DEG_PER_SEC_SQ(1))) * tiltScale * vec_distance_xy(g_hero.motion.pos, moby->position) / g_tilt_distance_divisor;
            }
        }
        if (g_hero.state.control_mode == HERO_MODE_LEDGE) {
            if (g_hero.ledge_moby == vars->beam_end_00) {
                float tiltRate = FastCos(moby->rot[1]);
                float heroDistance = vec_distance_xy(g_hero.motion.pos, moby->position);
                float weightFactor = g_tilt_weight_factor;
                tiltRate *= PAL_ACCEL(DEG_PER_SEC_SQ(1));
                tiltAccel = weightFactor * tiltRate * heroDistance / g_tilt_distance_divisor;
            }
            if (g_hero.ledge_moby == vars->beam_end_04) {
                tiltScale = FastCos(moby->rot[1]);
                tiltAccel = -(g_tilt_weight_factor * PAL_ACCEL(DEG_PER_SEC_SQ(1))) * tiltScale * vec_distance_xy(g_hero.motion.pos, moby->position) / g_tilt_distance_divisor;
            }
        }
        if (moby->rot[1] > g_tilt_over_limit_degrees * DEG(1))
            {
            float overTilt = moby->rot[1] - g_tilt_over_limit_degrees * DEG(1);
            float tiltRange = g_tilt_range_degrees * DEG(1);
            overTilt /= tiltRange;
            tiltAccel -= g_tilt_restore_factor * (overTilt * PAL_ACCEL(DEG_PER_SEC_SQ(1)));
        }
        else if (moby->rot[1] < -g_tilt_over_limit_degrees * DEG(1))
            {
            float overTilt = g_tilt_over_limit_degrees * DEG(1) + moby->rot[1];
            float tiltRange = g_tilt_range_degrees * DEG(1);
            overTilt /= tiltRange;
            tiltAccel -= g_tilt_restore_factor * (overTilt * PAL_ACCEL(DEG_PER_SEC_SQ(1)));
        }
        previousTilt = vars->previous_tilt;
        vars->previous_tilt += tiltAccel;
        moby->rot[1] = FastAddRotations(moby->rot[1], vars->previous_tilt);
        if ((math_fabs(previousTilt) < PAL_SPEED(DEG_PER_SEC(1)) && math_fabs(vars->previous_tilt) > PAL_SPEED(DEG_PER_SEC(1))) ||
            (math_fabs(previousTilt) < 0.0017453296f && math_fabs(vars->previous_tilt) > 0.0017453296f) ||
            (math_fabs(previousTilt) < 0.0034906592f && math_fabs(vars->previous_tilt) > 0.0034906592f))
            PlayMobySound(0, 0, moby);
        linkedOn = seesaw_is_linked_switched_on(vars->moby_index);
        if (math_fabs(moby->rot[1]) > g_tilt_hero_trigger_degrees * DEG(1) && linkedOn) {
            vars->previous_tilt = 0;
            moby->state = 2;
        }
        dampFactor = g_tilt_damp_factor;
        vars->linked_on = linkedOn;
        vars->previous_tilt *= dampFactor;
        moby_attach_parts(moby);
        break;
    case 2:
        if (!seesaw_is_linked_switched_on(vars->moby_index)) moby->state = 1;
        break;
    }
}
