#include "common.h"
#include "structs/ui.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/text.h"

extern void prompt_bar_draw(struct UiPromptBar *object);
extern void prompt_bar_init(struct UiPromptBar *object, struct UiPool *owner, void *list);
extern void prompt_bar_set_position(void *position, float, float y);
extern void prompt_bar_set_spacing(struct UiPromptBar *bar, float spacing);
extern void prompt_bar_set_text_offsets(struct UiPromptBar *bar, float text_aX, float text_aY, float text_bX,
    float text_bY, float text_cX, float text_cY);
extern void prompt_bar_set_texts(struct UiPromptBar *object, unsigned int text_a, unsigned int text_b,
    unsigned int text_c);
extern void prompt_bar_update(struct UiPromptBar *object);
extern void *ui_use_cell(int, int);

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
extern int sprintf(char *, const char *, ...);


/* Resident shared table reached through $gp (small-data symbol). */
extern f32 g_camera_screen_prompt_data[2] __attribute__((sda));


extern int UpdateFourOptionMenuInput(u8 *, s32);

/* Sets up the four-option menu: its button prompt bar, labels and position. */
void camera_screen_init(UiToggleScreen *self, UiPool *arg) {
    UiPromptBar *prompt;
    void *textA, *textB, *textC;
    self->pool = arg;
    if (arg != 0) {
        void *owner = pool_alloc_cell(arg);
        void *allocation = ui_use_cell(16, owner);
        self->position = allocation;
        ((s32 *)allocation)[1] = 0;
        ((s32 *)allocation)[2] = 0;
        ((s32 *)allocation)[3] = 0;
        ((s32 *)allocation)[0] = 0;
    }
    prompt = &self->prompts;
    ((f32 *)(void *)self->position)[0] = 255.0f;
    ((f32 *)(void *)self->position)[1] = 195.0f;
    prompt_bar_init(prompt, arg, g_camera_screen_prompt_data);
    textA = GetLocalizedString(11672);
    textB = GetLocalizedString(11598);
    textC = GetLocalizedString(11599);
    prompt_bar_set_texts(prompt, textA, textB, textC);
    prompt_bar_set_text_offsets(prompt, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing(prompt, 0.65f);
    self->selected = 0;
    UpdateFourOptionMenuInput(self, 0);
}
/* Handles the pad buttons for the four-option menu: up and down move the selection, and cross
   changes the selected option (invert aim, ship steering, control mode or display mode). Returns
   1 if cross is in the pressed buttons. */
int UpdateFourOptionMenuInput(u8 *menu, int pressed)
{
    UiPromptBar *prompt_bar = (UiPromptBar *)&((UiToggleScreen *)menu)->prompts;
    unsigned int *invert_aim = (unsigned int *)0x1A7BA4;
    unsigned int *ship_steer = (unsigned int *)0x1A7BA8;
    int *control_mode = (int *)0x1A7BAC;
    unsigned char *display_mode = (unsigned char *)0x1A7BB1;
    float *anchor;
    int selection;

    prompt_bar_update(prompt_bar);
    anchor = ((UiToggleScreen *)menu)->position;
    prompt_bar_set_position(prompt_bar, anchor[0], anchor[1]);
    if (pressed & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        selection = ((UiToggleScreen *)menu)->selected;
        ((UiToggleScreen *)menu)->selected = (selection + 3) % 4;
    } else if (pressed & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        selection = ((UiToggleScreen *)menu)->selected;
        ((UiToggleScreen *)menu)->selected = (selection + 1) % 4;
    } else if (pressed & 0x40) {
        snd_play_from_global_bank(4, 0, 0);
        switch (((UiToggleScreen *)menu)->selected) {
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

/* Draws the four option lines (two on/off options, a three-way option and an on/off option) and highlights the selected one. */
void camera_screen_draw(UiToggleScreen *object)
{
    char buffer[128];
    OptionPair onOffText;
    OptionTriple modeText;
    OptionPair toggleText;
    char *first, *second, *format;
    char *label2, *label3, *label4;
    int color;
    prompt_bar_draw(&object->prompts);
    onOffText = g_on_off_option_text;
    modeText = g_mode_option_text;
    toggleText = g_on_off_text_ids;
    format = g_str_menu_option_format;
    color = object->selected == 0 ? (int)0x80D0D0D0 : 0x70808080;
    first = GetLocalizedString(0x2DE2);
    second = GetLocalizedString(onOffText.ids[g_invert_aim_option != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_medium(g_camera_screen_label_x_first, g_camera_screen_label_y_first[0], color, buffer, -1);
    color = object->selected == 1 ? (int)0x80D0D0D0 : 0x70808080;
    label2 = GetLocalizedString(0x2DE1);
    second = GetLocalizedString(onOffText.ids[g_ship_steer_option != 0]);
    sprintf(buffer, format, label2, second);
    text_draw_centered_medium(g_camera_screen_label_x_second, g_camera_screen_label_y_second[0], color, buffer, -1);
    color = object->selected == 2 ? (int)0x80D0D0D0 : 0x70808080;
    {
        int mode = g_control_mode_option;
        label3 = GetLocalizedString(0x2F18);
        second = GetLocalizedString(modeText.ids[mode]);
    }
    sprintf(buffer, format, label3, second);
    text_draw_centered_medium(g_camera_screen_label_x_third, g_camera_screen_label_y_third[0], color, buffer, -1);
    color = object->selected == 3 ? (int)0x80D0D0D0 : 0x70808080;
    label4 = GetLocalizedString(0x31E4);
    second = GetLocalizedString(toggleText.ids[g_display_mode_flag != 0]);
    sprintf(buffer, format, label4, second);
    text_draw_centered_medium(g_camera_screen_label_x_fourth, g_camera_screen_label_y_fourth[0], color, buffer, -1);
}
