#include "common.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/render.h"

#include "structs/hero.h"
extern u8 g_item_slot_to_record[];
extern void weapon_wheel_init_pal(void);
extern void UpdateRadialMenuSelection_pal(void);
extern int DrawRadialSelectorPanel_pal(void);
extern void cancel_hero_item_animation_pal(void);
extern void UpdateHeroSlotCallbacks_pal(void);
extern s32 hero_l20_set_move_state_pal(s32, s32);
extern void set_hero_animation_pal(f32, s32, s32);
extern s32 g_pad_pressed_flags[];
extern void UpdateYeedilHeroCollisionCapsule_pal(void);

/*W23E*/

/* Puts the hero into a new mode (on foot or riding) and attaches it to the given object. (PAL version) */
void SetYeedilHeroVehicleMode_pal(s32 new_mode_arg, s32 animation_arg, char *attach_object_arg)
{
    s32 new_mode = new_mode_arg;
    char *attach_object = attach_object_arg;
    s32 animation = animation_arg;

    cancel_hero_item_animation_pal();
    g_hero.force_wrench = 1;
    UpdateHeroSlotCallbacks_pal();
    g_hero.moby = g_hero.own_moby;
    moby_trail_end(&g_hero.trail);
    moby_trail_end(&g_hero.wrench_trail);
    *(s32 *)((s32)g_hero.moby + 0x9C) = -1;
    if (new_mode != 4 || g_hero.vehicle_mode != new_mode)
        hero_set_objects_flag_bit();
    hero_clear_tracked_slots();
    attachment_reset_all();
    g_hero.vehicle_mode = new_mode;
    g_hero.vehicle_moby = (s32)attach_object;
    g_hero.moby = (s32)attach_object;
    if ((new_mode & 0xFF) == 1) {
        if (g_pad_pressed_flags[0] & 0x10) {
            hud_set_slot_contents(0x23, 0, (void *)weapon_wheel_init_pal, (void *)UpdateRadialMenuSelection_pal,
                          (void *)DrawRadialSelectorPanel_pal, 0, 0);
            level_run_slot_callback(3);
        }
    }
    UpdateYeedilHeroCollisionCapsule_pal();
    g_hero.capsule_top = g_hero.capsule_top_target;
    g_hero.capsule_bottom = g_hero.capsule_bottom_target;
    *(u16 *)((s32)g_hero.moby + 0x34) |= 6;
    g_hero.anim_speed = 1.0f;
    g_hero.anim_frame_rate = 1.0f;
    hero_clear_queued_anim();
    light_moby_from_zones((s32)g_hero.moby);
    g_hero.condition_anim = animation;
    switch (new_mode) {
    case 1:
        g_hero.health.saved_hp = g_hero.health.hp;
        g_hero.health.hp = g_hero.health.vehicle_mode_hp;
        if (g_hero.health.hp >= 5)
            g_hero.health.hp = 4;
        break;
    case 4:
        qcopy(g_hero.motion.pos, attach_object + 0x10);
        qcopy(g_hero.motion.rot, attach_object + 0xF0);
        g_hero.health.saved_hp = g_hero.health.hp;
        g_hero.health.hp = 3;
    }
    hero_l20_set_move_state_pal(animation, 2);
    if (new_mode == 4)
        set_hero_animation_pal(4.0f, 0xF, 0);
}
