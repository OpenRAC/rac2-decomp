#include "common.h"

extern int g_autosave_failed_clear_view;

extern int g_autosave_failed_set_view;

extern int g_autosave_failed_get_view;

/* Forgets the failed autosave once its message is closed. */
void level_clear_autosave_failed(void)
{
    g_autosave_failed_clear_view = 0;
}

/* Notes that the autosave failed, so the message about it is shown. */
void level_set_autosave_failed(void)
{
    g_autosave_failed_set_view = 1;
}

/* Tells if the autosave failed and the message about it is still open. */
int level_get_autosave_failed(void)
{
    return g_autosave_failed_get_view;
}
