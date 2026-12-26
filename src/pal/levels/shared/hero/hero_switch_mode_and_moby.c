#include "include_asm.h"



#include "common.h"
#include "structs/hero.h"
extern void cancel_hero_item_animation_pal(void);
extern void UpdateHeroSlotCallbacks_pal(void);
extern void hero_set_objects_flag_bit(void);
extern void hero_clear_tracked_slots(void);
extern void attachment_reset_all(void);
extern void hero_clear_queued_anim(void);
extern void func_002A677C(int);
extern void cancel_hero_item_animation_pal(void);
extern void UpdateHeroSlotCallbacks_pal(void);
extern void level_release_slot_list(char *a0);
extern void hero_set_objects_flag_bit(void);
extern void hero_clear_tracked_slots(void);
extern void attachment_reset_all(void);
extern void hero_clear_queued_anim(void);
extern void func_002A677C(int a0);
extern s32 SetHeroMoveState_pal(int a0, int a1);
extern void hero_l01_update_blend_channels_pal(void);

void hero_switch_mode_and_moby_pal(int a0, int a1, int a2) {
    Hero *s0 = &g_hero;

    cancel_hero_item_animation_pal();
    s0->force_wrench = 1;
    UpdateHeroSlotCallbacks_pal();
    *(int *)&s0->moby = (int)s0->own_moby;
    level_release_slot_list((char *)(u8 *)s0 + 0x18E0);
    level_release_slot_list((char *)(u8 *)s0 + 0x1A30);
    *(int *)((int)s0->moby + 0x9C) = -1;
    if (a0 != 4 || s0->vehicle_mode != a0)
        hero_set_objects_flag_bit();
    hero_clear_tracked_slots();
    attachment_reset_all();
    {
        Hero *s1 = &g_hero;

        s1->vehicle_mode = a0;
        *(int *)&s1->vehicle_moby = a2;
        *(int *)&s1->moby = a2;
    }
    hero_l01_update_blend_channels_pal();
    {
        Hero *s2 = &g_hero;

        s2->capsule_top = s2->capsule_top_target;
        s2->capsule_bottom = s2->capsule_bottom_target;
        *(unsigned short *)((int)s2->moby + 0x34) |= 6;
        s2->anim_speed = 1.0f;
        s2->anim_frame_rate = 1.0f;
        hero_clear_queued_anim();
        func_002A677C((int)s2->moby);
        s2->condition_anim = a1;
    }
    SetHeroMoveState_pal(a1, 2);
}

