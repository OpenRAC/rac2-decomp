#include "include_asm.h"

#include "common.h"
#include "structs/hero.h"
#include "structs/pad.h"
typedef struct {
    u8 pad0[0x28];
    void *moby;
    u8 pad2C[0xE0 - 0x2C];
} Entry;
extern u8 g_item_slot_to_record[];
extern Entry g_weapon_l00_table[];
extern s32 hero_slot_item_id(s32);
extern void cancel_hero_item_animation_pal(void);
extern int hero_l00_set_move_state_pal(int a0, int a1);
extern void set_hero_animation_pal(void *, int, f32);
extern void vec_clamp_length(float *, float);

/* Tries to start the hero's grab onto the nearby object, and returns 1 when it started. */
int hero_try_start_grab_pal(void)
{
    Hero *h = &g_hero;
    int idx;
    void *moby;

    if (h->item_anim_active != 0 && h->item_anim_held != 0 && h->item_near_wall == 0) {
    idx = hero_slot_item_id(0);
    if (idx != h->item_anim_item_id) {
        cancel_hero_item_animation_pal();
        return 0;
    }
    moby = (g_weapon_l00_table + g_item_slot_to_record[idx])->moby;
    if (hero_l00_set_move_state_pal(HERO_STATE_IDLE, 0) == 0)
        return 0;
    vec_clamp_length((h->motion.momentum), 0.030000001f);
    if (0.030000001f < h->ground_speed)
        h->ground_speed = 0.030000001f;
    set_hero_animation_pal(moby, 0, 9.0f);
    if ((s32)h->held_item_anim_blend[0] != 0)
        h->item_anim_fade = 1;
    *(void * *)&h->item_hold_anim = moby;
    return 1;
    }
    return 0;
}

extern PadState g_pad_state;
extern int g_input_block_flag __attribute__((section(".sdata")));
extern s32 FastDecTimer(s32);
extern void level_set_flag_d_true(void);

/* Counts down the hero's button-hold timers and starts the special action when the button is pressed again in time. */
void hero_update_button_hold_timers_pal(void)
{
    char *b;
    char *o;
    u64 w;

    FastDecTimer(&g_hero.quick_swap_tap_timer);
    FastDecTimer(&g_hero.quick_swap_tap_window);
    b = ((char *)&g_hero + 0x24F8) - 0x24F8;
    if (0x37 == *(int *)(b + 0x2294))
        return;
    if (*(u8 *)(b + 0x22BC) != 0)
        return;
    if (g_input_block_flag != 0)
        return;
    o = (char *)&g_pad_state;
    if (*(int *)(o + 0x1A4) & 0x10)
        *(short *)(b + 0x24F8) = 17;
    w = *(u32 *)(b + 0x24F8);
    if (w == 0)
        return;
    if (*(int *)(o + 0x1B8) & 0x10) {
        if (*(short *)(b + 0x24FA) == 0) {
            *(short *)(b + 0x24FA) = 17;
            return;
        }
        *(int *)(b + 0x2538) = 1;
        level_set_flag_d_true();
    }
}

extern int hero_pick_linked_anim_pair(int, void *, void *);
extern void anim_start_blended_pal(void *, int, int, int);

/* func_L00_002CB3A8 is in the sibling file L00_002CB3A8-decider.c (its own profile). */

/* loads two object pointers from fixed data, bails out when either is null or when the first object's byte 67 differs from 1, fills two stack ints through a helper, then applies a four-argument operation to each object with those ints */
void hero_set_linked_objects_anim_pal(void)
{
    Hero *p = &g_hero;
    void *s0;
    void *s1;
    int buf[2];

    s0 = p->items[3].moby;
    s1 = p->items[3].moby2;

    if (s0 == 0)
        return;
    if (s1 == 0)
        return;

    if (*(unsigned char *)((char *)s0 + 0x43) != 1)
        return;

    if (hero_pick_linked_anim_pair(0, buf, buf + 1) == 0)
        return;

    anim_start_blended_pal(s0, buf[0], 0, 6);
    anim_start_blended_pal(s1, buf[1], 0, 6);
}
