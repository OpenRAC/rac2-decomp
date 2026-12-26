#include "common.h"
#include "structs/hero.h"
#include "game/hero.h"
#include "game/render.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
extern float g_big_head_clank_scale __attribute__((sda));
extern float g_hero_frame_float __attribute__((nosda));
extern void AdvanceHeroAnimation_pal(void);
extern void UpdateHeroInputAndHistory_pal(void);
extern void func_2ACA08(void);
extern int hero_find_ledge_grab_pal(void *a0, void *a1, void *a2);
extern void UpdateHeroMotionResponseParameters_pal(void);
extern void func_2CB3A8(void);
extern void UpdateDelayedSounds_pal(void);
extern void UpdateHeroGlowAndExtraManipulators_pal(void);
extern void UpdateHeroJointEffect_pal(void);
extern void hero_update_held_object_pal(void);

/* One frame of the level's frame update: three openers, a block that runs while the mode
   byte is 1, then that byte gates the sub-updates twice more and gates the arms block, which
   republishes the ambient float and hands an armed record to a helper before clearing it.
   The closing tail always runs, from the hero position block. */
void hero_l00_update_frame_pal(void)
{
    Hero *base;
    char *hero;

    AdvanceHeroAnimation_pal();
    UpdateHeroInputAndHistory_pal();
    func_2ACA08();
    base = &g_hero;

    if (base->vehicle_mode == HERO_AS_CLANK) {
        hero_find_ledge_grab_pal(&base->motion, base->motion.rot, base->ledge_pull_pos);
        UpdateHeroMotionResponseParameters_pal();
    }

    func_2CB3A8();
    RebuildRegionObjectMembership();
    if (base->vehicle_mode == HERO_AS_RATCHET)
        return;

    UpdateDelayedSounds_pal();
    attachment_update_all();
    if (base->vehicle_mode == HERO_AS_RATCHET)
        return;

    hero_update_moby_from_hero();
    gfx_fade_screen_effect();
    ApplyHeroAxisScales();

    if (base->vehicle_mode == HERO_AS_CLANK) {
        int record;

        g_hero_frame_float = g_big_head_clank_scale;
        UpdateHeroGlowAndExtraManipulators_pal();
        UpdateHeroJointEffect_pal();
        hero_update_held_object_pal();
        record = base->antenna_flash_request;
        if (record != 0) {
            PlayMobySound((char *)record + 0x10, 0, base->moby);
            base->antenna_flash_timer = 0x2F;
            base->antenna_flash_kind = *(u16 *)&base->antenna_flash_request;
        }
        base->antenna_flash_request = 0;
    }

    hero = &g_hero.motion;
    coll_clear_map_bits_around_pos(hero);
    UpdateHeroMobyProbedHeightBounds();
    light_moby_from_zones(*(void **)(hero + 0x2210));
}
