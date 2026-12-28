#include "common.h"
#include "enums/progress_flag.h"
#include "structs/impact.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/mothership.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/save.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/render.h"

extern void level_store_value_pair_kr(int, void *);

/* Level 23 globals the retail code reaches through $gp. */
extern Moby *g_mothership_boss_moby __attribute__((sda));

extern int g_boss_part_age_counter __attribute__((sda));

extern u8 g_game_flag_table[];

/* Releases the five slot objects and the level object, then raises three flags. The flags are
 * written through a pointer set after the calls, as retail's `lui`/`addiu` base with the 0x88 and
 * 0xA1 displacements; written as g_game_flag_table[PROGRESS_MOTHERSHIP_REWARD] and [0x88], the high half is hoisted into a
 * saved register (160 bytes). */
/* Removes the boss parts and boss object, then marks the fight as finished. */
void mothership_destroy_parts_kr(void) {
    char **p = (char **)(((Moby *)(u8 *)g_mothership_boss_moby)->pvars + 0x358);
    u8 *flags;
    int i;

    for (i = 4; i >= 0; i--) {
        if (*p != 0) {
            DeleteMoby(*p);
            *p = 0;
        }
        p++;
    }
    if (g_mothership_boss_moby != 0) {
        level_store_value_pair_kr(0, 0);
        level_leave_orbit();
        DeleteMoby(g_mothership_boss_moby);
        g_mothership_boss_moby = 0;
    }
    flags = g_game_flag_table;
    g_boss_part_age_counter = 1;
    flags[PROGRESS_MOTHERSHIP_REWARD] = 1;
    flags[PROGRESS_MOTHERSHIP_DEFEATED] = 1;
}
