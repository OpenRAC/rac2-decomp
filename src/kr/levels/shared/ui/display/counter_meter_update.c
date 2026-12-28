#include "common.h"
#include "pvars/counter_meter.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern int ui_set_hook_kr(int value_a, int value_b, unsigned int index);

/* the object last armed, the frame counter and the mode word */
extern u8 *g_counter_meter_current __attribute__((sda));
extern s32 g_level_frame_count_l08;
extern s32 g_current_game_mode_l08;

/* Keeps a counter meter object (moby class 2547) next to the hero, showing a count that
   climbs or falls one step at a time. */
/* Follows the hero; every tenth frame steps the shown count towards the live count, and hands
   the meter its update routine while there is anything to show. */
void counter_meter_update_kr(Moby *meter)
{
    CounterMeterVars *vars = meter->pvars;
    s32 live_count;
    s32 shown_count;

    qcopy(meter->position, g_hero.motion.pos);
    live_count = count_crystals_or_moonstones();
    if (meter->state == 0) {
        meter->state = 1;
        vars->live_count = live_count;
        vars->unk_04 = 0;
        meter->update_dist = 0xFF;
        g_counter_meter_current = meter;
    }
    if (g_level_frame_count_l08 % 10 == 0) {
        shown_count = vars->live_count;
        if (shown_count < live_count) {
            vars->unk_04 = 0;
            vars->live_count = shown_count + 1;
        } else if (live_count < shown_count) {
            vars->live_count = shown_count - 1;
        }
    }
    if (live_count > 0 && g_current_game_mode_l08 != 2 && (meter->state == 1 || meter->state == 2)) {
        meter->state = 2;
        ui_set_hook_kr(0, counter_meter_draw, 2);
        return;
    }
    if ((live_count <= 0 || g_current_game_mode_l08 == 2) && meter->state == 2) {
        ui_set_hook_kr(0, 0, 2);
        meter->state = 1;
    }
}
