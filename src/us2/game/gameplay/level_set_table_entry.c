#include "common.h"
#include "structs/ui_us2.h"

typedef struct { int a; int b; } Pair;
typedef struct { char pad[0x7A18]; Pair pair[2]; } State;
extern UiState *g_ui[] __attribute__((sda));
/* Stores two values in entry 0 or 1 of the level object table. Returns 1 on success. */
int level_set_table_entry_us2(int first, int second, int index)
{
    if (g_ui[0] != 0 && (unsigned int)index < 2) {
        State *entry_table = (State *)&g_ui[0]->hud.hud.meter.experience.width;
        entry_table->pair[index].a = first;
        entry_table->pair[index].b = second;
        return 1;
    }
    return 0;
}
