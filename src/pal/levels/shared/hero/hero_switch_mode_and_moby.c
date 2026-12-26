#include "common.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/render.h"

#include "structs/hero.h"
extern void cancel_hero_item_animation_pal(void);
extern void UpdateHeroSlotCallbacks_pal(void);
extern void cancel_hero_item_animation_pal(void);
extern void UpdateHeroSlotCallbacks_pal(void);
extern s32 SetHeroMoveState_pal(int a0, int a1);
extern void hero_l01_update_blend_channels_pal(void);

void hero_switch_mode_and_moby_pal(int a0, int a1, int a2) {

    cancel_hero_item_animation_pal();
    g_hero.force_wrench = 1;
    UpdateHeroSlotCallbacks_pal();
    g_hero.moby = g_hero.own_moby;
    moby_trail_end(&g_hero.trail);
    moby_trail_end(&g_hero.wrench_trail);
    *(int *)((int)g_hero.moby + 0x9C) = -1;
    if (a0 != 4 || g_hero.vehicle_mode != a0)
        hero_set_objects_flag_bit();
    hero_clear_tracked_slots();
    attachment_reset_all();

    g_hero.vehicle_mode = a0;
    g_hero.vehicle_moby = a2;
    g_hero.moby = a2;
    hero_l01_update_blend_channels_pal();

    g_hero.capsule_top = g_hero.capsule_top_target;
    g_hero.capsule_bottom = g_hero.capsule_bottom_target;
    *(unsigned short *)((int)g_hero.moby + 0x34) |= 6;
    g_hero.anim_speed = 1.0f;
    g_hero.anim_frame_rate = 1.0f;
    hero_clear_queued_anim();
    light_moby_from_zones((int)g_hero.moby);
    g_hero.condition_anim = a1;
    SetHeroMoveState_pal(a1, 2);
}
