#include "common.h"

extern s32 g_menu_saved_state_l24;

extern s32 g_level_word_b_l24;


extern u32 g_level_word_c_l24;

/* returns the signed word at 0x001be840 */
s32 level_get_word_a(void) {
 return g_menu_saved_state_l24;
}

/* returns the signed word at 0x001be888 */
s32 level_get_word_b(void) {
 return g_level_word_b_l24;
}

/* stores the provided word at 0x001be894 */
void level_set_word_c(u32 value) {
 g_level_word_c_l24=value;
}

extern short g_menu_counter_l00[];

/* Sets the first entry of a level table to zero. */
void level_clear_first_table_entry(void) {
    g_menu_counter_l00[0] = 0;
}
