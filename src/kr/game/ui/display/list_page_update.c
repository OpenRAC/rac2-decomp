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
extern int option_list_update_kr(char *, int);
extern void option_list_set_position_kr(char *, float, float);
extern void prompt_bar_update_kr(char *p);

/* Updates the list page: places the prompt bar and passes the input to the list. */
int list_page_update_kr(UiListPage *object, int flags)
{
    UiPromptBar *first = &object->prompts;
    UiOptionList *second;
    float *position;
    prompt_bar_update_kr(first);
    second = &object->list;
    position = object->position;
    prompt_bar_set_position(first, position[0], position[1]);
    option_list_update_kr(second, flags);
    option_list_set_position_kr(second, object->position[0], object->position[1]);
    return (flags & (PAD_CROSS | PAD_CIRCLE)) != 0;
}
