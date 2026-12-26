#include "common.h"
#include "structs/moby.h"

extern void part_draw_spinning_billboard_pair(void *, void *, int, float);

/* Draws a spinning billboard pair on the effect while the object is in state 2 or 3. */
void moby_update_attached_effect_by_state_pal(Moby *object)
{
    char *data = object->pvars;
    unsigned int mode = object->state;
    if (mode - 2 < 2 && *(int *)(data + 0x40) != 0)
        part_draw_spinning_billboard_pair(data + 0x10, data + 0x20, 0, 1.0f);
}

