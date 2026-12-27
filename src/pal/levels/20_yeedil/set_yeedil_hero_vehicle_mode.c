#include "common.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/render.h"

#include "structs/pad.h"
#include "structs/hero.h"
extern void weapon_wheel_init_pal(void);
extern void UpdateRadialMenuSelection_pal(void);
extern int DrawRadialSelectorPanel_pal(void);
extern void cancel_hero_item_animation_pal(void);
extern void UpdateHeroSlotCallbacks_pal(void);
extern s32 hero_set_move_state_l20_pal(s32, s32);
extern void set_hero_animation_pal(f32, s32, s32);
extern void UpdateYeedilHeroCollisionCapsule_pal(void);

/*W23E*/

/* Puts the hero into a new mode (on foot or riding) and attaches it to the given object. (PAL version) */
void SetYeedilHeroVehicleMode_pal(s32 new_mode, s32 move_state, char *attach_object)
{
    s32 mode = new_mode;
    char *vehicle = attach_object;
    s32 state_id = move_state;

    cancel_hero_item_animation_pal();
    g_hero.force_wrench = 1;
    UpdateHeroSlotCallbacks_pal();
    g_hero.moby = g_hero.own_moby;
    moby_trail_end(&g_hero.trail);
    moby_trail_end(&g_hero.wrench_trail);
    g_hero.moby->ray_collision = -1;
    if (mode != 4 || g_hero.vehicle_mode != mode)
        hero_set_objects_flag_bit();
    hero_clear_tracked_slots();
    attachment_reset_all();
    g_hero.vehicle_mode = mode;
    g_hero.vehicle_moby = vehicle;
    g_hero.moby = vehicle;
    if ((mode & 0xFF) == 1) {
        if (g_pad_state.held & PAD_TRIANGLE) {
            hud_set_slot_contents(0x23, 0, weapon_wheel_init_pal, UpdateRadialMenuSelection_pal,
                          DrawRadialSelectorPanel_pal, 0, 0);
            hud_init_element(3);
        }
    }
    UpdateYeedilHeroCollisionCapsule_pal();
    g_hero.capsule_top = g_hero.capsule_top_target;
    g_hero.capsule_bottom = g_hero.capsule_bottom_target;
    g_hero.moby->flags |= MOBY_NO_UPDATE | MOBY_NO_BOUNDS;
    g_hero.anim_speed = 1.0f;
    g_hero.anim_frame_rate = 1.0f;
    hero_clear_queued_anim();
    light_moby_from_zones(g_hero.moby);
    g_hero.condition_anim = state_id;
    switch (mode) {
    case 1:
        g_hero.health.saved_hp = g_hero.health.hp;
        g_hero.health.hp = g_hero.health.vehicle_mode_hp;
        if (g_hero.health.hp >= 5)
            g_hero.health.hp = 4;
        break;
    case 4:
        qcopy(g_hero.motion.pos, vehicle + 0x10);
        qcopy(g_hero.motion.rot, vehicle + 0xF0);
        g_hero.health.saved_hp = g_hero.health.hp;
        g_hero.health.hp = 3;
    }
    hero_set_move_state_l20_pal(state_id, 2);
    if (mode == 4)
        set_hero_animation_pal(4.0f, 0xF, 0);
}
