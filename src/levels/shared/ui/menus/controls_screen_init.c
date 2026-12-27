#include "common.h"
#include "enums/text_id.h"
#include "structs/ui.h"
#include "game/ui.h"
#include "game/text.h"

/* The level geometry block the model is bound to: the data the model is set up from lives in
   the level's literal pool and is read through $gp. */


extern int controls_screen_update_l00(char *object, int value);

extern int g_prompt_bar_params_a __attribute__((sda));

typedef struct {
    /* 0x000 */ u8 pad_000[0x2A8];
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ s32 holder;
} ControlsScreenInitObject;

/* Builds a menu page: allocates its data, sets its colours, text and box, then shows the first choice. */
void controls_screen_init_l00(ControlsScreenInitObject *object, UiPool *value)
{
    char *child;
    int *holder;
    int first;
    int second;

    *(int *)object = value;
    if (value != 0) {
        holder = (int *)ui_use_cell(16, pool_alloc_cell(value));
        *(int * *)&object->holder = holder;
        ((int *) holder)[1] = 0;
        ((int *) holder)[2] = 0;
        ((int *) holder)[3] = 0;
        ((int *) holder)[0] = 0;
    }
    child = (u8 *)object + 8;
    ((float *) object->holder)[0] = 255.0f;
    ((float *) object->holder)[1] = 195.0f;
    prompt_bar_init(child, value, &g_prompt_bar_params_a);
    first = GetLocalizedString(TEXT_CONTROLS);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts(child, first, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing(child, 0.4f);
    object->unk_2A8 = 0;
    controls_screen_update_l00(object, 0);
}
