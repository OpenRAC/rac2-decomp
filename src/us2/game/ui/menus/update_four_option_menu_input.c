#include "common.h"
#include "enums/text_id_us2.h"
#include "structs/ui_us2.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/gameplay.h"

extern void prompt_bar_update_us2(void *);

/* Handles input for the four option menu: moves the selection and changes the chosen option. */
int camera_screen_update_us2(UiToggleScreen *object, int pressed)
{
    UiPromptBar *prompt_bar = &object->prompts;
    unsigned int *invert_aim = (unsigned int *)0x1A7BAC;
    unsigned int *ship_steer = (unsigned int *)0x1A7BB0;
    int *control_mode = (int *)0x1A7BB4;
    unsigned char *display_mode = (unsigned char *)0x1A7BB9;
    float *anchor;
    int selected;

    prompt_bar_update_us2(prompt_bar);
    anchor = object->position;
    prompt_bar_set_position(prompt_bar, anchor[0], anchor[1]);
    if (pressed & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        selected = object->selected;
        object->selected = (selected + 3) % 4;
    } else if (pressed & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        selected = object->selected;
        object->selected = (selected + 1) % 4;
    } else if (pressed & 0x40) {
        snd_play_from_global_bank(4, 0, 0);
        switch (object->selected) {
        case 0:
            *invert_aim = *invert_aim < 1;
            break;
        case 1:
            *ship_steer = *ship_steer < 1;
            break;
        case 2:
            *control_mode = (*control_mode + 1) % 3;
            break;
        case 3:
            *display_mode = *display_mode < 1;
            UpdateViewContext();
            break;
        }
    }
    return (pressed >> 6) & 1;
}

typedef struct { int ids[2]; } OptionPair;
typedef struct { int ids[3]; } OptionTriple;
extern OptionPair g_on_off_option_text __attribute__((section(".data")));
extern OptionPair g_on_off_text_ids __attribute__((section(".data")));
extern OptionTriple g_mode_option_text __attribute__((section(".data")));
extern char g_str_menu_option_format[];
extern int g_camera_screen_label_x_first __attribute__((sda));
extern int g_camera_screen_label_y_first[] __attribute__((sda));
extern int g_camera_screen_label_x_second __attribute__((sda));
extern int g_camera_screen_label_y_second[] __attribute__((sda));
extern int g_camera_screen_label_x_third __attribute__((sda));
extern int g_camera_screen_label_y_third[] __attribute__((sda));
extern int g_camera_screen_label_x_fourth __attribute__((sda));
extern int g_camera_screen_label_y_fourth[] __attribute__((sda));
extern int g_invert_aim_option, g_ship_steer_option, g_control_mode_option;
extern unsigned char g_display_mode_flag;
extern void prompt_bar_draw_us2(void *);
extern int sprintf(char *, const char *, ...);

/* Draws the four option menu: its prompt bar and the four option lines. */
void camera_screen_draw_us2(UiToggleScreen *object)
{
    char buffer[128];
    OptionPair onOffText;
    OptionTriple modeText;
    OptionPair toggleText;
    char *first, *second, *format;
    char *label2, *label3, *label4;
    int color;
    prompt_bar_draw_us2(&object->prompts);
    onOffText = g_on_off_option_text;
    modeText = g_mode_option_text;
    toggleText = g_on_off_text_ids;
    format = g_str_menu_option_format;
    color = object->selected == 0 ? (int)0x80D0D0D0 : 0x70808080;
    first = GetLocalizedString(TEXT_UP_DOWN_MOVEMENT);
    second = GetLocalizedString(onOffText.ids[g_invert_aim_option != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_medium(g_camera_screen_label_x_first, g_camera_screen_label_y_first[0], color, buffer, -1);
    color = object->selected == 1 ? (int)0x80D0D0D0 : 0x70808080;
    label2 = GetLocalizedString(TEXT_LEFT_RIGHT_MOVEMENT);
    second = GetLocalizedString(onOffText.ids[g_ship_steer_option != 0]);
    sprintf(buffer, format, label2, second);
    text_draw_centered_medium(g_camera_screen_label_x_second, g_camera_screen_label_y_second[0], color, buffer, -1);
    color = object->selected == 2 ? (int)0x80D0D0D0 : 0x70808080;
    {
        int mode = g_control_mode_option;
        label3 = GetLocalizedString(TEXT_CHANGE_CAMERA_ROTATION_SPEED);
        second = GetLocalizedString(modeText.ids[mode]);
    }
    sprintf(buffer, format, label3, second);
    text_draw_centered_medium(g_camera_screen_label_x_third, g_camera_screen_label_y_third[0], color, buffer, -1);
    color = object->selected == 3 ? (int)0x80D0D0D0 : 0x70808080;
    label4 = GetLocalizedString(TEXT_16_9_WIDESCREEN);
    second = GetLocalizedString(toggleText.ids[g_display_mode_flag != 0]);
    sprintf(buffer, format, label4, second);
    text_draw_centered_medium(g_camera_screen_label_x_fourth, g_camera_screen_label_y_fourth[0], color, buffer, -1);
}
