#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/ui.h"
#include "game/animation.h"

#include "enums/hero_state.h"
extern s32 hero_l18_set_move_state_pal(s32, s32);
extern u8 g_anim_entry_table_a[], g_anim_entry_table_b[];
extern s32 g_game_l18_mode[] __attribute__((sda));
extern void level_store_value_pair_pal(s32, s32);
extern void menu_init_panel_layout_pal(u8 *);
extern void weapon_wheel_update_select_pal(u8 *);
extern int weapon_wheel_draw_pal(u8 *);

/* Gives control back to the hero and restores the saved position and camera state. */
void hero_detach_from_object_pal(s32 keep)
{
    u8 *base = (u8 *)&g_hero;
    u8 *object;
    float *record;
    s32 value;
    s32 mode;
    u8 *attached;
    u8 *restored;
    Moby *current;
    if (base[0x22B4] == 4) {
        record = (float *)moby_get_target_info(g_hero.moby);
        if (record) *record = (float)g_hero.health.hp;
        object = g_hero.own_moby;
        qcopy((base + 0x80), (object + 0x10));
        qcopy((base + 0x90), (object + 0xF0));
        g_hero.health.hp = g_hero.health.saved_hp;
        if (!keep) level_store_value_pair_pal(0, 0);
        hero_reset_speeds_and_vectors();
        g_hero.air_frames = 1;
        g_hero.attach_flags &= ~1;
        g_hero.attach_flags &= ~2;
        g_hero.platform_moby = 0;
        base[0x22B5] = 0;
    }
    attachment_reset_all();
    g_hero.vehicle_mode = HERO_AS_RATCHET;
    hud_set_slot_contents(35, 0, menu_init_panel_layout_pal, weapon_wheel_update_select_pal, weapon_wheel_draw_pal, 0, 0);
    level_run_slot_callback(3);
    attached = (u8 *)g_hero.vehicle_moby;
    if (attached) *(u16 *)(attached + 0x34) &= ~6;
    g_hero.vehicle_moby = 0;
    hero_clear_tracked_slots();
    restored = (u8 *)g_hero.own_moby;
    g_hero.moby = restored;
    qcopy((restored + 0x10), g_hero.motion.pos);
    *(s32 *)(restored + 0x9C) = 0;
    g_hero.anim_frame_rate = 1.0f;
    hero_clear_queued_anim();
    current = (u8 *)g_hero.moby;
    if (current->seq != 255) {
        value = anim_copy_entry_data((char *)current, current->seq, current->frame, (s32)g_anim_entry_table_a);
        g_hero.moby->cur_frame_data = value;
    }
    current = (u8 *)g_hero.moby;
    value = anim_copy_entry_data((char *)current, current->next_seq, current->next_frame, (s32)g_anim_entry_table_b);
    g_hero.moby->next_frame_data = value;
    if (g_hero.state.current == HERO_STATE_CUTSCENE) {
        switch (g_game_l18_mode[0]) {
        case 2:
        case 6:
            goto done;
        }
    }
    hero_l18_set_move_state_pal(HERO_STATE_IDLE, 1);
done:
    if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT) cam_reset_default();
}
