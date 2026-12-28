#include "common.h"
#include "structs/cuboid.h"
#include "structs/path.h"
#include "structs/moby.h"
#include "structs/moby_anim.h"
#include "structs/hero.h"
#include "structs/collision.h"
#include "globals/scene_playback_state.h"
#include "structs/camera.h"
#include "units.h"
#include "enums/cheat.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/math.h"
#include "globals/ship_trail_state.h"
#include "structs/moby_blocks.h"

extern void light_moby_from_zones(Moby *);

extern void AdvanceHeroAnimation(void);

extern void UpdateHeroInputAndHistory(void);

extern void hero_read_input_command_flags(void);

extern void hero_update_state_transitions_l01_kr(void);

extern void RebuildRegionObjectMembership(void);

extern void UpdateDelayedSounds(void);

extern void hero_update_moby_from_hero(void);

extern void gfx_fade_screen_effect(void);

extern void ApplyHeroAxisScales(void);

extern void coll_clear_map_bits_around_pos(void *a0);

extern void UpdateHeroMobyProbedHeightBounds(void);

/* Runs the hero's per-frame updates, and the extra ones only while the hero is in a mode that needs them. */
void hero_update_subsystems_kr(void) {
    Hero *hero;

    AdvanceHeroAnimation();
    UpdateHeroInputAndHistory();
    hero_read_input_command_flags();
    hero_update_state_transitions_l01_kr();
    RebuildRegionObjectMembership();
    hero = &g_hero;
    if (hero->vehicle_mode != 0) {
        UpdateDelayedSounds();
        attachment_update_all();
        if (hero->vehicle_mode != 0) {
            hero_update_moby_from_hero();
            gfx_fade_screen_effect();
            ApplyHeroAxisScales();
            coll_clear_map_bits_around_pos(hero->motion.pos);
            UpdateHeroMobyProbedHeightBounds();
            light_moby_from_zones(hero->moby);
        }
    }
}

/* rac1-decomp src/overlays/shared/mobyutil_0026E8E0.c: func_L01_0026F090 */
// Walks a list of moby indices and sets the state byte of each one that is non-negative.

/* Retail compares the vertical speed on landing, then stores the same value on both sides of the
 * test, so this call's arms merge at jump2 and only the comparison stays behind. */
static inline void MotionLandingSpeed(float *speed, float rising, float falling)
{
    if (0 < *speed) {
        *speed = rising;
    } else {
        *speed = falling;
    }
}

/* A moby class of type 0x12 is exempt from the trigger's visibility switches. */
#define SPATIAL_TRIGGER_EXEMPT(p) \
    ((p) && (p)->pclass && (p)->pclass->type == MOBY_TYPE_WATER)

#undef SPATIAL_TRIGGER_EXEMPT
