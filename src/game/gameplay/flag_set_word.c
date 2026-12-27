#include "common.h"
#include "game/gameplay.h"
#include "structs.h"

   /* current buffer */
extern int g_autosave_failed __attribute__((sda));

/* Notes that the autosave failed, so the message about it is shown. */
void autosave_failed_set(void) {
    g_autosave_failed = 1;
}

/* Tells if the autosave failed and the message about it is still open. */
int autosave_failed_get(void) {
    return g_autosave_failed;
}
