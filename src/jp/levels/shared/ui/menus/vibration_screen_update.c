#include "common.h"
#include "structs/moby.h"
#include "game/hero.h"
#include "game/audio.h"
#include "game/ui.h"
#include "structs/movie.h"
#include "game/camera.h"
#include "structs/ui.h"

extern void *prompt_bar_construct_jp(void *);
extern void prompt_bar_draw_jp(struct UiPromptBar *object);

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *single_toggle_d_construct_l00_jp(UiToggleScreen *object)
{
    prompt_bar_construct_jp(&object->prompts.position);
    return object;
}

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *single_toggle_e_construct_l00_jp(UiToggleScreen *object)
{
    prompt_bar_construct_jp(&object->prompts.position);
    return object;
}

/* Asks the sub-object 8 bytes in for a value and passes it back. */
void help_log_screen_draw_l00_jp(char *p)
{
    prompt_bar_draw_jp(p + 8);
}
