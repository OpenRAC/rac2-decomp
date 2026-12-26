#include "common.h"
#include "structs/hero.h"
#include "vector_math.h"

extern u8 g_music_stream_state[];
extern void hero_restart_in_mode(int a0, int a1, void *a2);

/* Per-frame update for moby class 637: when the player is close, it starts an effect on this object. */
void proximity_effect_update_pal(u8 *moby) {
    if (g_hero.vehicle_mode != HERO_AS_RATCHET) return;
    if (fast_vec_dist(g_hero.motion.pos, moby + 0x10) < 4.0f) {
        hero_restart_in_mode(2, 0x56, moby);
    }
}
