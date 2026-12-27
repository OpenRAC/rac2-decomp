#include "common.h"
#include "structs/path.h"
#include "game/gameplay.h"

extern LevelPath *g_paths_l09[];

/* Looks up the entry for an index in the level table and checks it against the object. Returns 0 if there is no entry. */
int path_check_entry_for_moby_pal(char *object, int index)
{
    LevelPath *entry;

    if (index == -1)
        return 0;
    entry = (unsigned int)g_paths_l09[index];
    if (entry == 0)
        return 0;
    return path_follow_nodes(object, (unsigned int)entry);
}
