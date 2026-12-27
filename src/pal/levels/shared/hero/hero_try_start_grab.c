#include "common.h"
#include "structs/moby.h"
#include "structs/weapon_row.h"
#include "game/hero.h"
#include "game/math.h"

#include "structs/hero.h"
#include "structs/pad.h"
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table_l00[];
extern void cancel_hero_item_animation_pal(void);
extern int hero_l00_set_move_state_pal(int a0, int a1);
extern void set_hero_animation_pal(void *, int, f32);

/* Tries to start the hero's grab onto the nearby object, and returns 1 when it started. */
int hero_try_start_grab_pal(void)
{
    int idx;
    void *moby;

    if (g_hero.item_anim_active != 0 && g_hero.item_anim_held != 0 && g_hero.item_near_wall == 0) {
    idx = hero_slot_item_id(0);
    if (idx != g_hero.item_anim_item_id) {
        cancel_hero_item_animation_pal();
        return 0;
    }
    moby = (g_weapon_table_l00 + g_item_slot_to_record[idx])->fire_anim;
    if (hero_l00_set_move_state_pal(HERO_STATE_IDLE, 0) == 0)
        return 0;
    vec_clamp_length(g_hero.motion.momentum, 0.030000001f);
    if (0.030000001f < g_hero.ground_speed)
        g_hero.ground_speed = 0.030000001f;
    set_hero_animation_pal(moby, 0, 9.0f);
    if ((s32)g_hero.held_item_anim_blend[0] != 0)
        g_hero.item_anim_fade = 1;
    g_hero.item_hold_anim = moby;
    return 1;
    }
    return 0;
}

extern int g_notice_owner_l00 __attribute__((section(".sdata")));
extern void level_set_flag_d_true(void);

/* Counts down the hero's button-hold timers and starts the special action when the button is pressed again in time. */
void hero_update_button_hold_timers_pal(void)
{
    Hero *b;
    PadState *o;
    u64 w;

    FastDecTimer(&g_hero.quick_swap_tap_timer);
    FastDecTimer(&g_hero.quick_swap_tap_window);
    b = &g_hero;
    if (0x37 == b->state.current)
        return;
    if (b->item_use_locked != 0)
        return;
    if (g_notice_owner_l00 != 0)
        return;
    o = &g_pad_state;
    if (o->pressed & 0x10)
        b->quick_swap_tap_timer = 17;
    w = *(u32 *)&b->quick_swap_tap_timer;
    if (w == 0)
        return;
    if (o->raw_released & 0x10) {
        if (b->quick_swap_tap_window == 0) {
            b->quick_swap_tap_window = 17;
            return;
        }
        b->item_change_pending = 1;
        level_set_flag_d_true();
    }
}

extern void anim_start_blended_pal(void *, int, int, int);

/* loads two object pointers from fixed data, bails out when either is null or when the first object's byte 67 differs from 1, fills two stack ints through a helper, then applies a four-argument operation to each object with those ints */
void hero_set_linked_objects_anim_pal(void)
{
    Moby *s0;
    Moby *s1;
    int buf[2];

    s0 = g_hero.items[3].moby;
    s1 = g_hero.items[3].moby2;

    if ((void *)s0 == 0)
        return;
    if ((void *)s1 == 0)
        return;

    if (s0->next_seq != 1)
        return;

    if (hero_pick_linked_anim_pair(0, buf, buf + 1) == 0)
        return;

    anim_start_blended_pal(s0, buf[0], 0, 6);
    anim_start_blended_pal(s1, buf[1], 0, 6);
}
