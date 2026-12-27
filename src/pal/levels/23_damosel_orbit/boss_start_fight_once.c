#include "common.h"
#include "structs/moby.h"
#include "pal_frames.h"
#include "structs/hero.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/moby.h"

extern Moby *g_mothership_boss_moby __attribute__((sda));
extern s32 g_boss_fight_timer;
extern s32 g_boss_fight_start_value __attribute__((sda));

/* publishes the boot stamp once, seeding the shared boss first */
void boss_start_fight_once_pal(void) {
    if (g_boss_fight_timer == 0) {
        Moby *state = g_mothership_boss_moby;

        if ((unsigned char *)state != 0) {
            PlayMobySound(0x10, 0, state);
        }
    }
    g_boss_fight_timer = PAL_FRAMES(g_boss_fight_start_value);
}
