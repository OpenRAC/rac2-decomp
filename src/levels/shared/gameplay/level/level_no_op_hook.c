#include "common.h"
#include "structs/usage_stat.h"
#include "structs/hud.h"
#include "game/text.h"
#include "globals/tutorial_prompt_state.h"

extern UsageStat g_subtitle_history[];

extern short g_level_second_table[];

extern int hud_update_counter_element();

/* Does nothing. */
void level_no_op_hook(void)
{
}

/* Clears the top bit in the same field of each of 161 entries in a table. */
void level_clear_entry_top_bits(void) {
    char *base = g_subtitle_history;
    int *field = (int *)(base + 8);
    unsigned int mask = 0x7FFFFFFF;
    int i = 0xA0;

    for (; i >= 0; i--) {
        *field &= mask;
        field += 3;
    }
}

/* Sets the first entry of a level table to zero. */
void level_clear_second_table_entry(void) {
    g_level_second_table[0] = 0;
}

/* Does nothing. */
void level_no_op_hook_b(void)
{
}

/* Only the second mode triggers the spawn. */
void level_spawn_on_second_mode(int mode) {
    if (mode == 2)
        subtitle_request_voice_line(0xA01, 0x58);
}

extern HudElement g_hud_elements_l00[13];

/* The hud_set_element_flags table search: raises the timer of an element that is not waiting to VALUE; 1 when the key is
   missing or the record busy. */
int hud_extend_element_timer(int key, int value)
{
    int i;
    for (i = 0; i < 13; i++) {
        if (g_hud_elements_l00[i].id == key) break;
    }
    if (i < 13) {
        if (g_hud_elements_l00[i].pending == 0) {
            HudElement *r = &g_hud_elements_l00[i];
            int timer = r->timer;
            if (value >= timer)
                timer = value;
            r->timer = timer;
            return 0;
        }
    }
    return 1;
}

/* rac1-decomp src/core/00119D88.c: func_0011CCB0 */
/* Returns its callee's value: retail keeps the frame and calls, and
   2.9-ee would tail-call it (a bare `j`) if it were void. */
int level_call_helper_a(void) {
    return hud_update_counter_element();
}

/* Always answers zero. */
int level_return_zero_a(void) {
    return 0;
}

/* Always answers zero. */
int level_return_zero_b(void) {
    return 0;
}
