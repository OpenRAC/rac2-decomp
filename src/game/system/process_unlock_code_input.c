#include "common.h"
#include "enums/text_id.h"
#include "structs/pad.h"
#include "game/moby.h"
#include "game/audio.h"

/* The resident flag is small data: this file is built with -G8. Its address
   differs from program to program, so it has no level in its name. */
extern int g_menu_sounds_enabled __attribute__((sda));

extern int g_unlock_code_length __attribute__((sda));
extern short g_unlock_code_input[] MACRO_ADDR;
extern u8 g_unlock_code_table[];
extern u8 g_help_unlocked_flags[] MACRO_ADDR;
extern u8 g_item_owned_flags[] MACRO_ADDR;
extern u8 g_game_flag_table[];
extern u8 g_skill_points[] MACRO_ADDR;
extern int g_scene_trigger_flag MACRO_ADDR;

/* Corresponds to RAC1 process_unlock_code_input. */
/* Checks the secret button code the player enters. A full 20-press code is matched against the table and unlocks the matching extra. */
void process_unlock_code_input(void) {
    char *pad = (char *)&g_pad_state;
    int lim0, lim;
    int index55, index74, index80;
    int pressed, direction, j, code, index, matched;
    if ((*(long *)(pad + 0x1C0) & 0xF) == 6) {
        pressed = *(int *)(pad + 0x1C4);
        if (!(pressed & 0xF0A0)) return;

        if (g_unlock_code_length >= 20) return;
        if (pressed & 0x1000) direction = 0;
        else if (pressed & 0x4000) direction = 1;
        else if (pressed & 0x8000) direction = 2;
        else if (pressed & 0x2000) direction = 3;
        else direction = (pressed & 0x80) ? 4 : 5;
        g_unlock_code_input[g_unlock_code_length] = direction;
        g_unlock_code_length += 1;
        if (g_unlock_code_length != 20) return;
        code = -1;
        index = 2;
        lim0 = 0x93;
        lim = *(int *)&lim0;
        for (; index < lim; index++) {
            matched = 1;
            for (j = 0; j < 20; j++) {
                if (g_unlock_code_input[j] != g_unlock_code_table[(j * index + index) & 0xff]) {
                    matched = 0;
                    break;
                }
            }
            if (matched) {
                code = index - 2;
                break;
            }
        }
        if (code == -1) return;
        index55 = code - 55;
        index74 = code - 74;
        index80 = code - 80;
        if (code < 56) {
            g_item_owned_flags[code] = 1;
            g_help_unlocked_flags[code] = 1;
        } else if ((unsigned)(code - 56) < 18) {
            moby_mark_flag_and_append_to_list(index55);
        } else if ((unsigned)index74 < 6) {
            g_game_flag_table[index74] = 1;
        } else if ((unsigned)index80 < 30) {
            if (!g_skill_points[index80]) {
                g_skill_points[index80] = 1;
                snd_play_from_global_bank(1, 0, 0);
                msg_box_show_short_text_id(TEXT_YOU_GOT_A_SKILL_POINT, -1);
                g_scene_trigger_flag = 1;
            }
        }
    } else {
        g_unlock_code_length = 0;
    }
}

/* Plays a menu sound, but only when menu sounds are turned on. */
void snd_play_menu_sound_if_enabled(int sound_id, int sound_param)
{
    if (g_menu_sounds_enabled != 0)
        snd_play_from_global_bank(sound_id, sound_param, 0);
}
