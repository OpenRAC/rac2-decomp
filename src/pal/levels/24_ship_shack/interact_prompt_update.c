#include "common.h"
#include "enums/text_id_pal.h"
#include "pal_units.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/save.h"

extern int g_prompt_angle_a __attribute__((sda));
extern int g_prompt_angle_b __attribute__((sda));
extern int g_prompt_hidden_flag;

/* Shows the interact prompt for this object: when the hero is close, facing it and free to act, it claims the notice, and a press of the button starts the request. */
void interact_prompt_update_pal(Moby *moby)
{
    unsigned int permitted;
    int selected;
    float *pathState = moby->pvars;
    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        permitted = 1;
        selected = 0;
        moby_pulse_glow(moby, pathState,
                          g_prompt_angle_a, g_prompt_angle_b, PAL_SPEED(DEG_PER_SEC(150)));
        if (g_hero.state.control_mode && g_hero.state.current != HERO_STATE_STOP) {
            if (g_hero.state.control_mode != HERO_MODE_RUN) permitted = 0;
        }
        if (vec_distance_xy(moby->position, (Vec4f *)g_hero.motion.pos) > 3.0f ||
            math_fabs(g_hero.motion.pos[2] - moby->position[2]) > 0.7f)
            permitted = 0;
        if (FastDiffRots(g_hero.motion.rot[2],
              fast_arc_tan(moby->position[0] - g_hero.motion.pos[0],
                            moby->position[1] - g_hero.motion.pos[1])) > DEG(90))
            permitted = 0;
        if (g_hero.state.current == HERO_STATE_VISIBOMB || g_hero.state.current == HERO_STATE_RIDE) permitted = 0;
        if (permitted) selected = TryClaimNotice(1, TEXT_ACTIVATE_VENDOR, 1) != 0;
        if ((g_pad_state.pressed & PAD_TRIANGLE) && selected) {
            game_mode_begin(GAME_MODE_VENDOR, GAME_MODE_COMES_BACK, (int)moby, 0, 0);
            moby->state = 2;
        }
        break;
    case 2:
        if (!g_prompt_hidden_flag) moby->state = 1;
        break;
    }
}
