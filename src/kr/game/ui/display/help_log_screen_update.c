#include "common.h"
#include "structs/pad.h"
#include "structs/ui_kr.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/text.h"
#include "game/camera.h"

extern void prompt_bar_set_position(char *p, float x, float y);

extern void prompt_bar_set_position(char *p, float a, float b);

extern void prompt_bar_set_position (char *object, float x, float y);

extern void prompt_bar_update_kr(char *);
extern void prompt_bar_set_position(char *, float, float);
extern void prompt_bar_update_kr(char *p);

/* Updates a simple page: places the prompt bar and returns whether confirm is pressed. */
int help_log_screen_update_kr(UiHelpLogScreen *object, int flags)
{
    UiPromptBar *p = &object->prompts;
    float *v;
    prompt_bar_update_kr(p);
    v = object->position;
    prompt_bar_set_position(p, v[0], v[1]);
    return (flags & (PAD_CROSS | PAD_CIRCLE)) != 0;
}
