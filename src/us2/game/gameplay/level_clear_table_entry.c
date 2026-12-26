#include "common.h"
#include "structs/ui_us2.h"

typedef struct { int a; int b; } Pair;
typedef struct { char pad[0x7A18]; Pair pair[2]; } State;
extern UiState *g_ui __attribute__((sda));
/* Clears entry 0 or 1 of the level object table. */
void level_clear_table_entry_us2(int index)
{
    if ((unsigned int)index < 2) {
        State *entry_table = (State *)&g_ui->hud.hud.meter.experience.width;
        entry_table->pair[index].a = 0;
        entry_table->pair[index].b = 0;
    }
}
