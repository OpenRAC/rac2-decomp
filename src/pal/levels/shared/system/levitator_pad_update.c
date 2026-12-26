#include "common.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/camera.h"
#include "vector_math.h"

#include "pvars/levitator_pad.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern unsigned char g_cheats[] __attribute__((sda));
extern int hero_l11_set_move_state_pal(int, int);

/* State 0 opens the trigger; state 1 reacts to the hero being on the object, or being in state
 * 0x82 inside its cuboid. Then pulses the object's colour, in the channel the flag selects. */
void levitator_l11_pad_update_pal(Moby *obj)
{
    LevitatorPadVars *rig = obj->pvars;
    Hero *hero;
    Hero *other;
    int word, level, glow;
    float turn, pulse;

    switch (obj->state) {
    case 0:
        obj->flags |= MOBY_GLOWS;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (flag_set_first_pending(obj) != 0) {
            word = rig->cam_lock;
            if (word != -1) {
                cam_lock_entry(word);
                rig->cam_lock = -1;
            }
        }
        hero = &g_hero;
        if (hero->ground_moby == obj && hero->grounded_frames != 0) {
            if (g_cheats[0xC0] != 0) {
                ForceClaimNotice(0xC, 0x1349, 1);
                hero->levitator_timer = 0x8;
                turn = rig->turn;
                if (turn != 0.0f)
                    hero->levitator_next_power = turn;
            }
        } else {
            other = &g_hero;
            if (other->state.current == HERO_STATE_LEVITATOR) {
                level = rig->level;
                if (level >= 0 && IsPointInCuboid(&other->motion, level) != 0)
                    hero_l11_set_move_state_pal(HERO_STATE_FALL, 1);
            }
        }
        break;
    }
    if (obj->in_view != 0) {
        pulse = FastAddRotations(rig->pulse, 0.12566373f);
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


