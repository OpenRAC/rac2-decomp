#include "include_asm.h"
#include "names.h"
/* Returns the index of the selector entry whose key matches, or -1. */
typedef struct { int unk00; int key; int unk08; int unk0C; } SelectorEntry;

typedef struct { char pad00[0x2C]; int count; } SelectorCount;

extern SelectorCount g_subtitle_find_header;
extern SelectorEntry *g_subtitle_find_entries __attribute__((sda));

/* Returns the index of the first selector entry whose key equals `key` (used to look up
   localized strings), or -1 when there is none. */
int Help_FindIndex(int key)
{
    int found = -1;
    int i;

    for (i = 0; i < g_subtitle_find_header.count; i++) {
        if (g_subtitle_find_entries[i].key == key) {
            found = i;
            break;
        }
    }
    return found;
}
