#include "common.h"
#include "structs/ui_us2.h"

extern unsigned char g_option_flag_a __attribute__((sda));
extern unsigned char g_option_flag_b __attribute__((sda));


extern int Ffb202470_FUN_0033AB50(char *p);

/* Destroys the prompt bar of the map screen page. (USA v2.00) */
char *progressive_scan_screen_construct_us2(UiToggleScreen *object)
{
    Ffb202470_FUN_0033AB50(&object->prompts);
    return object;
}

extern void Fe524d931_FUN_0033AE28(char *p);
extern void Fe524d931_FUN_0033B018(char *p, float x, float y);
extern int Fe524d931_FUN_002E5E58(int a, int b, int c);
extern void Fe524d931_FUN_00284E40(void);
extern short Fe524d931_D_001A6480[];

/* Updates the screen adjust menu: moves the screen offset with the d-pad, clamped, and plays a sound when it changes. (USA v2.00) */
int progressive_scan_screen_update_us2(UiToggleScreen *object, int mask)
{
    UiPromptBar *sub = &object->prompts;
    short oldx;
    short oldy;
    int *v;

    Fe524d931_FUN_0033AE28(sub);
    v = (int *)object->position;
    Fe524d931_FUN_0033B018(sub, *(float *)v, *(float *)(v + 1));
    if ((mask & 0x40) != 0 && object->selected == 0)
        Fe524d931_FUN_002E5E58(4, 0, 0);
    if ((mask & 0xf000) != 0) {
        short *p = Fe524d931_D_001A6480;
        oldx = p[180];
        oldy = p[181];
        if ((mask & 0x1000) != 0) {
            ((unsigned short *)p)[181] = ((unsigned short *)p)[181] - 1;
            if ((short)((unsigned short *)p)[181] < -32)
                p[181] = -32;
        }
        if ((mask & 0x4000) != 0) {
            unsigned short *q = (unsigned short *)Fe524d931_D_001A6480;
            q[181] = q[181] + 1;
            if ((short)q[181] > 32)
                ((short *)q)[181] = 32;
        }
        if ((mask & 0x8000) != 0) {
            unsigned short *q = (unsigned short *)Fe524d931_D_001A6480;
            q[180] = q[180] - 1;
            if ((short)q[180] < -40)
                ((short *)q)[180] = -40;
        }
        if ((mask & 0x2000) != 0) {
            unsigned short *q = (unsigned short *)Fe524d931_D_001A6480;
            q[180] = q[180] + 1;
            if ((short)q[180] > 40)
                ((short *)q)[180] = 40;
        }
        {
            short *q = Fe524d931_D_001A6480;
            if (oldx != q[180] || oldy != q[181])
                Fe524d931_FUN_002E5E58(4, 0, 0);
        }
        Fe524d931_FUN_00284E40();
    }
    return (mask >> 6) & 1;
}


/* Destroys the screen adjust menu's prompt bar. (USA v2.00) */
char *widescreen_screen_construct_us2(UiToggleScreen *object)
{
    Ffb202470_FUN_0033AB50(&object->prompts);
    return object;
}


/* Destroys the on/off menu's prompt bar. (USA v2.00) */
char *camera_screen_construct_us2(UiToggleScreen *object)
{
    Ffb202470_FUN_0033AB50(&object->prompts);
    return object;
}



/* Destroys the four option menu's prompt bar. (USA v2.00) */
char *helpdesk_screen_construct_us2(UiToggleScreen *object)
{
    Ffb202470_FUN_0033AB50(&object->prompts);
    return object;
}

extern void Fc558ca70_FUN_0033AE28(char *p);
extern void Fc558ca70_FUN_0033B018(char *p, float a, float b);
extern int Fc558ca70_FUN_002E5E58(int a, int b, int c);
extern volatile unsigned char Fc558ca70_D_001A7B95 __attribute__((sda));
extern volatile unsigned char Fc558ca70_D_001A7B94 __attribute__((sda));

/* Updates the two-toggle menu: up/down changes the selected row and confirm flips that row's option byte. (USA v2.00) */
int helpdesk_screen_update_us2(UiToggleScreen *object, int buttons)
{
    UiPromptBar *child = &object->prompts;
    float *vec;
    int value;

    Fc558ca70_FUN_0033AE28(child);
    vec = object->position;
    Fc558ca70_FUN_0033B018(child, vec[0], vec[1]);
    if (buttons & 0x1000) {
        Fc558ca70_FUN_002E5E58(3, 0, 0);
        value = object->selected;
        object->selected = (value + 1) % 2;
    } else if (buttons & 0x4000) {
        Fc558ca70_FUN_002E5E58(3, 0, 0);
        value = object->selected;
        object->selected = (value + 1) % 2;
    } else if (buttons & 0x40) {
        Fc558ca70_FUN_002E5E58(4, 0, 0);
        switch (object->selected) {
        case 0:
            Fc558ca70_D_001A7B95 = Fc558ca70_D_001A7B95 == 0;
            break;
        case 1:
            Fc558ca70_D_001A7B94 = Fc558ca70_D_001A7B94 == 0;
            break;
        }
    }
    return (buttons >> 6) & 1;
}


extern int prompt_bar_construct(int);

/* Destroys the two-toggle menu's prompt bar and its two sub-objects. (USA v2.00) */
char *sound_screen_construct_us2(UiSoundScreen *object)
{
    extern void *bar_construct(void *);
    prompt_bar_construct(&object->prompts);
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
extern void prompt_bar_draw_us2(void *);
extern char *GetLocalizedString(int);
extern int sprintf(char *, const char *, ...);
extern SolTextPair g_toggle_menu_text_pair;
extern char g_str_toggle_menu_format[];
extern void prompt_bar_draw_us2(void *);
extern char *GetLocalizedString(int);
extern int sprintf(char *, const char *, ...);

/* func_0033D028 uses small data in 0033D028-g8.c. */

/* Draws the audio menu: two volume bars and a toggle line, the selected row highlighted. (USA v2.00) */
void sound_screen_draw_us2(UiSoundScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *format, *first, *second;
    char *format2, *middle, *last;
    int color;
    prompt_bar_draw_us2(&object->prompts);
    color = object->selected == 0 ? (int)0x80D0D0D0 : 0x70808080;
    pair = g_sound_screen_text_pair;
    format = g_str_sound_screen_format;
    first = GetLocalizedString(0x2DA5);
    sprintf(buffer, format, first);
    text_draw_right_aligned_medium(0x100, 0x91, color, buffer, -1);
    bar_draw(&object->first_bar);
    color = object->selected == 1 ? (int)0x80D0D0D0 : 0x70808080;
    middle = GetLocalizedString(0x2DA6);
    sprintf(buffer, format, middle);
    text_draw_right_aligned_medium(0x100, 0xBE, color, buffer, -1);
    bar_draw(&object->second_bar);
    color = object->selected == 2 ? (int)0x80D0D0D0 : 0x70808080;
    format2 = g_str_toggle_menu_format;
    last = GetLocalizedString(0x2DA7);
    second = GetLocalizedString(pair.ids[*(int *)0x1A7BA0 != 0]);
    sprintf(buffer, format2, last, second);
    text_draw_centered_medium(0x100, 0xE1, color, buffer, -1);
}


/* Destroys the single-toggle menu's prompt bar. (USA v2.00) */
char *subtitles_screen_construct_us2(UiToggleScreen *object)
{
    Ffb202470_FUN_0033AB50(&object->prompts);
    return object;
}

extern void F5979c03f_FUN_0033AE28 (char *object);
extern void F5979c03f_FUN_0033B018 (char *object, float x, float y);
extern int F5979c03f_FUN_002E5E58 (int a, int b, int c);

/* Updates the single-toggle menu: confirm flips its option byte. (USA v2.00) */
int subtitles_screen_update_us2 (UiToggleScreen *object, int flags)
{
  unsigned char *flag = &g_option_flag_a;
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

/* Draws the single-toggle menu's option line. (USA v2.00) */
void subtitles_screen_draw_us2(UiToggleScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *first;
    char *second;
    char *format;
    int color;
    prompt_bar_draw_us2(&object->prompts);
    color = object->selected == 0 ? (int)0x80D0D0D0 : 0x70808080;
    pair = g_toggle_menu_text_pair;
    format = g_str_toggle_menu_format;
    first = GetLocalizedString(0x2C2F);
    second = GetLocalizedString(pair.ids[*(unsigned char *)0x1A7B9E != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(0x100, 0xAA, color, buffer, -1);
}


/* Destroys the second single-toggle menu's prompt bar. (USA v2.00) */
char *controls_screen_construct_us2(UiToggleScreen *object)
{
    Ffb202470_FUN_0033AB50(&object->prompts);
    return object;
}



/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */


/* Destroys a two-toggle menu's prompt bar. (USA v2.00) */
char *vibration_screen_construct_us2(UiToggleScreen *object)
{
    Ffb202470_FUN_0033AB50(&object->prompts);
    return object;
}



/* Updates a single-toggle menu: confirm flips its option byte. (USA v2.00) */
int vibration_screen_update_us2 (UiToggleScreen *object, int flags)
{
  unsigned char *flag = &g_option_flag_b;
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



/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */


/* Destroys a single-toggle menu's prompt bar. (USA v2.00) */
char *single_toggle_d_construct_us2(UiToggleScreen *object)
{
    Ffb202470_FUN_0033AB50(&object->prompts);
    return object;
}



/* Updates a single-toggle menu: confirm flips its option byte. (USA v2.00) */
int single_toggle_d_update_us2 (UiToggleScreen *object, int flags)
{
  unsigned char *flag = &g_option_flag_b;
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


/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */


/* Destroys a single-toggle menu's prompt bar. (USA v2.00) */
char *single_toggle_e_construct_us2(UiToggleScreen *object)
{
    Ffb202470_FUN_0033AB50(&object->prompts);
    return object;
}



/* Updates a single-toggle menu: confirm flips its option byte. (USA v2.00) */
int single_toggle_e_update_us2 (UiToggleScreen *object, int flags)
{
  unsigned char *flag = &g_option_flag_b;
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




extern int list_menu_get_selected_index_us2(int);

/* Returns the list page's record at the selected index. (USA v2.00) */
int list_page_get_selected_record_us2(UiListPage *owner)
{
    int result;
    result = list_menu_get_selected_index_us2(owner);
    return (int)owner->rows + result * 0x14;
}



/* Gives the list widget its records and remembers them. (USA v2.00) */
void list_page_set_records_us2(UiListPage *owner, float *records)
{
    extern void option_list_set_rows_us2(unsigned char *, float *);
    option_list_set_rows_us2(&owner->list, records);
    owner->rows = records;
}


extern void prompt_bar_update_us2(char *);
extern void prompt_bar_set_position(char *, float, float);
extern int list_menu_update_selection_us2(char *, int);
extern void option_list_set_position_us2(char *, float, float);
extern void prompt_bar_update_us2(char *p);
extern void prompt_bar_set_position(char *p, float x, float y);

/* Updates the list page: places the prompt bar and passes the input to the list. (USA v2.00) */
int list_page_update_us2(UiListPage *object, int flags)
{
    UiPromptBar *first = &object->prompts;
    UiOptionList *second;
    float *position;
    prompt_bar_update_us2(first);
    second = &object->list;
    position = object->position;
    prompt_bar_set_position(first, position[0], position[1]);
    list_menu_update_selection_us2(second, flags);
    option_list_set_position_us2(second, (object->position)[0], (object->position)[1]);
    return (flags >> 6) & 1;
}





/* Updates a simple page: places the prompt bar and returns whether confirm is pressed. (USA v2.00) */
int help_log_screen_update_us2(UiHelpLogScreen *object, int flags)
{
    UiPromptBar *p = &object->prompts;
    float *v;
    prompt_bar_update_us2(p);
    v = object->position;
    prompt_bar_set_position(p, v[0], v[1]);
    return (flags >> 6) & 1;
}


void prompt_bar_draw(int);

/* Draws the page's prompt bar. (USA v2.00) */
void help_log_screen_draw_us2(UiHelpLogScreen *param_1) {
  prompt_bar_draw(&param_1->prompts);
}

extern int func_0033AB50_1(void *);
extern char *cam_init_object_table_c(void *);
extern char *cam_init_object_table_d(void *);
extern char *cam_init_object_table_a(void *);

/* Calls twelve sub-object handlers in sequence, each with the object base plus a fixed byte offset (8, 684, 744, 816, 888, 960, 1040, 1112, 1184, 1256, 1328, 1400), then returns the object pointer. */
char *planet_screen_construct_us2(UiPlanetScreen *object)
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





