#include "common.h"
#include "game/moby.h"
#include "game/audio.h"
/* Own unit for -mno-split-addresses. Case 2 keeps the three-way dispatch. State 1's two arms
   each make the calls: jump2 merges them from the first jal, which leaves the arguments
   before the completion-byte store and the jal's slot empty. */
#include "enums/level.h"
#include "structs/moby.h"

extern int g_current_map_index[] __attribute__((sda));
extern char *g_moby_list_head_l02[] __attribute__((sda));
extern int g_hovering_object_count SDATA(D_L02_001AEC78);
extern int g_level_frame_count_l02[] __attribute__((sda));
extern unsigned char g_enemy_count_trigger_low_done __attribute__((nosda));
extern unsigned char g_enemy_count_trigger_high_done __attribute__((nosda));
extern int g_scene_trigger_flag_l02 __attribute__((nosda));

/* Update for the moby class 4815 trigger. It counts certain enemies in the level, then fires a one-time event when the count drops low enough. */
void enemy_count_trigger_update(Moby *object) {
    int state = object->state;
    switch (state) {
    case 2:
        break;
    case 0:
        object->update_dist = 0xFF;
        if (g_current_map_index[0] == LEVEL_MAKTAR_NEBULA) {
            char *entry;
            int kind;
            for (entry = g_moby_list_head_l02[0]; entry; entry = *(char **)(entry + 0x28)) {
                kind = *(short *)(entry + 0xAA);
                if ((kind == MOBY_CLASS_SLOT_MACHINE || kind == 0xD0D /* moby class 3341 */ || kind == 0xAA4 /* moby class 2724 */ || kind == 0xE93 /* moby class 3731 */ || kind == 0x1259 /* moby class 4697 */) && *(float *)(entry + 0x18) < 400.0f)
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
                    kind = *(unsigned short *)(entry + 0xAA);
                    if ((unsigned)(kind - 0xF37 /* moby class 3895 */) < 2 || (short)kind == 0xF3E /* moby class 3902 */)
                        ++remaining;
                    entry = *(char **)(entry + 0x28);
                } while (entry);
                g_hovering_object_count = remaining;
            }
        }
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (g_current_map_index[0] == LEVEL_MAKTAR_NEBULA) {
            if (g_level_frame_count_l02[0] == 2) g_hovering_object_count = 0x71;
            if (g_hovering_object_count >= 11 || g_enemy_count_trigger_low_done) return;
            g_enemy_count_trigger_low_done = state;
            snd_play_from_global_bank(1, 0, 0);
            msg_box_show_short_text_id(0x1233, -1);
            g_scene_trigger_flag_l02 = state;
        } else if (g_current_map_index[0] == LEVEL_ENDAKO) {
            if (g_level_frame_count_l02[0] == 2) g_hovering_object_count = 0x70;
            if (g_hovering_object_count >= 12 || g_enemy_count_trigger_high_done) return;
            g_enemy_count_trigger_high_done = state;
            snd_play_from_global_bank(1, 0, 0);
            msg_box_show_short_text_id(0x1233, -1);
            g_scene_trigger_flag_l02 = state;
        }
        break;
    }
}
