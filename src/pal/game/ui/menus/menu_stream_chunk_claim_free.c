#include "common.h"
#include "game/math.h"
#include "game/ui.h"
/* menu_stream_chunk_claim_free_pal, the PAL copy of menu_stream_chunk_claim_free: the same C, without the first of the two menu_stream_chunk_get_size calls. */

typedef struct {
    int key;
    int flags;
} MenuStreamChunkSlot;

extern MenuStreamChunkSlot g_menu_chunk_table[] __attribute__((sda));

int menu_stream_chunk_claim_free_pal(int mode)
{
    int i;
    int size;

    for (i = 0; i < 5; i++) {
        if ((mode ? g_menu_chunk_table[i].flags ^ 1 : g_menu_chunk_table[i].flags) & 1)
            continue;
        if (g_menu_chunk_table[i].key == 0)
            continue;
        if (g_menu_chunk_table[i].flags & 2)
            continue;
        g_menu_chunk_table[i].flags |= 2;
        size = menu_stream_chunk_get_size(g_menu_chunk_table[i].key);
        FastMemSet((void *)g_menu_chunk_table[i].key, 0xDEADBEEF, size);
        return g_menu_chunk_table[i].key;
    }
    return 0;
}
