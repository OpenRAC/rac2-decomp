#include "common.h"
#include "vector_math.h"

extern u8 g_music_stream_state[];
extern u8 g_hero[];
extern void hero_restart_in_mode(int a0, int a1, void *a2);

/* Per-frame update for moby class 637: when the player is close, it starts an effect on this object. */
void proximity_effect_update_pal(u8 *moby) {
    if (g_hero[0x22B4] != 0) return;
    if (fast_vec_dist(g_hero + 0x80, moby + 0x10) < 4.0f) {
        hero_restart_in_mode(2, 0x56, moby);
    }
}
