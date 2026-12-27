#include "common.h"
#include "units.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/camera.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/hero.h"
extern unsigned char g_cheats[] __attribute__((sda));
extern int hero_set_move_state_l13_us2(int, int);

/* State 0 opens the trigger; state 1 reacts to the hero being on the object, or being in state
 * 0x82 inside its cuboid. Then pulses the object's colour, in the channel the flag selects. */
void l13_pulse_trigger_update_us2(Moby *moby)
{
    char *rig = moby->pvars;
    int word, level, glow;
    float turn, pulse;

    switch (moby->state) {
    case 0:
        moby->flags |= MOBY_GLOWS;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (flag_set_first_pending(moby) != 0) {
            word = *(int *)rig;
            if (word != -1) {
                cam_lock_entry(word);
                *(int *)rig = -1;
            }
        }
        if (g_hero.ground_moby == moby && g_hero.grounded_frames != 0) {
            if (g_cheats[0xC0] != 0) {
                ForceClaimNotice(0xC, 0x1349, 1);
                g_hero.levitator_timer = 0xA;
                turn = *(float *)(rig + 0xC);
                if (turn != 0.0f)
                    g_hero.levitator_next_power = turn;
            }
        } else {
            if (g_hero.state.current == HERO_STATE_LEVITATOR) {
                level = *(int *)(rig + 8);
                if (level >= 0 && IsPointInCuboid(&g_hero.motion, level) != 0)
                    hero_set_move_state_l13_us2(HERO_STATE_FALL, 1);
            }
        }
        break;
    }
    if (moby->in_view != 0) {
        pulse = FastAddRotations(*(float *)(rig + 4), PER_SEC(DEG(360)));
        *(float *)(rig + 4) = pulse;
        glow = FloatToInt(FastSin(pulse) * 128.0f);
        if (glow > 0x80)
            glow = 0x80;
        else if (glow < 0x20)
            glow = 0x20;
        if (g_cheats[0xC0] != 0)
            moby->glow_color = (glow << 8) | 0x80000000;
        else
            moby->glow_color = glow | 0x80000000;
    }
}
