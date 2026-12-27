#include "common.h"
#include "structs/moby.h"



extern int g_current_game_mode_l13 __attribute__((sda));
extern int g_level_state_word __attribute__((nosda));
extern Moby *g_moby_list_head_l13[1] __attribute__((sda));

/* state 0 starts the effect, state 1 flags every live node of four ids */
/* Starts an effect, then in state 1 marks every live object of four kinds with a flag while the level is in a special mode. */
void flag_nodes_effect_update(Moby *moby) {
    Moby *node;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        moby->state = 1;
        break;
    case 1:
        if (g_current_game_mode_l13 == 2 && g_level_state_word == 3) {
            for (node = g_moby_list_head_l13[0]; node != 0; node = node->next) {
                s16 class_id = node->oclass;

                if (class_id == 0x1F4 || class_id == 0xEA3 || class_id == 0xEA4 || class_id == 0x11EB) {
                    node->collision = 0;
                    node->flags = (node->flags | 0x41) & 0xEFFF;
                }
            }
        }
        break;
    }
}
