#include "names.h"
/* KEPT: built with -g (config/cflags.txt), whose line labels change the code. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/audio.h"
#include "game/hero.h"


extern Moby *g_nearby_mobys_l00[];
extern void part_spawn_spark_pairs_l00_pal(void *position, int count);

/* Returns the kind of a moby's class, or 0 when it has none. */
static __inline__ int moby_kind(Moby *moby)
{
    MobyClass *pclass;
    return moby != 0 && (pclass = moby->pclass) != 0
        ? pclass->type : 0;
}

/* Plays a sound once, then throws four pairs of sparks near each of the first count targets whose kind is 5 or 9. */
void part_emit_effects_at_nearby_mobys_pal(void *source, int count)
{
    float position[4] __attribute__((aligned(16)));
    Moby **target;
    int kind;
    int targets_left;

    if (count != 0) {
        if (g_hero.wrench_hit_latch == 0) {
            PlayMobySound(1, 0, source);
            g_hero.wrench_hit_latch = 1;
        }
        if (count > 0) {
            targets_left = count;
            target = g_nearby_mobys_l00;
            do {
                kind = moby_kind(*target);
                if (kind == 5 || kind == 9) {
                    qcopy(position, (*target)->position);
                    hero_apply_mode_transform_reversed(position, position, 0.5f);
                    part_spawn_spark_pairs_l00_pal(position, 4);
                }
                targets_left--;
                target++;
            } while (targets_left != 0);
        }
    }
}
