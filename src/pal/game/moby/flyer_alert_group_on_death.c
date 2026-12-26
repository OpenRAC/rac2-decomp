#include "common.h"
#include "pal_units.h"
#include "pvars/path_walker.h"
#include "game/math.h"


void gfx_call_sync_helper(void);

/* Called when the enemy dies: wakes up its group mates (PAL build). */
void flyer_alert_group_on_death_pal(void)
{
  flyer_alert_group();
  return;
}


#include "structs/moby.h"
extern void moby_wobble(float, float, char *, char *, float, char *);
extern void flyer_tick_timers(char *);
extern void gfx_update_color_fade_pal(char *, char *);
extern void moby_bob(char *, float, float, char *, float, char *);
extern void moby_wobble(float, float, char *, char *, float, char *);
extern void gfx_update_color_fade_pal(char *, char *);

/* Counts down the flying enemy's timers and steps its wrapped angle offsets (PAL: 50 Hz timings). */
void flyer_tick_timers_pal(Moby *object)
{
    PathWalkerVars *data = object->pvars;
    gfx_update_color_fade_pal(object, (char *)data + 0x50);
    FastDecTimer(&data->call_delay);
    if (FastDecTimer(&data->idle_frames)) {
        moby_bob(object, 0.1f, PAL_SPEED(DEG(5)), &data->bob_phase, -1.0f, &data->bob_offset);
        moby_wobble(DEG(8), PAL_SPEED(PER_SEC(DEG(90))), object, &data->wobble_phase, PAL_SPEED(PER_SEC(DEG(90))), &data->wobble_turn);
    }
    if (object->state_time <= 65534)
        object->state_time++;
}
