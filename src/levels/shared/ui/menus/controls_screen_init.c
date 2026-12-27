#include "common.h"
#include "enums/text_id.h"
#include "structs/ui.h"
#include "game/ui.h"
#include "game/text.h"

/* The level geometry block the model is bound to: the data the model is set up from lives in
   the level's literal pool and is read through $gp. */


extern int controls_screen_update_l00(char *object, int value);

extern int g_prompt_bar_params_a __attribute__((sda));

/* Builds a menu page: allocates its data, sets its colours, text and box, then shows the first choice. */
void controls_screen_init_l00(char *object, UiPool *value)
{
    char *child;
    int *holder;
    int first;
    int second;

    *(int *)object = value;
    if (value != 0) {
        holder = (int *)ui_use_cell(16, pool_alloc_cell(value));
        *(int **)(object + 0x2AC) = holder;
        ((int *) holder)[1] = 0;
        ((int *) holder)[2] = 0;
        ((int *) holder)[3] = 0;
        ((int *) holder)[0] = 0;
    }
    child = object + 8;
    ((float *) *(int *)(object + 0x2AC))[0] = 255.0f;
    ((float *) *(int *)(object + 0x2AC))[1] = 195.0f;
    prompt_bar_init(child, value, &g_prompt_bar_params_a);
    first = GetLocalizedString(TEXT_CONTROLS);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts(child, first, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing(child, 0.4f);
    *(int *)(object + 0x2A8) = 0;
    controls_screen_update_l00(object, 0);
}
