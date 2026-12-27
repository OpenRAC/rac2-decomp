#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "globals/recorded_moby_classes.h"

extern int hero_set_move_state_l00_pal(int, int);

/* The state byte at +0x20 drives the work: state 0 clears the flag at +0x30 and moves the
 * object to state 1, state 1 walks the sixty-four entries of the table at +0x68 in two
 * halves of thirty-two, and any other state does nothing.  g_hero.motion.pos is the pointer the
 * entry test hands to IsPointInCuboid, and the map selection block g_hero sits 0x80
 * before it. */
void trigger_list_check_hero_pal(Moby *moby)
{
    RecordedMobyClasses *table = moby->pvars;
    int *second_half;
    Hero *hero_state;
    int i;
    int j;
    int cuboid;

    switch (moby->state) {
    case 0:
        moby->state = 1;
        moby->update_dist = 0xFF;
        break;
    case 1:
        second_half = table->entries + 32;
        for (i = 0; i < 32; i++) {
            cuboid = table->entries[i];
            if (cuboid < 0)
                continue;
            if (IsPointInCuboid(g_hero.motion.pos, cuboid) == 0)
                continue;
            if (table->count != 0) {
                g_hero.glide_boost = 0.25f;
                continue;
            }
            hero_state = (unsigned char *)g_hero.motion.pos - 0x80;
            if (hero_state->vehicle_mode != 0) {
                FadeToBlack(8);
                hero_record_play_counters();
            } else if (hero_state->state.current != HERO_STATE_FATAL_FALL) {
                hero_set_move_state_l00_pal(0x74, 1);
            }
        }
        for (j = 0; j < 32; j++) {
            cuboid = second_half[j];
            if (cuboid < 0)
                continue;
            if (IsPointInCuboid(g_hero.motion.pos, cuboid) == 0)
                continue;
            FadeToBlack(8);
            hero_record_play_counters();
        }
        break;
    }
}
