#include "common.h"
#include "structs/ui_pal.h"

typedef struct { int a; int b; } Pair;
typedef struct { char pad[0x7AC8]; Pair pair[2]; } State;
extern UiState *g_ui[] __attribute__((sda));
/* Stores two values in entry 0 or 1 of the level object table. Returns 1 on success. */
int level_set_table_entry_pal(int first, int second, int index)
{
    if (g_ui[0] != 0 && (unsigned int)index < 2) {
        State *state = (State *)&g_ui[0]->hud.hud.meter.experience.width;
        state->pair[index].a = first;
        state->pair[index].b = second;
        return 1;
    }
    return 0;
}
