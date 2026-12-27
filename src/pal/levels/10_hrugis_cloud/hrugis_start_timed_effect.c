#include "common.h"
#include "structs/flight_motion.h"
#include "pvars/mission_target.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/audio.h"
#include "vector_math.h"

extern void SpawnSpaceProjectile(u8 *arg0, u32 flags, s32 a, s32 b, s32 c, s32 d, s32 e,
                          f32 f0, f32 f1, f32 f2, f32 f3);

/* arms one timed effect slot and records it in the state word, skipping out while the
   object is inactive */
void hrugis_start_timed_effect_pal(Moby *moby) {
    MissionTargetVars *state = moby->pvars;
    FlightMotion *motion = moby_get_motion_data(moby);
    if ((unsigned char *)motion == 0) return;
    if ((s32)motion->target == 0) return;
    if (state->sound != 0) return;
    SpawnSpaceProjectile(moby, 0x60000080, 1, 0, 0, -1, 0, 0.8f, 2.0f, 1.0f, 1.3f);
    if (math_random_int_below(3) != 0) {
        snd_play_from_class_bank(1, 0, moby, 0xF8E);
    }
    state->sound = 0x19;
}
