#include "common.h"
#include "structs/hero.h"
#include "game/hero.h"

extern void SpawnHeroItemMobies_pal(void);
extern void update_hero_item_mobys_pal(char *);
extern void hero_glow_body_items_pal(void);
extern void hero_update_item_glow_pal(void);
extern void UpdateHeroSlotCallbacks_pal(void);

/* Sets the hero lock flags for the current state, then updates the hero item slots and related effects. */
void hero_update_items_and_flags_pal(void)
{
    int mode = g_hero.state.control_mode;

    if ((unsigned int)(mode - 0x15) < 2 || mode == 0x1F || hero_is_in_water() != 0) {
        g_hero.item_select_blocked = 1;
        g_hero.item_use_locked = 1;
    }
    if (hero_is_in_water() != 0 || g_hero.state.current == HERO_STATE_RIDE || g_hero.state.control_mode == HERO_MODE_LEDGE ||
        g_hero.state.current == HERO_STATE_WATER_JUMP || g_hero.state.current == HERO_STATE_LEVITATOR)
        g_hero.hide_wrench = 1;
    else
        g_hero.hide_wrench = 0;
    SpawnHeroItemMobies_pal();
    update_hero_item_mobys_pal(g_hero.moby);
    hero_glow_body_items_pal();
    hero_update_item_glow_pal();
    UpdateHeroSlotCallbacks_pal();
}
