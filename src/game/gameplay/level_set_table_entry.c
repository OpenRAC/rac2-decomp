#include "include_asm.h"
#include "names.h"
typedef struct { int update_func; int draw_func; } Pair;
typedef struct { char pad[0x7390]; Pair pair[2]; } State;
extern char *g_resident_data_base[] __attribute__((sda));
/* Installs an update function and a draw function in slot 0 or 1 of a callback table in the
   resident data. Returns 0 if the resident data is not loaded or the slot is out of range,
   otherwise 1. */
int level_set_table_entry(int update_func, int draw_func, int slot)
{
    if (g_resident_data_base[0] != 0 && (unsigned int)slot < 2) {
        State *state = (State *)(g_resident_data_base[0] + 0x38000);
        state->pair[slot].update_func = update_func;
        state->pair[slot].draw_func = draw_func;
        return 1;
    }
    return 0;
}
