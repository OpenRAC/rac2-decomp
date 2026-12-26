#include "common.h"
#include "units.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/camera.h"
#include "vector_math.h"

#include "pvars/levitator_pad.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern unsigned char g_cheats[] __attribute__((sda));
extern int hero_l11_set_move_state_us2(int, int);

/* State 0 opens the trigger; state 1 reacts to the hero being on the object, or being in state
 * 0x82 inside its cuboid. Then pulses the object's colour, in the channel the flag selects. */
void levitator_l11_pad_update_us2(Moby *moby)
{
    LevitatorPadVars *vars = moby->pvars;
    int camera_entry, cuboid_index, glow_alpha;
    float turn_rate, pulse;

    switch (moby->state) {
    case 0:
        moby->flags |= MOBY_GLOWS;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (flag_set_first_pending(moby) != 0) {
            camera_entry = vars->cam_lock;
            if (camera_entry != -1) {
                cam_lock_entry(camera_entry);
                vars->cam_lock = -1;
            }
        }
        if (g_hero.ground_moby == moby && g_hero.grounded_frames != 0) {
            if (g_cheats[0xC0] != 0) {
                ForceClaimNotice(0xC, 0x1349, 1);
                g_hero.levitator_timer = 0xA;
                turn_rate = vars->turn;
                if (turn_rate != 0.0f)
                    g_hero.levitator_next_power = turn_rate;
            }
        } else {
            if (g_hero.state.current == HERO_STATE_LEVITATOR) {
                cuboid_index = vars->level;
                if (cuboid_index >= 0 && IsPointInCuboid(&g_hero.motion, cuboid_index) != 0)
                    hero_l11_set_move_state_us2(HERO_STATE_FALL, 1);
            }
        }
        break;
    }
    if (moby->in_view != 0) {
        pulse = FastAddRotations(vars->pulse, PER_SEC(DEG(360)));
        vars->pulse = pulse;
        glow_alpha = FloatToInt(FastSin(pulse) * 128.0f);
        if (glow_alpha > 0x80)
            glow_alpha = 0x80;
        else if (glow_alpha < 0x20)
            glow_alpha = 0x20;
        if (g_cheats[0xC0] != 0)
            moby->glow_color = (glow_alpha << 8) | 0x80000000;
        else
            moby->glow_color = glow_alpha | 0x80000000;
    }
}
