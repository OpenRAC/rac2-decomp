#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"


/* The resident state block, and the hero position block the tail works from: both are
   incomplete arrays, so the address stays materialised absolutely. */

/* The float the frame publishes, and its source in the level's literal pool, read through
   $gp. The published one is materialised absolutely in the retail bytes. */
extern float g_glow_scale __attribute__((sda));
extern float g_hero_frame_float __attribute__((nosda));

extern void func_2D24E8(void);
extern void func_2B36E0(void);
extern void func_2ACA08(void);
extern void func_2ACF88(void *a0, void *a1, void *a2);
extern void func_2B8930(void);
extern void func_2CB3A8(void);
extern void func_2AE0C8(void);
extern void func_2B9CA8(void);
extern void func_2A5368(void);
extern void hero_update_moby_from_hero(void);
extern void gfx_fade_screen_effect(void);
extern void ApplyHeroAxisScales(void);
extern void func_2A5840(void);
extern void func_2A5CB0(void);
extern void func_2A6008(void);
extern void func_35F3A8(void *a0, void *a1, void *a2);
extern void func_3080D0(void *a0);
extern void UpdateHeroMobyProbedHeightBounds(void);
extern void func_319684(void *a0);

/* One frame of the level's frame update: three openers, a block that runs while the mode
   byte is 1, then that byte gates the sub-updates twice more and gates the arms block, which
   republishes the ambient float and hands an armed record to a helper before clearing it.
   The closing tail always runs, from the hero position block. */
void hero_l00_update_frame(void)
{
    Hero *base;
    char *hero;

    func_2D24E8();
    func_2B36E0();
    func_2ACA08();
    base = &g_hero;

    if (base->vehicle_mode == HERO_AS_CLANK) {
        func_2ACF88(&base->motion, base->motion.rot, base->ledge_pull_pos);
        func_2B8930();
    }

    func_2CB3A8();
    func_2AE0C8();
    if (base->vehicle_mode == HERO_AS_RATCHET)
        return;

    func_2B9CA8();
    func_2A5368();
    if (base->vehicle_mode == HERO_AS_RATCHET)
        return;

    hero_update_moby_from_hero();
    gfx_fade_screen_effect();
    ApplyHeroAxisScales();

    if (base->vehicle_mode == HERO_AS_CLANK) {
        int record;

        g_hero_frame_float = g_glow_scale;
        func_2A5840();
        func_2A5CB0();
        func_2A6008();
        record = base->antenna_flash_request;
        if (record != 0) {
            func_35F3A8((char *)record + 0x10, 0, base->moby);
            base->antenna_flash_timer = 0x39;
            base->antenna_flash_kind = *(u16 *)&base->antenna_flash_request;
        }
        base->antenna_flash_request = 0;
    }

    hero = &g_hero.motion;
    func_3080D0(hero);
    UpdateHeroMobyProbedHeightBounds();
    func_319684(*(void **)(hero + 0x2210));
}
