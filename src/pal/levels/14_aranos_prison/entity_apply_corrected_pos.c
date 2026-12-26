#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
typedef int TI128 __attribute__((mode(TI)));
extern void moby_set_state(char *, int, int);
extern int route_check_points(int, char *, char *);

/* hands an active entity a corrected world position: when its state check passes, switches it
   to state 7 and copies the position into its state block */
void entity_apply_corrected_pos_pal(Moby *entity, char *position)
{
    char *state;

    if (entity->behavior != 1)
        return;
    state = entity->pvars;
    if (entity->state == 7)
        return;
    if (route_check_points(*(s32 *)(state + 0x220), entity->position, position) == 0)
        return;
    moby_set_state(entity, 7, -1);
    *(s32 *)(state + 0x37C) = 0x32;
    *(TI128 *)(state + 0x340) = *(TI128 *)position;
}
