#include "common.h"
#include "structs/pad.h"
#include "structs/ui_kr.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/ui.h"

extern void prompt_bar_update_jp(struct UiPromptBar *object);
extern int g_popup_label_y_offsets[4] __attribute__((sda));
extern int g_popup_label_x_offset __attribute__((sda));
extern int g_popup_row_spacing __attribute__((sda));

int popup_update_position_jp(UiPopup *popup)
{
    UiPromptBar *box = &popup->prompts;
    UiSprite *label;
    void *colorSlot;
    float labelX;
    float labelY;

    prompt_bar_set_position(box, ((float *)((int)popup->position))[0], ((float *)((int)popup->position))[1]);
    prompt_bar_update_jp(box);
    if (g_pad_state.pressed_unmasked & (PAD_UP | PAD_DOWN))
        color_ping_pong(0, 0, 1, 0, 1);
    label = &popup->highlight;
    colorSlot = widget_get_colors(label);
    *(int *)colorSlot = color_ping_pong(0x60442D00, 0x70FFFEED, 20, 0, 0);
    labelX = ((float *)((int)popup->position))[0] + (float)g_popup_label_x_offset;
    labelY = ((float *)((int)popup->position))[1]
        + (float)(popup->row * g_popup_row_spacing);
    labelY = labelY + (float)g_popup_label_y_offsets[0];
    widget_set_position(label, labelX, labelY, 0.0f, 0.0f);
    return 0;
}
