#include "common.h"
#include "enums/text_id.h"
#include "structs/moby.h"
#include "game/audio.h"
#include "game/moby.h"

/* -mno-split-addresses unit: an absolute access that cc1 does not treat as small data stays one
   macro instruction (length 2, never in a delay slot), which the assembler expands with the
   destination as the address temporary (`lui $v0 ; lbu $v0,%lo($v0)`, stores through $at). */

/* The level timer, through $gp. */
extern int g_oozla_intro_timer __attribute__((sda));

/* The level's mode word: one read, which reorg copies into a branch delay slot ($gp form there)
   and the fall-through keeps as the absolute macro (docs/build/compiler-notes.md, MACRO_ADDR). */
extern int g_level_frame_count_l01 MACRO_ADDR;

/* The one-shot flag byte, absolute: retail leaves the preceding bgtz slot empty, so cc1 must not
   take it for small data. */
extern unsigned char g_skill_point_smash_and_grab __attribute__((nosda));
extern int g_scene_trigger_flag_l01 MACRO_ADDR;

/* Once the level's mode word reaches 6 and the timer at g_oozla_intro_timer has run out, raises the
   one-shot flag and starts the sequence (mode 2 first rearms the timer to 0x42). A fresh
   object (state 0) clears its byte at +0x30. */
void oozla_intro_sequence_trigger(Moby *effect_object) {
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
    msg_box_show_short_text_id(TEXT_YOU_GOT_A_SKILL_POINT, -1);
    g_scene_trigger_flag_l01 = 1;
}
