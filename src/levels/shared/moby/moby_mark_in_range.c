#include "common.h"
#include "structs/moby.h"

extern char *g_moby_list_cursor;
extern float g_creature_activate_distance __attribute__((sda));
extern float vec_distance_xy(void *, void *);
extern int FloatToInt(float);

/* Same body as func_L08_003C63F0, with this function's own callees. */
extern float g_moby_mark_range_distance __attribute__((sda));
/* Marks nearby objects of four classes as in range of the actor and grows their stored range values. */
void moby_mark_in_range(Moby *actor)
{
    Moby *item = g_moby_list_cursor;
    for (; item != 0; item = item->next) {
        int kind = item->oclass;
        if (kind == 0x942 /* moby class 2370 */ || kind == 0x962 /* moby class 2402 */ || kind == MOBY_CLASS_MUTANT_SANDFLY || kind == MOBY_CLASS_DESERT_DUNE_MONSTER) {
            float distance = vec_distance_xy(actor->position, item->position);
            if (distance < g_moby_mark_range_distance) {
                item->command |= 2;
                if ((float)item->update_dist < distance)
                    item->update_dist = FloatToInt(distance + 5.0f);
                if ((float)item->draw_dist < distance)
                    item->draw_dist = FloatToInt(distance + 5.0f);
            }
        }
    }
}
