#include "common.h"
#include "structs/draw.h"
#include "game/render.h"
/* Looks the object up in the 0x30 five-word entries at +0x4B40 of D_0014FB540; when it is
   there and g_menu_toc_pending_entry is -1, calls VU1_syncChain(1) and hands the object, the short at
   g_load_entry_index and the argument to load_cached_moby_class. Returns 0 only when the entry is found but
   the word is not -1. */
typedef struct { char gap[0x4B40]; int entries[0x30 * 5]; } TocBase;

extern TocBase D_0014FB540;

extern int g_menu_toc_pending_entry __attribute__((sda));

extern short g_load_entry_index[];


extern void load_cached_moby_class(int, int, int);

/* Loads a cached moby class that is listed in the table of contents, unless another entry is
   pending. Returns 0 only when the class is listed and something is pending. */
int menu_try_start_toc_entry(int class_id, int argument)
{
    int i;

    for (i = 0; i < 0x30; i++) {
        if (D_0014FB540.entries[i * 5] == class_id)
            break;
    }
    if (i == 0x30)
        return 1;
    if (g_menu_toc_pending_entry != -1)
        return 0;
    VU1_syncChain(CHAIN_END);
    load_cached_moby_class(class_id, g_load_entry_index[0], argument);
    return 1;
}
