#include "names.h"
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
extern int hero_set_move_state_l00(int action, int animate);
extern int weapon_wheel_draw(void *menu);
extern void weapon_wheel_update_select(void *selector);


extern char g_hero_current_anim_buffer_l02[];

extern char g_hero_next_anim_buffer_l02[];

extern int g_current_game_mode_alt2;


/* Clears the hero's carried objects and state, then restores the normal setup. */
void hero_reset_carried_objects(void) {
    Moby *hero_moby;
    int handle;

    if (g_hero.vehicle_mode == HERO_AS_CLANK) {
        g_hero.health.vehicle_mode_hp = g_hero.health.hp;
        g_hero.health.hp = g_hero.health.saved_hp;
        if (g_hero.clank_pack_moby != 0) {
            DeleteMoby(g_hero.clank_pack_moby);
            g_hero.clank_pack_moby = 0;
        }
        if (g_hero.antenna_moby != 0) {
            DeleteMoby(g_hero.antenna_moby);
            g_hero.antenna_moby = 0;
        }
    }
    attachment_reset_all();
    g_hero.vehicle_mode = HERO_AS_RATCHET;
    hud_set_slot_contents(0x23, 0, menu_init_panel_layout, weapon_wheel_update_select, weapon_wheel_draw, 0, 0);
    hud_init_element(3);
    {
        Moby *oldActor = g_hero.vehicle_moby;
        if (oldActor != 0)
            oldActor->flags &= ~(MOBY_NO_UPDATE | MOBY_NO_BOUNDS);
    }
    g_hero.vehicle_moby = 0;
    hero_clear_tracked_slots();
    {
        Moby *actor = g_hero.own_moby;
        g_hero.moby = actor;
        qcopy(actor->position, g_hero.motion.pos);
        actor->ray_collision = 0;
    }
    g_hero.anim_frame_rate = 1.0f;
    hero_clear_queued_anim();
    hero_moby = g_hero.moby;
    if (hero_moby->seq != 0xFF) {
        handle = anim_copy_entry_data(hero_moby, hero_moby->seq,
                              hero_moby->frame, g_hero_current_anim_buffer_l02);
        g_hero.moby->cur_frame_data = handle;
    }
    hero_moby = g_hero.moby;
    handle = anim_copy_entry_data(hero_moby, hero_moby->next_seq,
                          hero_moby->next_frame, g_hero_next_anim_buffer_l02);
    g_hero.moby->next_frame_data = handle;
    if (g_hero.state.current != HERO_STATE_CUTSCENE ||
        (g_current_game_mode_alt2 != 2 && g_current_game_mode_alt2 != 6))
        hero_set_move_state_l00(HERO_STATE_IDLE, 1);
}
