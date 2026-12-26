#include "common.h"
#include "structs/ui_pal.h"

typedef struct { int a; int b; } Pair;
typedef struct { char pad[0x7AC8]; Pair pair[2]; } State;
extern UiState *g_ui __attribute__((sda));
/* Clears entry 0 or 1 of the level object table. */
void level_clear_table_entry_pal(int index)
{
    if ((unsigned int)index < 2) {
        State *s = (State *)&g_ui->hud.hud.meter.experience.width;
        s->pair[index].a = 0;
        s->pair[index].b = 0;
    }
}
