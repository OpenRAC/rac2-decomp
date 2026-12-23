#include "names.h"


extern int g_flag_word_clear_view;

extern int g_flag_word_set_view;

extern int g_flag_word_get_view;

/* Turns a flag off. */
void level_clear_flag_b(void)
{
    g_flag_word_clear_view = 0;
}

/* Turns a flag on. */
void level_set_flag_b_true(void)
{
    g_flag_word_set_view = 1;
}

/* Gets the stored flag value. */
int level_get_flag_b(void)
{
    return g_flag_word_get_view;
}
