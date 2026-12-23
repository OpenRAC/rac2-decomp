typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
#include "include_asm.h"
#include "names.h"

typedef struct { int ids[2]; } OptionPair;
typedef struct { int ids[3]; } OptionTriple;
extern OptionPair g_on_off_option_text __attribute__((section(".data")));
extern OptionPair g_on_off_text_ids __attribute__((section(".data")));
extern OptionTriple g_mode_option_text __attribute__((section(".data")));
extern char g_str_menu_option_format[];
extern int g_four_option_label_x_first __attribute__((sda));
extern int g_four_option_label_y_first[] __attribute__((sda));
extern int g_four_option_label_x_second __attribute__((sda));
extern int g_four_option_label_y_second[] __attribute__((sda));
extern int g_four_option_label_x_third __attribute__((sda));
extern int g_four_option_label_y_third[] __attribute__((sda));
extern int g_four_option_label_x_fourth __attribute__((sda));
extern int g_four_option_label_y_fourth[] __attribute__((sda));
extern int g_invert_aim_option, g_ship_steer_option, g_control_mode_option;
extern unsigned char g_display_mode_flag;
extern void prompt_bar_draw(void *);
extern char *GetLocalizedString(int);
extern int sprintf(char *, const char *, ...);
extern int text_draw_centered_medium(int, int, unsigned long, char *, int);





/* Resident shared table reached through $gp (small-data symbol). */
extern f32 g_four_option_prompt_data[2] __attribute__((sda));

extern void *func_00336E40_3(void *);

extern void *func_00336DA8_3(s32, void *);

extern void func_0033ABD8_3(u8 *, void *, f32 *);

extern char *func_00288FB8_2(s32);

extern void func_0033B050_2(u8 *, void *, void *, void *);

extern void func_0033B030_3(u8 *, f32, f32, f32, f32, f32, f32);

extern void func_0033B0A8_2(u8 *, f32);

extern int UpdateFourOptionMenuInput(u8 *, s32);
extern void prompt_bar_update(void *);
extern void menu_set_anchor_pos(void *, float, float);
extern int snd_play_from_global_bank(int, int, void *);
extern void UpdateViewContext(void);

/* Sets up the four-option menu: its button prompt bar, labels and position. */
void four_option_menu_init(u8 *self, void *arg) {
    u8 *prompt;
    void *textA, *textB, *textC;
    *(void **)self = arg;
    if (arg != 0) {
        void *owner = func_00336E40_3(arg);
        void *allocation = func_00336DA8_3(16, owner);
        *(void **)(self + 684) = allocation;
        ((s32 *)allocation)[1] = 0;
        ((s32 *)allocation)[2] = 0;
        ((s32 *)allocation)[3] = 0;
        ((s32 *)allocation)[0] = 0;
    }
    prompt = self + 8;
    ((f32 *)*(void **)(self + 684))[0] = 255.0f;
    ((f32 *)*(void **)(self + 684))[1] = 195.0f;
    func_0033ABD8_3(prompt, arg, g_four_option_prompt_data);
    textA = func_00288FB8_2(11672);
    textB = func_00288FB8_2(11598);
    textC = func_00288FB8_2(11599);
    func_0033B050_2(prompt, textA, textB, textC);
    func_0033B030_3(prompt, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    func_0033B0A8_2(prompt, 0.65f);
    *(s32 *)(self + 680) = 0;
    UpdateFourOptionMenuInput(self, 0);
}
/* Handles the pad buttons for the four-option menu: up and down move the selection, and cross
   changes the selected option (invert aim, ship steering, control mode or display mode). Returns
   1 if cross is in the pressed buttons. */
int UpdateFourOptionMenuInput(u8 *menu, int pressed)
{
    u8 *prompt_bar = menu + 8;
    unsigned int *invert_aim = (unsigned int *)0x1A7BA4;
    unsigned int *ship_steer = (unsigned int *)0x1A7BA8;
    int *control_mode = (int *)0x1A7BAC;
    unsigned char *display_mode = (unsigned char *)0x1A7BB1;
    float *anchor;
    int selection;

    prompt_bar_update(prompt_bar);
    anchor = *(float **)(menu + 0x2AC);
    menu_set_anchor_pos(prompt_bar, anchor[0], anchor[1]);
    if (pressed & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        selection = *(int *)(menu + 0x2A8);
        *(int *)(menu + 0x2A8) = (selection + 3) % 4;
    } else if (pressed & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        selection = *(int *)(menu + 0x2A8);
        *(int *)(menu + 0x2A8) = (selection + 1) % 4;
    } else if (pressed & 0x40) {
        snd_play_from_global_bank(4, 0, 0);
        switch (*(int *)(menu + 0x2A8)) {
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
void four_option_menu_draw(char *object)
{
    char buffer[128];
    OptionPair onOffText;
    OptionTriple modeText;
    OptionPair toggleText;
    char *first, *second, *format;
    char *label2, *label3, *label4;
    int color;
    prompt_bar_draw(object + 8);
    onOffText = g_on_off_option_text;
    modeText = g_mode_option_text;
    toggleText = g_on_off_text_ids;
    format = g_str_menu_option_format;
    color = *(int *)(object + 0x2A8) == 0 ? (int)0x80D0D0D0 : 0x70808080;
    first = GetLocalizedString(0x2DE2);
    second = GetLocalizedString(onOffText.ids[g_invert_aim_option != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_medium(g_four_option_label_x_first, g_four_option_label_y_first[0], color, buffer, -1);
    color = *(int *)(object + 0x2A8) == 1 ? (int)0x80D0D0D0 : 0x70808080;
    label2 = GetLocalizedString(0x2DE1);
    second = GetLocalizedString(onOffText.ids[g_ship_steer_option != 0]);
    sprintf(buffer, format, label2, second);
    text_draw_centered_medium(g_four_option_label_x_second, g_four_option_label_y_second[0], color, buffer, -1);
    color = *(int *)(object + 0x2A8) == 2 ? (int)0x80D0D0D0 : 0x70808080;
    {
        int mode = g_control_mode_option;
        label3 = GetLocalizedString(0x2F18);
        second = GetLocalizedString(modeText.ids[mode]);
    }
    sprintf(buffer, format, label3, second);
    text_draw_centered_medium(g_four_option_label_x_third, g_four_option_label_y_third[0], color, buffer, -1);
    color = *(int *)(object + 0x2A8) == 3 ? (int)0x80D0D0D0 : 0x70808080;
    label4 = GetLocalizedString(0x31E4);
    second = GetLocalizedString(toggleText.ids[g_display_mode_flag != 0]);
    sprintf(buffer, format, label4, second);
    text_draw_centered_medium(g_four_option_label_x_fourth, g_four_option_label_y_fourth[0], color, buffer, -1);
}
