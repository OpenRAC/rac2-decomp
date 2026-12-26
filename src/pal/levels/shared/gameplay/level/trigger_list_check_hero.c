#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/hero.h"

typedef struct {
    int entries[64];     
    int count;           
} Table;
extern Table g_recorded_moby_classes;
extern void ref_L13_0038C1B8_00(int, int);

/* The state byte at +0x20 drives the work: state 0 clears the flag at +0x30 and moves the
 * object to state 1, state 1 walks the sixty-four entries of the table at +0x68 in two
 * halves of thirty-two, and any other state does nothing.  g_hero.motion.pos is the pointer the
 * entry test hands to IsPointInCuboid, and the map selection block g_hero sits 0x80
 * before it. */
void trigger_list_check_hero_pal(Moby *obj)
{
    Table *table = obj->pvars;
    int *second_half;
    Hero *hero_state;
    Hero *hero_base;
    int i;
    int j;
    int entry;

    switch (obj->state) {
    case 0:
        obj->state = 1;
        obj->update_dist = 0xFF;
        break;
    case 1:
        hero_state = &g_hero;
        second_half = table->entries + 32;
        for (i = 0; i < 32; i++) {
            entry = table->entries[i];
            if (entry < 0)
                continue;
            if (IsPointInCuboid(g_hero.motion.pos, entry) == 0)
                continue;
            if (table->count != 0) {
                hero_state->glide_boost = 0.25f;
                continue;
            }
            hero_base = (unsigned char *)(g_hero.motion.pos) - 0x80;
            if ((hero_base->vehicle_mode) != 0) {
                FadeToBlack(8);
                hero_record_play_counters();
            } else if (hero_base->state.current != HERO_STATE_FATAL_FALL) {
                ref_L13_0038C1B8_00(0x74, 1);
            }
        }
        for (j = 0; j < 32; j++) {
            entry = second_half[j];
            if (entry < 0)
                continue;
            if (IsPointInCuboid(g_hero.motion.pos, entry) == 0)
                continue;
            FadeToBlack(8);
            hero_record_play_counters();
        }
        break;
    }
}
