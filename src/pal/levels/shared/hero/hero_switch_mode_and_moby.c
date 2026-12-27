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
extern void hero_update_blend_channels_l01_pal(void);

void hero_switch_mode_and_moby_pal(int mode, int move_state, Moby *new_moby) {
    Hero *old_hero = &g_hero;

    cancel_hero_item_animation_pal();
    old_hero->force_wrench = 1;
    UpdateHeroSlotCallbacks_pal();
    old_hero->moby = old_hero->own_moby;
    moby_trail_end(&old_hero->trail);
    moby_trail_end(&old_hero->wrench_trail);
    old_hero->moby->ray_collision = -1;
    if (mode != 4 || old_hero->vehicle_mode != mode)
        hero_set_objects_flag_bit();
    hero_clear_tracked_slots();
    attachment_reset_all();
    {
        Hero *hero_for_mode = &g_hero;

        hero_for_mode->vehicle_mode = mode;
        hero_for_mode->vehicle_moby = new_moby;
        hero_for_mode->moby = new_moby;
    }
    hero_update_blend_channels_l01_pal();
    {
        Hero *hero_for_state = &g_hero;

        hero_for_state->capsule_top = hero_for_state->capsule_top_target;
        hero_for_state->capsule_bottom = hero_for_state->capsule_bottom_target;
        hero_for_state->moby->flags |= 6;
        hero_for_state->anim_speed = 1.0f;
        hero_for_state->anim_frame_rate = 1.0f;
        hero_clear_queued_anim();
        light_moby_from_zones(hero_for_state->moby);
        hero_for_state->condition_anim = move_state;
    }
    SetHeroMoveState_pal(move_state, 2);
}
