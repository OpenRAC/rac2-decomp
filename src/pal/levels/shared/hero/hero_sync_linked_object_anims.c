#include "common.h"
#include "structs/moby.h"
#include "game/hero.h"

#include "structs/hero.h"
#include "game/save.h"
#include "enums/item_id.h"

extern void anim_start_blended_pal(void *, int, int, int);

/* Switches the hero's two linked objects to the animations picked for anim_id, or back to idle
   (sequence 1) when none is picked. */
void hero_sync_linked_object_anims_pal(int seq, int frame, float anim_rate)
{
    Moby *upper_obj;
    Moby *lower_obj;
    int anim_a;
    int anim_b;
    int flag;
    int rate;
    float speed = anim_rate;

    if (g_hero.items[3].state != HERO_ITEM_READY)
        return;
    upper_obj = g_hero.items[3].moby;
    lower_obj = g_hero.items[3].moby2;
    if (upper_obj == 0)
        return;
    if (lower_obj == 0)
        return;

    if (hero_pick_linked_anim_pair(seq, &anim_a, &anim_b) != 0 && seq != 0) {
        if ((unsigned char)upper_obj->next_seq != anim_a) {
            rate = (int)speed;
            anim_start_blended_pal(upper_obj, anim_a, frame, rate);
            anim_start_blended_pal(lower_obj, anim_b, frame, rate);
        }
        return;
    }

    flag = 1;
    {

        if (g_hero.state.control_mode == HERO_MODE_IDLE) {
            if (FindSlotTableKey((unsigned char)upper_obj->next_seq, &seq) != 0 && seq == 0)
                flag = 0;
        }
        if (flag == 0)
            return;

        rate = 6;
        if (g_hero.state.prev == HERO_STATE_PACK_GLIDE) {
            if (hero_slot_item_id(3) == ITEM_HELI_PACK)
                rate = 0x10;
        }
    }
    if ((unsigned char)upper_obj->next_seq != 1)
        anim_start_blended_pal(upper_obj, 1, 0, rate);
    if ((unsigned char)lower_obj->next_seq != 1)
        anim_start_blended_pal(lower_obj, 1, 0, rate);
}
