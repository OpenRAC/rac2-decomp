#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"

extern char *g_moby_list_head_l08;
extern float g_creature_activate_distance __attribute__((sda));

/* Marks nearby sandfly and dune monster mobys so they are drawn or updated, and widens their range to cover this object. */
void moby_mark_nearby_creatures_active(char *actor)
{
    Moby *item = g_moby_list_head_l08;
    for (; item != 0; item = item->next) {
        int kind = item->oclass;
        if (kind == 0x942 || kind == 0x962 || kind == MOBY_CLASS_MUTANT_SANDFLY || kind == MOBY_CLASS_DESERT_DUNE_MONSTER) {
            float distance = vec_distance_xy(actor + 0x10, item->position);
            if (distance < g_creature_activate_distance) {
                item->command |= 2;
                if ((float)item->update_dist < distance)
                    item->update_dist = FloatToInt(distance + 5.0f);
                if ((float)item->draw_dist < distance)
                    item->draw_dist = FloatToInt(distance + 5.0f);
            }
        }
    }
}
