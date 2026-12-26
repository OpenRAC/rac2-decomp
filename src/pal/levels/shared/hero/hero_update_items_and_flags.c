#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"

extern int hero_is_in_special_kind_or_mode(void);
extern void SpawnHeroItemMobies_pal(void);
extern void update_hero_item_mobys_pal(char *);
extern void level_fade_glow_colors_pal(void);
extern void hero_update_item_glow_pal(void);
extern void UpdateHeroSlotCallbacks_pal(void);

/* Sets the hero lock flags for the current state, then updates the hero item slots and related effects. */
void hero_update_items_and_flags_pal(void)
{
    int m = g_hero.state.control_mode;

    if ((unsigned int)(m - 0x15) < 2 || m == 0x1F || hero_is_in_special_kind_or_mode() != 0) {
        g_hero.item_select_blocked = 1;
        g_hero.item_use_locked = 1;
    }
    if (hero_is_in_special_kind_or_mode() != 0 || g_hero.state.current == HERO_STATE_RIDE || g_hero.state.control_mode == HERO_MODE_LEDGE ||
        g_hero.state.current == HERO_STATE_WATER_JUMP || g_hero.state.current == HERO_STATE_LEVITATOR)
        g_hero.hide_wrench = 1;
    else
        g_hero.hide_wrench = 0;
    SpawnHeroItemMobies_pal();
    update_hero_item_mobys_pal(g_hero.moby);
    level_fade_glow_colors_pal();
    hero_update_item_glow_pal();
    UpdateHeroSlotCallbacks_pal();
}
