#include "common.h"
#include "pvars/message_flag_switch.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "globals/game_flag_table.h"

extern GameFlagTable g_game_flag_table;

/* Two level globals that retail reaches both ways: absolutely, as the assembler
   expands an access to an object of unknown size (the incomplete sda arrays), and
   through $gp (the SDATA views of the same storage). */
extern s32 g_message_switch_state[] __attribute__((sda));
extern s32 g_message_switch_state_gp SDATA(D_L17_001B27CC);
extern f32 g_message_switch_float_param[] __attribute__((sda));
extern f32 g_message_switch_float_param_gp SDATA(D_L17_001B2868);


/* Switches between two settings depending on a player message flag and sets two level
   values while it is on. */
void message_flag_switch_update(Moby *self) {
    MessageFlagSwitchVars *state = self->pvars;
    u8 mode;

    self->update_dist = 0xFF;
    if (IsPointInCuboid(g_hero.motion.pos, state->cuboid_index_00) != 0) {
        g_message_switch_state[0] = 2;
        g_message_switch_float_param_gp = 55.0f;
    } else if (g_message_switch_state[0] == 2) {
        g_message_switch_state_gp = 0;
    }

    mode = self->state;
    switch (mode) {
    case 0:
        if (IsPointInCuboid(g_hero.motion.pos, state->cuboid_index_04) != 0) {
            moby_set_state(self, 1, -1);
        } else {
            moby_set_state(self, 2, -1);
        }
        break;
    case 1:
        if (flag_set_first_pending(self) != 0) {
            script_queue_keyed_request(state->request_key_10, state->request);
            ((u8 *)&g_game_flag_table)[0x85] = 1;
            g_message_switch_float_param[0] = 75.0f;
        }
        if (IsPointInCuboid(g_hero.motion.pos, state->cuboid_index_04) == 0) {
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(self) != 0) {
            script_queue_keyed_request(state->request_key_18, state->request);
        }
        if (IsPointInCuboid(g_hero.motion.pos, state->cuboid_index_04) != 0) {
            moby_set_state(self, 1, -1);
        }
        break;
    }
}
