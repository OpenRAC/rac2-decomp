#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AranosEntityApplyVars {
    /* 0x00 */ u8 pad_00[0x220];
    /* 0x220 */ s32 pool_index;
    /* 0x224 */ u8 pad_224[0x158];
    /* 0x37C */ s32 unk_37C;
} AranosEntityApplyVars;

typedef int TI128 __attribute__((mode(TI)));
extern void moby_set_state(char *, int, int);
extern int route_check_points(int, char *, char *);

/* hands an active entity a corrected world position: when its state check passes, switches it
   to state 7 and copies the position into its state block */
void entity_apply_corrected_pos_pal(Moby *entity, char *position)
{
    AranosEntityApplyVars *state;

    if (entity->behavior != 1)
        return;
    state = entity->pvars;
    if (entity->state == 7)
        return;
    if (route_check_points(state->pool_index, entity->position, position) == 0)
        return;
    moby_set_state(entity, 7, -1);
    state->unk_37C = 0x32;
    *(TI128 *)((char *)state + 0x340) = *(TI128 *)position;
}
