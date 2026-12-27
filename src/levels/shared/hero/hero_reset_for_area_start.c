#include "names.h"
/* hero_reset_for_area_start in its own unit (flags in config/cflags.txt: -O2 -G8 -ffunction-sections). */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/animation.h"


extern char g_hero_current_anim_buffer_l01[];

extern char g_hero_next_anim_buffer_l01[];

extern int g_current_game_mode_alt2;


/* Resets the hero when a new area starts: clears the old target, copies the spawn position from the spawn object and sets up the two attached objects. */
void hero_reset_for_area_start(void) {
    Moby *hero_moby;
    int attached_item;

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
        attached_item = anim_copy_entry_data(hero_moby, hero_moby->seq,
                              hero_moby->frame, g_hero_current_anim_buffer_l01);
        g_hero.moby->cur_frame_data = attached_item;
    }
    hero_moby = g_hero.moby;
    attached_item = anim_copy_entry_data(hero_moby, hero_moby->next_seq,
                          hero_moby->next_frame, g_hero_next_anim_buffer_l01);
    g_hero.moby->next_frame_data = attached_item;
    if (g_hero.state.current != HERO_STATE_CUTSCENE ||
        (g_current_game_mode_alt2 != 2 && g_current_game_mode_alt2 != 6))
        SetHeroMoveState(0, 1);
}
