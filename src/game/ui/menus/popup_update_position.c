#include "common.h"
#include "structs/pad.h"
#include "structs/ui.h"
#include "game/ui.h"
#include "game/math.h"



extern int g_popup_label_y_offsets[4] __attribute__((sda));

extern int g_popup_label_x_offset __attribute__((sda));

extern int g_popup_row_spacing __attribute__((sda));

extern void mem_store_two_floats_through_cell(float, float, char *);


/* Moves the pop-up's box and label to follow its position and row, and updates the label colour. */
int popup_update_position(UiPopup *popup)
{
    UiPromptBar *box = &popup->prompts;
    UiSprite *label;
    void *colorSlot;
    float labelX;
    float labelY;

    mem_store_two_floats_through_cell(((float *)((int)popup->position))[0], ((float *)((int)popup->position))[1], box);
    prompt_bar_update(box);
    if (g_pad_state.pressed_unmasked & (PAD_UP | PAD_DOWN))
        math_ping_pong_blend_values(0, 0, 1, 0, 1);
    label = &popup->highlight;
    colorSlot = widget_get_colors(label);
    *(int *)colorSlot = math_ping_pong_blend_values(0x60442D00, 0x70FFFEED, 20, 0, 0);
    labelX = ((float *)((int)popup->position))[0] + (float)g_popup_label_x_offset;
    labelY = ((float *)((int)popup->position))[1]
        + (float)(popup->row * g_popup_row_spacing);
    labelY = labelY + (float)g_popup_label_y_offsets[0];
    widget_set_position(label, labelX, labelY, 0.0f, 0.0f);
    return 0;
}
