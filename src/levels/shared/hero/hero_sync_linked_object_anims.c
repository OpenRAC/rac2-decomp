#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"


extern int hero_pick_linked_anim_pair(int, int *, int *);

extern int FindSlotTableKey(int, int *);

extern int hero_slot_item_id(int);

extern void anim_start_blended(void *, int, int, int);

/* Sets the animations of the two linked hero objects to match the hero's new animation. */
void hero_sync_linked_object_anims(int seq, int frame, float f12)
{
    Moby *upper_obj;
    Moby *lower_obj;
    int anim_a;
    int anim_b;
    int flag;
    int rate;
    float speed = f12;

    if (g_hero.items[3].state != HERO_ITEM_READY)
        return;
    upper_obj = g_hero.items[3].moby;
    lower_obj = g_hero.items[3].moby2;
    if (upper_obj == 0)
        return;
    if (lower_obj == 0)
        return;

    if (hero_pick_linked_anim_pair(seq, &anim_a, &anim_b) != 0 && seq != 0) {
        if ((unsigned char)(upper_obj->next_seq) != anim_a) {
            rate = (int)speed;
            anim_start_blended(upper_obj, anim_a, frame, rate);
            anim_start_blended(lower_obj, anim_b, frame, rate);
        }
        return;
    }

    flag = 1;
    {

        if (g_hero.state.control_mode == HERO_MODE_IDLE) {
            if (FindSlotTableKey((unsigned char)(upper_obj->next_seq), &seq) != 0 && seq == 0)
                flag = 0;
        }
        if (flag == 0)
            return;

        rate = 7;
        if (g_hero.state.prev == HERO_STATE_PACK_GLIDE) {
            if (hero_slot_item_id(3) == ITEM_HELI_PACK)
                rate = 0x13;
        }
    }
    if ((unsigned char)(upper_obj->next_seq) != 1)
        anim_start_blended(upper_obj, 1, 0, rate);
    if ((unsigned char)(lower_obj->next_seq) != 1)
        anim_start_blended(lower_obj, 1, 0, rate);
}
