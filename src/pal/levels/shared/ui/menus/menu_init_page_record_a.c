#include "common.h"
#include "structs/ui_pal.h"
#include "game/ui.h"
#include "game/text.h"
#include "game/audio.h"
#include "game/gameplay.h"


/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *menu_init_page_record_a_pal(char *object)
{
    prompt_bar_construct(object + 8);
    return object;
}


/* Tears down the prompt bar at +8 and returns the page object. */
char *menu_init_page_record_b_pal(char *object)
{
    Ffb202470_FUN_0033AB50(object + 8);
    return object;
}


/* Tears down the prompt bar at +8 and returns the page object. */
char *menu_init_page_record_c_pal(char *object)
{
    Ffb202470_FUN_0033AB50(object + 8);
    return object;
}


/* Tears down the prompt bar at +8 and returns the page object. */
char *menu_init_page_record_d_pal(char *object)
{
    Ffb202470_FUN_0033AB50(object + 8);
    return object;
}


extern void Fc558ca70_FUN_0033AE28(char *p);
extern void Fc558ca70_FUN_0033B018(char *p, float a, float b);
extern int Fc558ca70_FUN_002E5E58(int a, int b, int c);
extern volatile unsigned char Fc558ca70_D_001A7B95 __attribute__((sda));
extern volatile unsigned char Fc558ca70_D_001A7B94 __attribute__((sda));

/* Input handler for a two-option toggle page: moves the selection with the d-pad and flips the selected option flag on X. */
int menu_handle_page_input_a_pal(UiToggleScreen *object, int buttons)
{
    UiPromptBar *child = &object->prompts;
    float *pos;
    int choice;

    Fc558ca70_FUN_0033AE28(child);
    pos = object->position;
    Fc558ca70_FUN_0033B018(child, pos[0], pos[1]);
    if (buttons & 0x1000) {
        Fc558ca70_FUN_002E5E58(3, 0, 0);
        choice = object->selected;
        object->selected = (choice + 1) % 2;
    } else if (buttons & 0x4000) {
        Fc558ca70_FUN_002E5E58(3, 0, 0);
        choice = object->selected;
        object->selected = (choice + 1) % 2;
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


/* Tears down the prompt bar at +8 and returns the page object. */
char *menu_init_page_record_e_pal(char *object)
{
    Ffb202470_FUN_0033AB50(object + 8);
    return object;
}


/* Tears down the prompt bar at +8 and returns the page object. */
char *menu_init_page_record_f_pal(char *object)
{
    Ffb202470_FUN_0033AB50(object + 8);
    return object;
}


/* Tears down the prompt bar at +8 and returns the page object. */
char *menu_init_page_record_g_pal(char *object)
{
    Ffb202470_FUN_0033AB50(object + 8);
    return object;
}


extern void prompt_bar_set_texts_pal(void *, int, int, int);
extern void prompt_bar_update_pal(void *);
extern void mem_store_two_floats_through_cell(void *, float, float);
extern unsigned char g_option_toggle_b __attribute__((sda));

/* menu_update_two_part_flags_a_pal, the PAL copy of menu_update_two_part_flags_a: the same C, with the child's three
   text_a ids set up first and the two object fields 0x30 further on. */
int menu_update_two_part_flags_a_pal(char *object, int buttons)
{
    float *pos;
    char *child = object + 8;
    int text_a, text_b;

    text_a = GetLocalizedString(0xB72);
    text_b = GetLocalizedString(0xB5F);
    prompt_bar_set_texts_pal(child, text_a, text_b, GetLocalizedString(0xB60));
    prompt_bar_update_pal(child);
    pos = *(float **)(object + 0x2DC);
    mem_store_two_floats_through_cell(child, pos[0], pos[1]);

    if ((buttons & 0x40) && *(int *)(object + 0x2D8) == 0) {
        int sound = snd_play_from_global_bank(4, 0, 0);
        (void)sound;
        g_option_toggle_b = (g_option_toggle_b < 1);
    }

    return (buttons >> 6) & 1;
}


/* Tears down the prompt bar at +8 and returns the page object. */
char *menu_init_sub_object_a_pal(char *object)
{
    Ffb202470_FUN_0033AB50(object + 8);
    return object;
}


/* menu_update_two_part_flags_b_pal, the PAL copy of menu_update_two_part_flags_b: the same C, with the child's three
   text_a ids set up first and the two object fields 0x30 further on. */
int menu_update_two_part_flags_b_pal(char *object, int buttons)
{
    float *pos;
    char *child = object + 8;
    int text_a, text_b;

    text_a = GetLocalizedString(0xB72);
    text_b = GetLocalizedString(0xB5F);
    prompt_bar_set_texts_pal(child, text_a, text_b, GetLocalizedString(0xB60));
    prompt_bar_update_pal(child);
    pos = *(float **)(object + 0x2DC);
    mem_store_two_floats_through_cell(child, pos[0], pos[1]);

    if ((buttons & 0x40) && *(int *)(object + 0x2D8) == 0) {
        int sound = snd_play_from_global_bank(4, 0, 0);
        (void)sound;
        g_option_toggle_b = (g_option_toggle_b < 1);
    }

    return (buttons >> 6) & 1;
}


/* Tears down the prompt bar at +8 and returns the page object. */
char *menu_init_sub_object_b_pal(char *object)
{
    Ffb202470_FUN_0033AB50(object + 8);
    return object;
}


/* menu_update_two_part_flags_c_pal, the PAL copy of menu_update_two_part_flags_c: as menu_update_two_part_flags_b_pal. */
int menu_update_two_part_flags_c_pal(char *object, int buttons)
{
    float *pos;
    char *child = object + 8;
    int text_a, text_b;

    text_a = GetLocalizedString(0xB72);
    text_b = GetLocalizedString(0xB5F);
    prompt_bar_set_texts_pal(child, text_a, text_b, GetLocalizedString(0xB60));
    prompt_bar_update_pal(child);
    pos = *(float **)(object + 0x2DC);
    mem_store_two_floats_through_cell(child, pos[0], pos[1]);

    if ((buttons & 0x40) && *(int *)(object + 0x2D8) == 0) {
        int sound = snd_play_from_global_bank(4, 0, 0);
        (void)sound;
        g_option_toggle_b = (g_option_toggle_b < 1);
    }

    return (buttons >> 6) & 1;
}

extern void *prompt_bar_construct_pal(void *);
extern unsigned long long option_list_construct(void *);

/* Tears down the prompt bar and the text_b sub-object of the page and returns the page object. */
void *menu_init_two_sub_objects_pal(char *object) {
    prompt_bar_construct_pal(object + 0x8);
    option_list_construct(object + 0x2E0);
    return object;
}


extern void *cam_init_object_table_d(void *);

/* Tears down the prompt bar and the text_b sub-object of the page and returns the page object. */
void *menu_visit_two_sub_objects_pal(char *object) {
    prompt_bar_construct_pal(object + 0x8);
    cam_init_object_table_d(object + 0x2E0);
    return object;
}


void menu_get_sub_object_value_pal(char *object)
{
    prompt_bar_draw(object + 8);
}
