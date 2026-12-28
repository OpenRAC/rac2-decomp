#include "common.h"
#include "enums/text_id_kr.h"
#include "game/moby.h"
#include "game/audio.h"
/* Own unit for -mno-split-addresses. Case 2 keeps the three-way dispatch. State 1's two arms
   each make the calls: jump2 merges them from the first jal, which leaves the arguments
   before the completion-byte store and the jal's slot empty. */
#include "enums/level.h"
#include "structs/moby.h"

extern void msg_box_show_short_text_id_kr(int first, int second);

extern int g_current_map_index[] __attribute__((sda));
extern char *g_moby_list_head_l02[] __attribute__((sda));
extern int g_hovering_object_count SDATA(D_L02_001AEC78);
extern int g_level_frame_count_l02[] __attribute__((sda));
extern unsigned char g_skill_point_vandalize __attribute__((nosda));
extern unsigned char g_skill_point_destroy_all_breakables __attribute__((nosda));
extern int g_scene_trigger_flag_l02 __attribute__((nosda));

/* Update for the moby class 4815 trigger. It counts certain enemies in the level, then fires a one-time event when the count drops low enough. */
void enemy_count_trigger_update_kr(Moby *object) {
    int state = object->state;
    switch (state) {
    case 2:
        break;
    case 0:
        object->update_dist = 0xFF;
        if (g_current_map_index[0] == LEVEL_MAKTAR_NEBULA) {
            char *entry;
            int kind;
            for (entry = g_moby_list_head_l02[0]; entry; entry = ((Moby *)entry)->next) {
                kind = ((Moby *)entry)->oclass;
                if ((kind == MOBY_CLASS_SLOT_MACHINE || kind == MOBY_CLASS_BREAKABLE_PIECE || kind == MOBY_CLASS_EFFECT_SPAWNER || kind == MOBY_CLASS_SPARK_POD || kind == MOBY_CLASS_HOVERING_OBJECT) && ((Moby *)entry)->position[2] < 400.0f)
                    ++g_hovering_object_count;
            }
        } else if (g_current_map_index[0] == LEVEL_ENDAKO) {
            char *entry;
            int kind;
            int remaining;
            entry = g_moby_list_head_l02[0];
            if (entry) {
                remaining = g_hovering_object_count;
                do {
                    kind = (u16)((Moby *)entry)->oclass;
                    if ((unsigned)(kind - MOBY_CLASS_ENDAKO_BREAKABLE) < 2 || (short)kind == MOBY_CLASS_DESTRUCTIBLE_OBJECT_EFFECTS)
                        ++remaining;
                    entry = ((Moby *)entry)->next;
                } while (entry);
                g_hovering_object_count = remaining;
            }
        }
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (g_current_map_index[0] == LEVEL_MAKTAR_NEBULA) {
            if (g_level_frame_count_l02[0] == 2) g_hovering_object_count = 0x71;
            if (g_hovering_object_count >= 11 || g_skill_point_vandalize) return;
            g_skill_point_vandalize = state;
            snd_play_from_global_bank(1, 0, 0);
            msg_box_show_short_text_id_kr(TEXT_YOU_GOT_A_SKILL_POINT, -1);
            g_scene_trigger_flag_l02 = state;
        } else if (g_current_map_index[0] == LEVEL_ENDAKO) {
            if (g_level_frame_count_l02[0] == 2) g_hovering_object_count = 0x70;
            if (g_hovering_object_count >= 12 || g_skill_point_destroy_all_breakables) return;
            g_skill_point_destroy_all_breakables = state;
            snd_play_from_global_bank(1, 0, 0);
            msg_box_show_short_text_id_kr(TEXT_YOU_GOT_A_SKILL_POINT, -1);
            g_scene_trigger_flag_l02 = state;
        }
        break;
    }
}
