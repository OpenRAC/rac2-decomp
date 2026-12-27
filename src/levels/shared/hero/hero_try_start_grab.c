#include "common.h"
#include "units.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "game/hero.h"
#include "game/math.h"


extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table_l00[];

/* Tries to start the hero's grab onto the nearby object, and returns 1 when it started. */
int hero_try_start_grab(void)
{
    int idx;
    void *moby;

    if (g_hero.item_anim_active != 0 && g_hero.item_anim_held != 0 && g_hero.item_near_wall == 0) {
    idx = hero_slot_item_id(0);
    if (idx != g_hero.item_anim_item_id) {
        cancel_hero_item_animation();
        return 0;
    }
    moby = (g_weapon_table_l00 + g_item_slot_to_record[idx])->fire_anim;
    if (hero_l00_set_move_state(HERO_STATE_IDLE, 0) == 0)
        return 0;
    vec_clamp_length(g_hero.motion.momentum, PER_SEC(1.5f));
    if (PER_SEC(1.5f) < g_hero.ground_speed)
        g_hero.ground_speed = PER_SEC(1.5f);
    set_hero_animation(moby, 0, 11.0f);
    if ((s32)g_hero.held_item_anim_blend[0] != 0)
        g_hero.item_anim_fade = 1;
    g_hero.item_hold_anim = moby;
    return 1;
    }
    return 0;
}
