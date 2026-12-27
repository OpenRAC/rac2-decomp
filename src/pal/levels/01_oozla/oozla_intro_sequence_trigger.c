#include "common.h"
#include "enums/text_id_pal.h"
#include "game/audio.h"

#include "structs/moby.h"
extern int g_oozla_intro_timer __attribute__((sda));
extern int g_level_frame_count_l01 MACRO_ADDR;
extern unsigned char g_skill_point_smash_and_grab __attribute__((nosda));
extern int g_scene_trigger_flag_l01 MACRO_ADDR;
extern void msg_box_show_short_text_id_pal(int, int);

/* Once the level's mode word reaches 6 and the timer at g_oozla_intro_timer has run out, raises the
   one-shot flag and starts the sequence (mode 2 first rearms the timer to 0x42). A fresh
   object (state 0) clears its byte at +0x30. */
void oozla_intro_sequence_trigger_pal(Moby *effect_object) {
    if (effect_object->state == 0)
        effect_object->update_dist = 0xFF;
    if (g_level_frame_count_l01 == 2)
        g_oozla_intro_timer = 0x42;
    if (g_level_frame_count_l01 < 6)
        return;
    if (g_oozla_intro_timer > 0)
        return;
    if (g_skill_point_smash_and_grab != 0)
        return;
    g_skill_point_smash_and_grab = 1;
    snd_play_from_global_bank(1, 0, 0);
    msg_box_show_short_text_id_pal(TEXT_YOU_GOT_A_SKILL_POINT, -1);
    g_scene_trigger_flag_l01 = 1;
}
