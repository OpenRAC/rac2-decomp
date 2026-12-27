#include "common.h"
#include "structs/hero.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/collision.h"

extern void func_002ADDC8(void);
extern void func_002C37C8(void);

/* Updates the hero subsystems for one frame, running the extra steps only while the hero state byte is set (PAL). */
void hero_update_subsystems_pal(void) {
    Hero *hero;

    AdvanceHeroAnimation_pal();
    UpdateHeroInputAndHistory_pal();
    func_002ADDC8();
    func_002C37C8();
    RebuildRegionObjectMembership();
    hero = &g_hero;
    if (hero->vehicle_mode != 0) {
        UpdateDelayedSounds_pal();
        attachment_update_all();
        if (hero->vehicle_mode != 0) {
            hero_update_moby_from_hero();
            gfx_fade_screen_effect();
            ApplyHeroAxisScales();
            coll_clear_map_bits_around_pos((char *)hero->motion.pos);
            UpdateHeroMobyProbedHeightBounds();
            light_moby_from_zones((int)hero->moby);
        }
    }
}

extern void hero_update_subsystems_pal(void);
extern void AdvanceHeroAnimation_pal(void);
extern void UpdateHeroInputAndHistory_pal(void);
extern void UpdateDelayedSounds_pal(void);
