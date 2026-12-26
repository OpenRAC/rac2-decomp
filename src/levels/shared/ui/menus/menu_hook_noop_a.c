#include "common.h"
#include "structs/ui.h"

extern unsigned char g_toggle_option_b __attribute__((sda));

extern void prompt_bar_set_texts_enabled(unsigned char *owner, int value);

extern int prompt_bar_construct(char *p);

extern void func_0033AE28_2(char *p);

extern void func_L00_00430948_3(char *p, float a, float b);

extern int func_002E5E58_3(int a, int b, int c);

extern volatile unsigned char g_toggle_option_a __attribute__((sda));

extern volatile unsigned char g_subtitles_option __attribute__((sda));

extern void prompt_bar_update (char *object);

extern void func_L00_00430948_1 (char *object, float x, float y);

extern int func_002E5E58_1 (int a, int b, int c);

extern void func_0033AE28_1(char *p);

extern void func_L00_00430948_2(char *p, float a, float b);

extern int func_002E5E58_2(int a, int b, int c);

extern volatile unsigned char D_001A7BB2_1 __attribute__((sda));

extern volatile unsigned char g_weapon_wheel_enabled __attribute__((sda));

/* Does nothing. */
void menu_hook_noop_a(void)
{
}

/* Does nothing. */
void menu_hook_noop_b(void)
{
}

/* Does nothing. */
void menu_hook_noop_c(void)
{
}


/* Forward owner+8 and the supplied signed word to the measured two-argument setter. */
void menu_forward_value_setter(unsigned char *owner, int value)
{
    prompt_bar_set_texts_enabled(owner + 8, value);
}






/* Store the two scalar floating arguments through the supplied pointer cell; original game role is unknown. */
void mem_store_two_floats_through_cell(float first, float second, float **cell)
{
    (*cell)[0] = first;
    (*cell)[1] = second;
}



/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *menu_init_page_record_a(char *object)
{
    prompt_bar_construct(object + 8);
    return object;
}


/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *menu_init_page_record_b(char *object)
{
    prompt_bar_construct(object + 8);
    return object;
}


/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *menu_init_page_record_c(char *object)
{
    prompt_bar_construct(object + 8);
    return object;
}


/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *menu_init_page_record_d(char *object)
{
    prompt_bar_construct(object + 8);
    return object;
}


/* Handles input for a two-row options page: up or down moves the selection, and cross toggles
   the selected option (the first option byte or subtitles). Returns 1 when cross is pressed. */
int menu_handle_page_input_a(UiToggleScreen *page, int buttons)
{
    UiPromptBar *prompt_bar = &page->prompts;
    float *position;
    int row;

    func_0033AE28_2(prompt_bar);
    position = page->position;
    func_L00_00430948_3(prompt_bar, position[0], position[1]);
    if (buttons & 0x1000) {
        func_002E5E58_3(3, 0, 0);
        row = page->selected;
        page->selected = (row + 1) % 2;
    } else if (buttons & 0x4000) {
        func_002E5E58_3(3, 0, 0);
        row = page->selected;
        page->selected = (row + 1) % 2;
    } else if (buttons & 0x40) {
        func_002E5E58_3(4, 0, 0);
        switch (page->selected) {
        case 0:
            g_toggle_option_a = g_toggle_option_a == 0;
            break;
        case 1:
            g_subtitles_option = g_subtitles_option == 0;
            break;
        }
    }
    return (buttons >> 6) & 1;
}


/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *menu_init_page_record_e(char *object)
{
    prompt_bar_construct(object + 8);
    return object;
}


/* Updates a one-row options page: cross on row 0 toggles an option byte. Returns 1 when cross is
   pressed. */
int menu_handle_page_input_b (char *page, int buttons)
{
  unsigned char *option = &g_toggle_option_b;
  float *position;
  int discarded;

  prompt_bar_update (page + 8);
  position = *(float **) (page + 0x2AC);
  func_L00_00430948_1 (page + 8, position[0], position[1]);

  if ((buttons & 0x40) && *(int *) (page + 0x2A8) == 0)
    {
      discarded = func_002E5E58_1 (4, 0, 0);
      (void) discarded;
      *option = (*option < 1);
    }

  return (buttons >> 6) & 1;
}

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *menu_init_page_record_f(char *object)
{
    prompt_bar_construct(object + 8);
    return object;
}


/* Handles input for a two-row options page: up or down moves the selection, and cross toggles
   the selected option (the first option byte or the weapon wheel). Returns 1 when cross is
   pressed. */
int menu_handle_page_input_c(char *page, int buttons)
{
    char *prompt_bar = page + 8;
    float *position;
    int row;

    func_0033AE28_1(prompt_bar);
    position = *(float **)(page + 0x2AC);
    func_L00_00430948_2(prompt_bar, position[0], position[1]);
    if (buttons & 0x1000) {
        func_002E5E58_2(3, 0, 0);
        row = *(int *)(page + 0x2A8);
        *(int *)(page + 0x2A8) = (row + 1) % 2;
    } else if (buttons & 0x4000) {
        func_002E5E58_2(3, 0, 0);
        row = *(int *)(page + 0x2A8);
        *(int *)(page + 0x2A8) = (row + 1) % 2;
    } else if (buttons & 0x40) {
        func_002E5E58_2(4, 0, 0);
        switch (*(int *)(page + 0x2A8)) {
        case 0:
            D_001A7BB2_1 = D_001A7BB2_1 == 0;
            break;
        case 1:
            g_weapon_wheel_enabled = g_weapon_wheel_enabled == 0;
            break;
        }
    }
    return (buttons >> 6) & 1;
}

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *menu_init_page_record_g(char *object)
{
    prompt_bar_construct(object + 8);
    return object;
}

