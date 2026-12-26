#include "include_asm.h"
#include "common.h"
#include "structs/hero.h"


typedef struct {
    u8 pad0[0x28];
    void *moby;
    u8 pad2C[0xE0 - 0x2C];
} Entry;

extern u8 g_item_slot_to_record[];
extern Entry g_weapon_l00_table[];
extern s32 hero_slot_item_id(s32);
extern void cancel_hero_item_animation(void);
extern int hero_l00_set_move_state(int a0, int a1);
extern void set_hero_animation(void *, int, f32);
extern void vec_clamp_length(float *, float);

/* Tries to start the hero's grab onto the nearby object, and returns 1 when it started. */
int hero_try_start_grab(void)
{
    Hero *h = &g_hero;
    int idx;
    void *moby;

    if (h->item_anim_active != 0 && h->item_anim_held != 0 && h->item_near_wall == 0) {
    idx = hero_slot_item_id(0);
    if (idx != h->item_anim_item_id) {
        cancel_hero_item_animation();
        return 0;
    }
    moby = (g_weapon_l00_table + g_item_slot_to_record[idx])->moby;
    if (hero_l00_set_move_state(HERO_STATE_IDLE, 0) == 0)
        return 0;
    vec_clamp_length((h->motion.momentum), 0.0250000015f);
    if (0.0250000015f < h->ground_speed)
        h->ground_speed = 0.0250000015f;
    set_hero_animation(moby, 0, 11.0f);
    if ((s32)h->held_item_anim_blend[0] != 0)
        h->item_anim_fade = 1;
    *(void * *)&h->item_hold_anim = moby;
    return 1;
    }
    return 0;
}
