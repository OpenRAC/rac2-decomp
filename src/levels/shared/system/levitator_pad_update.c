#include "common.h"
#include "enums/text_id.h"
#include "units.h"
#include "pvars/levitator_pad.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/camera.h"
#include "game/hero.h"

/* Read at +0xC0: a symbol-plus-offset address stays one two-instruction macro load, which reorg
 * cannot move into a branch delay slot. */
extern unsigned char g_cheats[] __attribute__((sda));

/* Per-frame update of the Levitator Pad (moby class 2274). */
/* State 0 opens the trigger; state 1 reacts to the hero being on the object, or being in state
 * 0x82 inside its cuboid. Then pulses the object's colour, in the channel the flag selects. */
void levitator_pad_update_l11(Moby *obj)
{
    LevitatorPadVars *rig = obj->pvars;
    int word, level, glow;
    float turn, pulse;

    switch (obj->state) {
    case 0:
        obj->flags |= MOBY_GLOWS;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (moby_enters_state(obj) != 0) {
            word = rig->cam_lock;
            if (word != -1) {
                cam_start_path(word);
                rig->cam_lock = -1;
            }
        }
        if (g_hero.ground_moby == obj && g_hero.grounded_frames != 0) {
            if (g_cheats[0xC0] != 0) {
                ForceClaimNotice(0xC, TEXT_PRESS_AND_HOLD_TO_LAUNCH_THE_LEVITATOR, 1);
                g_hero.levitator_timer = 0xA;
                turn = rig->turn;
                if (turn != 0.0f)
                    g_hero.levitator_next_power = turn;
            }
        } else {
            if (g_hero.state.current == HERO_STATE_LEVITATOR) {
                level = rig->level;
                if (level >= 0 && IsPointInCuboid(&g_hero.motion, level) != 0)
                    hero_set_move_state_l11(HERO_STATE_FALL, 1);
            }
        }
        break;
    }
    if (obj->in_view != 0) {
        pulse = FastAddRotations(rig->pulse, PER_SEC(DEG(360)));
        rig->pulse = pulse;
        glow = FloatToInt(FastSin(pulse) * 128.0f);
        if (glow > 0x80)
            glow = 0x80;
        else if (glow < 0x20)
            glow = 0x20;
        if (g_cheats[0xC0] != 0)
            obj->glow_color = (glow << 8) | 0x80000000;
        else
            obj->glow_color = glow | 0x80000000;
    }
}
