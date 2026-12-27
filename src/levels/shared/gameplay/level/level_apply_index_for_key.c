#include "common.h"
#include "game/hero.h"
/* Keep the key lookup as a canonical call rather than inlining its level copy. */
extern int level_find_key_in_pair_table(int key);

/* Looks up the table index for a key and then acts on that index. */
void level_apply_index_for_key(struct Moby *key)
{
    level_mark_table_entry_used(level_find_key_in_pair_table(key));
}
