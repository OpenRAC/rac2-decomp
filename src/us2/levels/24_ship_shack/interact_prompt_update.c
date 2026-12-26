#include "common.h"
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
extern unsigned int g_pad_held_flags __attribute__((nosda));

/* Interaction prompt moby: when the player stands close and faces it, a button press starts the action. */
void interact_prompt_update_us2(Moby *object)
{
    unsigned int permitted;
    int selected;
    float *animation = object->pvars;
    switch (object->state) {
    case 0:
        moby_set_state(object, 1, -1);
        break;
    case 1:
        permitted = 1;
        selected = 0;
        math_store_angle_update_result((char *)object, animation,
                          g_prompt_angle_a, g_prompt_angle_b, 0.043633237f);
        if (g_hero.state.control_mode && g_hero.state.current != HERO_STATE_STOP) {
            if (g_hero.state.control_mode != HERO_MODE_RUN) permitted = 0;
        }
        if (vec_distance_xy(object->position, (Vec4f *)g_hero.motion.pos) > 3.0f ||
            math_fabs(g_hero.motion.pos[2] - object->position[2]) > 0.7f)
            permitted = 0;
        if (FastDiffRots(g_hero.motion.rot[2],
              fast_arc_tan(object->position[0] - g_hero.motion.pos[0],
                            object->position[1] - g_hero.motion.pos[1])) > 1.5707965f)
            permitted = 0;
        if (g_hero.state.current == HERO_STATE_VISIBOMB || g_hero.state.current == HERO_STATE_RIDE) permitted = 0;
        if (permitted) selected = TryClaimNotice(1, 0x12EB, 1) != 0;
        if ((g_pad_held_flags & 0x10) && selected) {
            game_mode_begin(GAME_MODE_VENDOR, GAME_MODE_COMES_BACK, (int)object, 0, 0);
            object->state = 2;
        }
        break;
    case 2:
        if (!g_prompt_hidden_flag) object->state = 1;
        break;
    }
}
