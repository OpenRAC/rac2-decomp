#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/ui.h"
#include "game/animation.h"

#include "enums/hero_state.h"
extern s32 hero_set_move_state_l18_pal(s32, s32);
extern u8 g_hero_current_anim_buffer_l18[], g_hero_next_anim_buffer_l18[];
extern s32 g_current_game_mode_l18[] __attribute__((sda));
extern void level_store_value_pair_pal(s32, s32);
extern void menu_init_panel_layout_pal(u8 *);
extern void weapon_wheel_update_select_pal(u8 *);
extern int weapon_wheel_draw_pal(u8 *);

/* Gives control back to the hero and restores the saved position and camera state. */
void hero_detach_from_object_pal(s32 keep)
{
    Hero *base = &g_hero;
    Moby *object;
    TargetInfo *record;
    s32 value;
    Moby *attached;
    Moby *restored;
    Moby *current;
    if (base->vehicle_mode == 4) {
        record = (float *)moby_get_target_info(g_hero.moby);
        if (record) record->health = (float)g_hero.health.hp;
        object = g_hero.own_moby;
        qcopy(((unsigned char *)base->motion.pos), ((unsigned char *)object->position));
        qcopy(((unsigned char *)base->motion.rot), ((unsigned char *)object->rot));
        g_hero.health.hp = g_hero.health.saved_hp;
        if (!keep) level_store_value_pair_pal(0, 0);
        hero_reset_speeds_and_vectors();
        g_hero.air_frames = 1;
        g_hero.attach_flags &= ~1;
        g_hero.attach_flags &= ~2;
        g_hero.platform_moby = 0;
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
        value = anim_copy_entry_data(current, current->seq, current->frame, g_hero_current_anim_buffer_l18);
        g_hero.moby->cur_frame_data = value;
    }
    current = g_hero.moby;
    value = anim_copy_entry_data(current, current->next_seq, current->next_frame, g_hero_next_anim_buffer_l18);
    g_hero.moby->next_frame_data = value;
    if (g_hero.state.current == HERO_STATE_CUTSCENE) {
        switch (g_current_game_mode_l18[0]) {
        case 2:
        case 6:
            goto done;
        }
    }
    hero_set_move_state_l18_pal(HERO_STATE_IDLE, 1);
done:
    if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT) cam_reset_default();
}
