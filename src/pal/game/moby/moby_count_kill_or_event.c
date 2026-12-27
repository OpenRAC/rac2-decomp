#include "common.h"
#include "structs/moby.h"
#include "game/save.h"
#include "globals/player_stats.h"

extern short g_monsterpedia_entries[64][12];
extern PlayerStats g_player_stats __attribute__((section(".sdata")));
extern int g_arena_challenge_index;
extern unsigned short g_kill_event_counts[][2];

/* Finds the row of g_monsterpedia_entries whose first four ids hold the object's id at +0xAA,
   then counts it in column `type` of g_kill_event_counts (capped at 9999). */
void moby_count_kill_or_event_pal(Moby *moby, int type)
{
    int found = -1, i, j;
    int id = moby->oclass;

    for (i = 0; i < 64; i++) {
        for (j = 0; j < 4; j++) {
            if (id == g_monsterpedia_entries[i][j]) {
                found = i;
                break;
            }
        }
        if (found != -1) goto found_it;
    }
    if (found == -1) return;
found_it:
    if (g_player_stats.challenge_mode_count && g_arena_challenge_index == -1 && g_player_stats.multiplier < 20) {
        g_player_stats.multiplier_kills++;
        if (g_player_stats.multiplier_kills * 2 >= g_player_stats.multiplier) {
            level_forward_value(150);
            g_player_stats.multiplier_kills = 0;
            g_player_stats.multiplier++;
        }
    }
    if (type == 0) {
        if (g_kill_event_counts[found][0] < 9999) g_kill_event_counts[found][0]++;
    } else if (type == 1) {
        if (g_kill_event_counts[found][1] < 9999) g_kill_event_counts[found][1]++;
    }
}
