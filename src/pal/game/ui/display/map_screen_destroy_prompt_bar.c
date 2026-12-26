#include "common.h"
#include "structs/ui_pal.h"

extern unsigned char g_option_flag_c __attribute__((sda));


extern void prompt_bar_set_texts_pal(void *, char *, char *, char *);
extern void prompt_bar_update_pal(void *);
extern void prompt_bar_set_position(void *, float, float);
extern int snd_play_from_global_bank(int, int, int);
extern unsigned char g_option_toggle_b __attribute__((sda));
extern char *GetLocalizedString(int);
extern void prompt_bar_draw_pal(void *);
extern void gfx_reapply_display_layout(void);
extern void FontSetWindow(void *, int, int, int, int, int, int, int, int);
extern void text_draw_window_small(void *, unsigned long, char *, int);
extern short g_screen_adjust_offsets[];

extern int Ffb202470_FUN_0033AB50(char *p);

/* Destroys the prompt bar of the map screen and returns the object (PAL). */
char *progressive_scan_screen_construct_pal(UiToggleScreen *object)
{
    Ffb202470_FUN_0033AB50(&object->prompts);
    return object;
}


/* func_PAL_0033DDC0, the PAL copy of func_0033BE98: the same C, with the three-string setup added. */
int progressive_scan_screen_update_pal(UiToggleScreen *object, int mask)
{
    UiPromptBar *sub;
    char *text, *second;
    short old_x;
    short old_y;
    int *anchor;

    sub = &object->prompts;
    text = GetLocalizedString(0x1B73);
    second = GetLocalizedString(0xB5F);
    prompt_bar_set_texts_pal(sub, text, second, GetLocalizedString(0xB60));
    prompt_bar_update_pal(sub);
    anchor = (int *)object->position;
    prompt_bar_set_position(sub, *(float *)anchor, *(float *)(anchor + 1));
    if ((mask & 0x40) != 0 && object->selected == 0)
        snd_play_from_global_bank(4, 0, 0);
    if ((mask & 0xf000) != 0) {
        short *offsets = g_screen_adjust_offsets;
        old_x = offsets[180];
        old_y = offsets[181];
        if ((mask & 0x1000) != 0) {
            ((unsigned short *)offsets)[181] = ((unsigned short *)offsets)[181] - 1;
            if ((short)((unsigned short *)offsets)[181] < -32)
                offsets[181] = -32;
        }
        if ((mask & 0x4000) != 0) {
            unsigned short *offsets_b = (unsigned short *)g_screen_adjust_offsets;
            offsets_b[181] = offsets_b[181] + 1;
            if ((short)offsets_b[181] > 32)
                ((short *)offsets_b)[181] = 32;
        }
        if ((mask & 0x8000) != 0) {
            unsigned short *offsets_b = (unsigned short *)g_screen_adjust_offsets;
            offsets_b[180] = offsets_b[180] - 1;
            if ((short)offsets_b[180] < -40)
                ((short *)offsets_b)[180] = -40;
        }
        if ((mask & 0x2000) != 0) {
            unsigned short *offsets_b = (unsigned short *)g_screen_adjust_offsets;
            offsets_b[180] = offsets_b[180] + 1;
            if ((short)offsets_b[180] > 40)
                ((short *)offsets_b)[180] = 40;
        }
        {
            short *offsets_b = g_screen_adjust_offsets;
            if (old_x != offsets_b[180] || old_y != offsets_b[181])
                snd_play_from_global_bank(4, 0, 0);
        }
        gfx_reapply_display_layout();
    }
    return (mask >> 6) & 1;
}

/* func_PAL_0033DF90, the PAL copy of func_0033C028: only the box and its label remain. */
void progressive_scan_screen_draw_pal(UiToggleScreen *object)
{
    char scratch[32];

    prompt_bar_draw_pal(&object->prompts);
    FontSetWindow(scratch, 0x96, 0x167, 44, 468, 254, 180, 20, 3);
    text_draw_window_small(scratch, 0x80F0F0F0UL, GetLocalizedString(0x1B6E), -1);
}

/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */


/* Destroys the prompt bar of the screen adjust menu and returns the object (PAL). */
char *widescreen_screen_construct_pal(UiToggleScreen *object)
{
    Ffb202470_FUN_0033AB50(&object->prompts);
    return object;
}

/* func_PAL_0033E160 is in 0033E160.c (-mno-split-addresses). */



/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */


/* Destroys the prompt bar of the on/off menu and returns the object (PAL). */
char *camera_screen_construct_pal(UiToggleScreen *object)
{
    Ffb202470_FUN_0033AB50(&object->prompts);
    return object;
}





/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */


/* Destroys the prompt bar of the four-option menu and returns the object (PAL). */
char *helpdesk_screen_construct_pal(UiToggleScreen *object)
{
    Ffb202470_FUN_0033AB50(&object->prompts);
    return object;
}



extern void Fc558ca70_FUN_0033AE28(char *p);
extern void Fc558ca70_FUN_0033B018(char *p, float a, float b);
extern int Fc558ca70_FUN_002E5E58(int a, int b, int c);
extern volatile unsigned char Fc558ca70_D_001A7B95 __attribute__((sda));
extern volatile unsigned char Fc558ca70_D_001A7B94 __attribute__((sda));

/* Updates the two-toggle menu: moves the selection and flips the chosen option on X (PAL). */
int helpdesk_screen_update_pal(UiToggleScreen *menu, int pad_flags)
{
    UiPromptBar *prompt_bar = &menu->prompts;
    float *anchor;
    int selection;

    Fc558ca70_FUN_0033AE28(prompt_bar);
    anchor = menu->position;
    Fc558ca70_FUN_0033B018(prompt_bar, anchor[0], anchor[1]);
    if (pad_flags & 0x1000) {
        Fc558ca70_FUN_002E5E58(3, 0, 0);
        selection = menu->selected;
        menu->selected = (selection + 1) % 2;
    } else if (pad_flags & 0x4000) {
        Fc558ca70_FUN_002E5E58(3, 0, 0);
        selection = menu->selected;
        menu->selected = (selection + 1) % 2;
    } else if (pad_flags & 0x40) {
        Fc558ca70_FUN_002E5E58(4, 0, 0);
        switch (menu->selected) {
        case 0:
            Fc558ca70_D_001A7B95 = Fc558ca70_D_001A7B95 == 0;
            break;
        case 1:
            Fc558ca70_D_001A7B94 = Fc558ca70_D_001A7B94 == 0;
            break;
        }
    }
    return (pad_flags >> 6) & 1;
}



extern void *prompt_bar_construct_pal(int);

/* Destroys the audio menu: its prompt bar and two volume meters (PAL). */
char *sound_screen_construct_pal(UiSoundScreen *object)
{
    extern void *bar_construct(void *);
    prompt_bar_construct_pal(&object->prompts);
    bar_construct(&object->first_bar);
    bar_construct(&object->second_bar);
    return object;
}




typedef struct { int ids[2]; } SolTextPair;
extern SolTextPair g_sound_screen_text_pair;
extern char g_str_sound_screen_format[];
extern void bar_draw(void *);
extern void text_draw_right_aligned_medium(int, int, unsigned long, char *, int);
extern int text_draw_centered_medium(int, int, unsigned long, char *, int);
extern char g_str_toggle_menu_format[];
extern void prompt_bar_draw_pal(void *);
extern char *GetLocalizedString(int);
extern int sprintf(char *, const char *, ...);
extern SolTextPair g_toggle_menu_text_pair;
extern char g_str_toggle_menu_format[];
extern void prompt_bar_draw_pal(void *);
extern char *GetLocalizedString(int);
extern int sprintf(char *, const char *, ...);

/* func_0033D028 uses small data in 0033D028-g8.c. */

/* Draws the audio menu: two volume meters with labels and the third option with its value (PAL). */
void sound_screen_draw_pal(UiSoundScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *format, *first, *second;
    char *format2, *middle, *last;
    int color;
    prompt_bar_draw_pal(&object->prompts);
    color = object->selected == 0 ? (int)0x80D0D0D0 : 0x70808080;
    pair = g_sound_screen_text_pair;
    format = g_str_sound_screen_format;
    first = GetLocalizedString(0xE34);
    sprintf(buffer, format, first);
    text_draw_right_aligned_medium(0x100, 0x91, color, buffer, -1);
    bar_draw(&object->first_bar);
    color = object->selected == 1 ? (int)0x80D0D0D0 : 0x70808080;
    middle = GetLocalizedString(0xE35);
    sprintf(buffer, format, middle);
    text_draw_right_aligned_medium(0x100, 0xBE, color, buffer, -1);
    bar_draw(&object->second_bar);
    color = object->selected == 2 ? (int)0x80D0D0D0 : 0x70808080;
    format2 = g_str_toggle_menu_format;
    last = GetLocalizedString(0xE36);
    second = GetLocalizedString(pair.ids[*(int *)0x1A7C20 != 0]);
    sprintf(buffer, format2, last, second);
    text_draw_centered_medium(0x100, 0xE1, color, buffer, -1);
}


/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */


/* Destroys the prompt bar of the single-toggle menu and returns the object (PAL). */
char *subtitles_screen_construct_pal(UiToggleScreen *object)
{
    Ffb202470_FUN_0033AB50(&object->prompts);
    return object;
}



extern void F5979c03f_FUN_0033AE28 (char *object);
extern void F5979c03f_FUN_0033B018 (char *object, float x, float y);
extern int F5979c03f_FUN_002E5E58 (int a, int b, int c);

/* Updates the single-toggle menu: flips its option on X (PAL). */
int subtitles_screen_update_pal (UiToggleScreen *object, int flags)
{
  unsigned char *flag = &g_option_flag_c;
  float *vec;
  int discarded;

  F5979c03f_FUN_0033AE28 (&object->prompts);
  vec = object->position;
  F5979c03f_FUN_0033B018 (&object->prompts, vec[0], vec[1]);

  if ((flags & 0x40) && object->selected == 0)
    {
      discarded = F5979c03f_FUN_002E5E58 (4, 0, 0);
      (void) discarded;
      *flag = (*flag < 1);
    }

  return (flags >> 6) & 1;
}


extern int text_draw_centered_small(int, int, unsigned long, char *, int);

/* Draws the single-toggle menu: one option label with its current value (PAL). */
void subtitles_screen_draw_pal(UiToggleScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *first;
    char *second;
    char *format;
    int color;
    prompt_bar_draw_pal(&object->prompts);
    color = object->selected == 0 ? (int)0x80D0D0D0 : 0x70808080;
    pair = g_toggle_menu_text_pair;
    format = g_str_toggle_menu_format;
    first = GetLocalizedString(0xBAA);
    second = GetLocalizedString(pair.ids[*(unsigned char *)0x1A7C1E != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(0x100, 0xAA, color, buffer, -1);
}


/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */


/* Destroys the prompt bar of the second single-toggle menu and returns the object (PAL). */
char *controls_screen_construct_pal(UiToggleScreen *object)
{
    Ffb202470_FUN_0033AB50(&object->prompts);
    return object;
}







/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */


/* Destroys the prompt bar of the second two-toggle menu and returns the object (PAL). */
char *vibration_screen_construct_pal(UiToggleScreen *object)
{
    Ffb202470_FUN_0033AB50(&object->prompts);
    return object;
}



/* func_PAL_0033FB00, the PAL copy of func_0033DC30: the same C, with the three-string setup added. */
int vibration_screen_update_pal(UiToggleScreen *object, int flags)
{
    float *vec;
    UiPromptBar *child;
    char *text, *second;

    child = &object->prompts;
    text = GetLocalizedString(0xB72);
    second = GetLocalizedString(0xB5F);
    prompt_bar_set_texts_pal(child, text, second, GetLocalizedString(0xB60));
    prompt_bar_update_pal(child);
    vec = object->position;
    prompt_bar_set_position(child, vec[0], vec[1]);

    if ((flags & 0x40) && object->selected == 0) {
        int discarded = snd_play_from_global_bank(4, 0, 0);
        (void)discarded;
        g_option_toggle_b = (g_option_toggle_b < 1);
    }

    return (flags >> 6) & 1;
}


/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */


/* Destroys the prompt bar of the third single-toggle menu and returns the object (PAL). */
char *single_toggle_d_construct_pal(UiToggleScreen *object)
{
    Ffb202470_FUN_0033AB50(&object->prompts);
    return object;
}



/* func_PAL_0033FDF8, the PAL copy of func_0033DEE0: the same C, with the three-string setup added. */
int single_toggle_d_update_pal(UiToggleScreen *object, int flags)
{
    float *vec;
    UiPromptBar *child;
    char *text, *second;

    child = &object->prompts;
    text = GetLocalizedString(0xB72);
    second = GetLocalizedString(0xB5F);
    prompt_bar_set_texts_pal(child, text, second, GetLocalizedString(0xB60));
    prompt_bar_update_pal(child);
    vec = object->position;
    prompt_bar_set_position(child, vec[0], vec[1]);

    if ((flags & 0x40) && object->selected == 0) {
        int discarded = snd_play_from_global_bank(4, 0, 0);
        (void)discarded;
        g_option_toggle_b = (g_option_toggle_b < 1);
    }

    return (flags >> 6) & 1;
}

/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */


/* Destroys the prompt bar of the fourth single-toggle menu and returns the object (PAL). */
char *single_toggle_e_construct_pal(UiToggleScreen *object)
{
    Ffb202470_FUN_0033AB50(&object->prompts);
    return object;
}



/* func_PAL_00340038, the PAL copy of func_0033E0D8: the same C, with the three-string setup added. */
int single_toggle_e_update_pal(UiToggleScreen *object, int flags)
{
    float *vec;
    UiPromptBar *child;
    char *text, *second;

    child = &object->prompts;
    text = GetLocalizedString(0xB72);
    second = GetLocalizedString(0xB5F);
    prompt_bar_set_texts_pal(child, text, second, GetLocalizedString(0xB60));
    prompt_bar_update_pal(child);
    vec = object->position;
    prompt_bar_set_position(child, vec[0], vec[1]);

    if ((flags & 0x40) && object->selected == 0) {
        int discarded = snd_play_from_global_bank(4, 0, 0);
        (void)discarded;
        g_option_toggle_b = (g_option_toggle_b < 1);
    }

    return (flags >> 6) & 1;
}



extern int list_menu_get_selected_index_pal(int);

/* Returns the address of the selected record in the list page owner (PAL). */
int list_page_get_selected_record_pal(UiListPage *owner)
{
    int result;
    result = list_menu_get_selected_index_pal(owner);
    return (int)owner->rows + result * 0x14;
}




extern void *option_list_update_pal(char *, int);
extern void option_list_set_position_pal(char *, float, float);

/* func_PAL_00340348, the PAL copy of func_0033E3A0: the same C, with the three-string setup added and the second child moved. */
int list_page_update_pal(UiListPage *object, int flags)
{
    UiPromptBar *prompt_bar = &object->prompts;
    UiOptionList *list;
    float *position;
    char *text, *label;

    text = GetLocalizedString(0xBB1);
    label = GetLocalizedString(0xB86);
    prompt_bar_set_texts_pal(prompt_bar, text, label, GetLocalizedString(0xB60));
    prompt_bar_update_pal(prompt_bar);
    list = &object->list;
    position = object->position;
    prompt_bar_set_position(prompt_bar, position[0], position[1]);
    option_list_update_pal(list, flags);
    option_list_set_position_pal(list, (object->position)[0], (object->position)[1]);
    return (flags >> 6) & 1;
}





void prompt_bar_draw(int);

/* Draws the frame menu: its prompt bar (PAL). */
void help_log_screen_draw_pal(UiHelpLogScreen *menu) {
  prompt_bar_draw(&menu->prompts);
}

extern int func_0033AB50_1(void *);
extern char *cam_init_object_table_c(void *);
extern char *cam_init_object_table_d(void *);
extern char *cam_init_object_table_a(void *);

/* Calls twelve sub-object handlers in sequence, each with the object base plus a fixed byte offset (8, 684, 744, 816, 888, 960, 1040, 1112, 1184, 1256, 1328, 1400), then returns the object pointer. */
char *planet_screen_construct_pal(UiPlanetScreen *object)
{
    func_0033AB50_1(&object->prompts);
    cam_init_object_table_c(&object->icon);
    cam_init_object_table_d(&object->back_hint);
    cam_init_object_table_d(&object->title);
    cam_init_object_table_d(&object->info);
    cam_init_object_table_a(&object->box);
    cam_init_object_table_d(object->counters);
    cam_init_object_table_d(&object->counters[1]);
    cam_init_object_table_d(&object->counters[2]);
    cam_init_object_table_d(&object->hint);
    cam_init_object_table_d(&object->value);
    cam_init_object_table_d(&object->name_label);
    return object;
}







