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

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 pulse;
    /* 0x08 */ s32 level;
    /* 0x0C */ f32 turn;
} L13PulseTriggerVars;

/* State 0 opens the trigger; state 1 reacts to the hero being on the object, or being in state
 * 0x82 inside its cuboid. Then pulses the object's colour, in the channel the flag selects. */
void l13_pulse_trigger_update_us2(Moby *moby)
{
    L13PulseTriggerVars *rig = moby->pvars;
    int word, level, glow;
    float turn, pulse;

    switch (moby->state) {
    case 0:
        moby->flags |= MOBY_GLOWS;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_enters_state(moby) != 0) {
            word = *(int *)rig;
            if (word != -1) {
                cam_start_path(word);
                *(int *)rig = -1;
            }
        }
        if (g_hero.ground_moby == moby && g_hero.grounded_frames != 0) {
            if (g_cheats[0xC0] != 0) {
                ForceClaimNotice(0xC, 0x1349, 1);
                g_hero.levitator_timer = 0xA;
                turn = rig->turn;
                if (turn != 0.0f)
                    g_hero.levitator_next_power = turn;
            }
        } else {
            if (g_hero.state.current == HERO_STATE_LEVITATOR) {
                level = rig->level;
                if (level >= 0 && IsPointInCuboid(&g_hero.motion, level) != 0)
                    hero_set_move_state_l13_us2(HERO_STATE_FALL, 1);
            }
        }
        break;
    }
    if (moby->in_view != 0) {
        pulse = FastAddRotations(rig->pulse, PER_SEC(DEG(360)));
        rig->pulse = pulse;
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
