#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef int VectorBits __attribute__((mode(TI)));
typedef struct SmallSlotReset128Owner {
    unsigned char prefix_00[0x120]; void *slots_120[10]; int count_148; int active_14c;
} SmallSlotReset128Owner;
extern void cancel_hero_item_animation_pal(void);
extern void UpdateHeroSlotCallbacks_pal(void);
extern void level_release_slot_list(SmallSlotReset128Owner *);
extern void hero_set_objects_flag_bit(void);
extern void hero_clear_tracked_slots(void);
extern void attachment_reset_all(void);
extern void hero_l18_update_speed_targets_pal(void);
extern void hero_clear_queued_anim(void);
extern void func_002A677C(void *);
extern s32 hero_l18_set_move_state_pal(s32, s32);
extern void set_hero_animation_pal(s32, s32, float);
extern u8 g_anim_entry_table_a[], g_anim_entry_table_b[];
extern s32 g_game_l18_mode_state[] __attribute__((sda));
extern char *moby_get_private_value_0(u8 *);
extern void attachment_reset_all(void);
extern s32 hud_set_slot_contents(s32, s32, void (*)(u8 *), void (*)(u8 *), void (*)(u8 *), s32, s32);
extern s32 level_run_slot_callback(u32);
extern void hero_clear_tracked_slots(void);
extern void hero_clear_queued_anim(void);
extern s32 anim_copy_entry_data(char *, s32, s32, s32);

/* Puts the hero under control of another object (for example a vehicle) and saves the hero position. */
void hero_attach_to_object_pal(s32 mode, s32 index, u8 *object)
{
    Hero *base = &g_hero;
    u8 *current;
    cancel_hero_item_animation_pal();
    base->force_wrench = 1;
    UpdateHeroSlotCallbacks_pal();
    base->moby = base->own_moby;
    level_release_slot_list((SmallSlotReset128Owner *)((char *)(u8 *)base + 0x18E0));
    level_release_slot_list((SmallSlotReset128Owner *)((char *)(u8 *)base + 0x1A30));
    base->moby->ray_collision = -1;
    if (mode != 4 || base->vehicle_mode != 4) hero_set_objects_flag_bit();
    hero_clear_tracked_slots();
    attachment_reset_all();
    g_hero.vehicle_mode = mode;
    g_hero.vehicle_moby = object;
    g_hero.moby = object;
    hero_l18_update_speed_targets_pal();
    g_hero.capsule_top = g_hero.capsule_top_target;
    g_hero.capsule_bottom = g_hero.capsule_bottom_target;
    current = g_hero.moby;
    *(u16 *)(current + 0x34) |= 6;
    g_hero.anim_speed = 1.0f;
    g_hero.anim_frame_rate = 1.0f;
    hero_clear_queued_anim();
    func_002A677C(g_hero.moby);
    g_hero.condition_anim = index;
    if (mode == 4) {
        *(VectorBits *)&g_hero.motion = *(VectorBits *)(object + 0x10);
        *(VectorBits *)g_hero.motion.rot = *(VectorBits *)(object + 0xF0);
        g_hero.health.saved_hp = *(u16 *)&g_hero.health.hp;
        g_hero.health.hp = 3;
    }
    hero_l18_set_move_state_pal(index, 2);
    if (mode == 4) set_hero_animation_pal(15, 0, 4.0f);
}
