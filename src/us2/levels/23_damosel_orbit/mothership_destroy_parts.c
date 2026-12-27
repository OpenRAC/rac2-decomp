#include "common.h"
#include "enums/progress_flag.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/save.h"
extern char *g_mothership_boss_moby __attribute__((sda));
extern int g_boss_part_age_counter __attribute__((sda));
extern u8 g_game_flag_table[];

/* Releases the five slot objects and the level object, then raises three flags. The flags are
 * written through a pointer set after the calls, as retail's `lui`/`addiu` base with the 0x88 and
 * 0xA1 displacements; written as g_game_flag_table[PROGRESS_MOTHERSHIP_REWARD] and [0x88], the high half is hoisted into a
 * saved register (160 bytes). */
void mothership_destroy_parts_us2(void) {
    char **p = (char **)(*(char **)(g_mothership_boss_moby + 0x68) + 0x358);
    unsigned char *flags;
    int i;

    for (i = 4; i >= 0; i--) {
        if (*p != 0) {
            DeleteMoby(*p);
            *p = 0;
        }
        p++;
    }
    if (g_mothership_boss_moby != 0) {
        level_store_value_pair(0, 0);
        level_set_dependent_value();
        DeleteMoby(g_mothership_boss_moby);
        g_mothership_boss_moby = 0;
    }
    flags = (unsigned char *)&g_game_flag_table;
    g_boss_part_age_counter = 1;
    flags[PROGRESS_MOTHERSHIP_REWARD] = 1;
    flags[PROGRESS_MOTHERSHIP_DEFEATED] = 1;
}
