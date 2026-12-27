#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "game/ui.h"
#include "game/animation.h"

#include "enums/hero_state.h"
extern u8 g_hero_current_anim_buffer_l20[], g_hero_next_anim_buffer_l20[];
extern s32 g_current_game_mode_l20[] __attribute__((sda));
extern void level_store_value_pair_pal(s32, s32);
extern void menu_init_panel_layout_pal(u8 *);
extern void weapon_wheel_update_select_pal(u8 *);
extern int weapon_wheel_draw_pal(u8 *);
extern s32 hero_set_move_state_l20_pal(s32, s32);

/* Apart from the leading state-1 block this is the same code as hero_detach_from_object
   (src/levels/shared/hero/hero_attach_to_object.c), and it needs the same grouped-copy profile.
   The state-1 block and the rest each take the hero block's address on their own: retail
   rebuilds it from the %hi kept in $s2.  g_current_game_mode_l20 is declared as an sda array, as in
   the sibling, which gives retail's lui + lw into the same register. */
/* Takes the hero out of vehicle or ride mode and puts it back on foot. (PAL version) */
void hero_exit_vehicle_mode_pal(s32 keep)
{
    Hero *hero = &g_hero;
    Hero *base;
    Moby *object;
    TargetInfo *record;
    s32 value;
    Moby *attached;
    Moby *restored;
    Moby *current;

    if (hero->vehicle_mode == 1) {
        g_hero.health.vehicle_mode_hp = g_hero.health.hp;
        g_hero.health.hp = g_hero.health.saved_hp;
        if (g_hero.clank_pack_moby) {
            DeleteMoby(g_hero.clank_pack_moby);
            g_hero.clank_pack_moby = 0;
        }
        if (g_hero.antenna_moby) {
            DeleteMoby(g_hero.antenna_moby);
            g_hero.antenna_moby = 0;
        }
    }
    base = &g_hero;
    if (base->vehicle_mode == 4) {
        record = (float *)moby_get_target_info((u8 *)base->moby);
        if (record) record->health = (float)base->health.hp;
        object = base->own_moby;
        qcopy(((unsigned char *)base->motion.pos), ((unsigned char *)object->position));
        qcopy(((unsigned char *)base->motion.rot), ((unsigned char *)object->rot));
        base->health.hp = base->health.saved_hp;
        if (!keep) level_store_value_pair_pal(0, 0);
        hero_reset_speeds_and_vectors();
        base->air_frames = 1;
        base->attach_flags &= ~1;
        base->attach_flags &= ~2;
        *(s32 *)&base->platform_moby = 0;
        base->hide_hero = 0;
    }
    attachment_reset_all();
    g_hero.vehicle_mode = HERO_AS_RATCHET;
    hud_set_slot_contents(35, 0, menu_init_panel_layout_pal, weapon_wheel_update_select_pal, weapon_wheel_draw_pal, 0, 0);
    hud_init_element(3);
    attached = g_hero.vehicle_moby;
    if (attached) attached->flags &= ~(MOBY_NO_UPDATE | MOBY_NO_BOUNDS);
    g_hero.vehicle_moby = 0;
    hero_clear_tracked_slots();
    restored = g_hero.own_moby;
    g_hero.moby = restored;
    qcopy(((unsigned char *)restored->position), g_hero.motion.pos);
    restored->ray_collision = 0;
    g_hero.anim_frame_rate = 1.0f;
    hero_clear_queued_anim();
    current = g_hero.moby;
    if (current->seq != 255) {
        value = anim_copy_entry_data(current, current->seq, current->frame, g_hero_current_anim_buffer_l20);
        g_hero.moby->cur_frame_data = value;
    }
    current = g_hero.moby;
    value = anim_copy_entry_data(current, current->next_seq, current->next_frame, g_hero_next_anim_buffer_l20);
    g_hero.moby->next_frame_data = value;
    if (g_hero.state.current == HERO_STATE_CUTSCENE) {
        switch (g_current_game_mode_l20[0]) {
        case 2:
        case 6:
            goto done;
        }
    }
    hero_set_move_state_l20_pal(HERO_STATE_IDLE, 1);
done:
    if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT) cam_reset_default();
}
