#include "common.h"

extern int g_level_is_over __attribute__((sda));

/* Tells if the level is over. */
int level_is_over(void)
{
    return g_level_is_over != 0;
}
