#include "common.h"
#include "moby_classes.h"
#include "pal_frames.h"

#include "pvars/hrugis_cloud_boss.h"
#include "structs/moby.h"
#include "game/audio.h"
#include "vector_math.h"

#define NULL 0
extern void *moby_get_flight_motion();
extern void SpawnSpaceProjectile(s8 *, s32, s32, f32, s32, f32, f32, f32, s32, s32, Moby *);

/* Plays the carried flash on the boss when its timer has run out, then sets a new random timer (PAL copy of hrugis_play_carried_flash, 50 Hz timings). */
void hrugis_play_carried_flash_pal(Moby *moby) {
    HrugisCloudBossVars *vars;
    s8 *target;

    vars = moby->pvars;
    target = (s8 *)moby_get_flight_motion();
    if (target != NULL && *(s32 *)(target + 0x120) != 0 && vars->fire_delay == 0) {
        snd_play_from_class_bank(0, 0, moby, MOBY_CLASS_HANGING_OBJECT);
        SpawnSpaceProjectile(moby, 0x6000FF00, 1, 0.5f, 0, 2.0f, 0.9f, 1.3f, 0x1E, 2, vars->list_2C0);
        SpawnSpaceProjectile(moby, 0x6000FF00, 1, 0.5f, 0, 2.0f, 0.9f, 1.3f, 0x1E, 2, vars->list_2C4);
        vars->fire_delay = PAL_FRAMES(math_random_int_range(0x32, 0x78));
    }
}
