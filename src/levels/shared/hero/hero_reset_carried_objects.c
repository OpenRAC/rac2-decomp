/* hero_reset_carried_objects: hero_reset_carried_objects behind a reset of the hero's carried objects. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/ui.h"

extern void hero_clear_queued_anim(void);
extern void hero_clear_tracked_slots(void);
extern int hero_l00_set_move_state(int action, int animate);
extern int weapon_wheel_draw(void *menu);
extern void weapon_wheel_update_select(void *selector);


extern char g_str_carried_object_a[];

extern char g_str_carried_object_b[];

extern int g_area_start_mode;


/* Clears the hero's carried objects and state, then restores the normal setup. */
void hero_reset_carried_objects(void) {
    Hero *hero;
    Moby *hero_moby;
    int handle;

    hero = &g_hero;
    if (hero->vehicle_mode == HERO_AS_CLANK) {
        hero->health.vehicle_mode_hp = hero->health.hp;
        hero->health.hp = hero->health.saved_hp;
        if (hero->clank_pack_moby != 0) {
            DeleteMoby(hero->clank_pack_moby);
            hero->clank_pack_moby = 0;
        }
        if (hero->antenna_moby != 0) {
            DeleteMoby(hero->antenna_moby);
            hero->antenna_moby = 0;
        }
    }
    attachment_reset_all();
    g_hero.vehicle_mode = HERO_AS_RATCHET;
    hero = &g_hero;
    hud_set_slot_contents(0x23, 0, menu_init_panel_layout, weapon_wheel_update_select, weapon_wheel_draw, 0, 0);
    level_run_slot_callback(3);
    {
        Moby *oldActor = hero->vehicle_moby;
        if (oldActor != 0)
            oldActor->flags &= 0xFFF9;
    }
    *(int *)&hero->vehicle_moby = 0;
    hero_clear_tracked_slots();
    {
        Moby *actor = hero->own_moby;
        hero->moby = actor;
        qcopy(actor->position, hero->motion.pos);
        actor->ray_collision = 0;
    }
    hero->anim_frame_rate = 1.0f;
    hero_clear_queued_anim();
    hero_moby = hero->moby;
    if (hero_moby->seq != 0xFF) {
        handle = anim_copy_entry_data(hero_moby, hero_moby->seq,
                              hero_moby->frame, g_str_carried_object_a);
        *(int *)&hero->moby->cur_frame_data = handle;
    }
    hero_moby = hero->moby;
    handle = anim_copy_entry_data(hero_moby, hero_moby->next_seq,
                          hero_moby->next_frame, g_str_carried_object_b);
    *(int *)&hero->moby->next_frame_data = handle;
    if (hero->state.current != HERO_STATE_CUTSCENE ||
        (g_area_start_mode != 2 && g_area_start_mode != 6))
        hero_l00_set_move_state(HERO_STATE_IDLE, 1);
}
