#include "common.h"

extern int g_level_is_over __attribute__((sda));

/* Returns 1 when a flag word is set. */
int flag_is_word_set(void)
{
    return g_level_is_over != 0;
}
