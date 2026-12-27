#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/ui.h"
#include "game/animation.h"

extern s32 g_current_game_mode_alt[] __attribute__((sda));

extern char g_str_hud_slot_text_c[];
extern char g_str_hud_slot_text_b[];
extern char g_str_hud_slot_text_a[];
extern char g_hero_anim_buffer_upper[];
extern char g_hero_anim_buffer_lower[];

/* Resets the hero for a restart: drops the held objects, replays the entry sequence and rebinds the player's moby. */
void hero_reset_for_restart(void)
{
    Moby *moby;
    HeroMotion *from;
    s32 mode;

    if (g_hero.vehicle_mode == HERO_AS_CLANK) {
        g_hero.health.vehicle_mode_hp = g_hero.health.hp;
        g_hero.health.hp = g_hero.health.saved_hp;
        if (((s32)g_hero.clank_pack_moby) != 0) {
            DeleteMoby(((s32)g_hero.clank_pack_moby));
            g_hero.clank_pack_moby = 0;
        }
        if ((s32)g_hero.antenna_moby != 0) {
            DeleteMoby((s32)g_hero.antenna_moby);
            g_hero.antenna_moby = 0;
        }
    }
    if (g_hero.vehicle_mode == HERO_AS_GIANT_CLANK) {
        if (g_hero.vehicle_hud_element != -1) {
            set_animation_parameter(g_hero.vehicle_hud_element, 0);
            g_hero.vehicle_hud_element = -1;
        }
    }
    attachment_reset_all();
    g_hero.vehicle_mode = HERO_AS_RATCHET;
    hud_set_slot_contents(0x23, 0, g_str_hud_slot_text_c, g_str_hud_slot_text_b, g_str_hud_slot_text_a, 0, 0);
    level_run_slot_callback(3);
    if (g_hero.vehicle_moby != 0)
        g_hero.vehicle_moby->flags &= 0xFFF9;
    g_hero.vehicle_moby = 0;
    hero_clear_tracked_slots();
    moby = g_hero.own_moby;
    from = &g_hero.motion;
    g_hero.moby = moby;
    qcopy(moby->position, from);
    moby->ray_collision = 0;
    g_hero.anim_frame_rate = 1.0f;
    hero_clear_queued_anim();
    if (g_hero.moby->seq != 0xFF)
        g_hero.moby->cur_frame_data = anim_copy_entry_data(g_hero.moby, g_hero.moby->seq, g_hero.moby->frame, g_hero_anim_buffer_upper);
    g_hero.moby->next_frame_data = anim_copy_entry_data(g_hero.moby, g_hero.moby->next_seq, g_hero.moby->next_frame, g_hero_anim_buffer_lower);
    if (g_hero.state.current != HERO_STATE_CUTSCENE || ((mode = g_current_game_mode_alt[0]) != 2 && mode != 6))
        hero_l22_set_move_state(HERO_STATE_IDLE, 1);
}
