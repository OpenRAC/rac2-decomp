#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"

#include "structs/moby.h"
typedef struct {
    int active;
    int timer;
} OozlaCountdown;
extern int g_oozla_intro_timer MACRO_ADDR;
extern float g_breakable_alpha_check_a, g_breakable_alpha_check_b;
extern int g_breakable_count MACRO_ADDR;
extern int g_breakable_active_limit MACRO_ADDR;
extern void part_l01_spawn_ring_of_sparks(void *, int, float, float, float, float);
extern void part_spawn_scaled_bolts_pal(void *, int, float);

/* Breakable object. When something hits it, it breaks into pieces, hides, and removes itself after a short wait (PAL). */
void breakable_l01_object_update_pal(Moby *moby)
{
    OozlaCountdown *countdown = moby->pvars;

    switch (moby->state) {
    case 0: {
        g_oozla_intro_timer++;
        moby->flags |= 0x800;
        moby_set_state(moby, 1, -1);
        break;
    }
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0) && !countdown->active) {
            g_oozla_intro_timer = g_oozla_intro_timer - 1;
            moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = 255;
        break;
    case 2:
        if (moby->in_view && g_breakable_alpha_check_a < 0.9f && g_breakable_alpha_check_b < 0.9f &&
            g_breakable_count < g_breakable_active_limit)
            part_l01_spawn_ring_of_sparks(moby, 15, 1.5f, 6.5f, 1.5f, PAL_SPEED(PER_SEC(4)));
        else
            part_l01_spawn_ring_of_sparks(moby, 6, 1.5f, 6.5f, 1.5f, PAL_SPEED(PER_SEC(4)));
        PlayMobySound(0, 0, moby);
        part_spawn_scaled_bolts_pal(moby, 1, 0.0f);
        moby_l00_spawn_child(moby, 0xF94, 0);
        moby_set_state(moby, 3, -1);
        break;
    case 3:
        if (flag_set_first_pending(moby)) {
            moby->flags |= 1;
            moby->in_view = 0;
            moby->collision = 0;
            countdown->timer = 100;
            g_breakable_count++;
        }
        if (fast_dec_word_timer(&countdown->timer)) {
            g_breakable_count--;
            DeleteMoby(moby);
        }
        break;
    }
}
