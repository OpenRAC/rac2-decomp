#include "common.h"
#include "structs/ui.h"

extern int list_menu_get_selected_index(int);

extern int option_list_get_selected(unsigned char *);

/* Qwen draft (branch qwen/autonomy, 4419d477), checked by tools/check.py */
void prompt_bar_draw(int);

extern int func_0033AB50_1(void *);

extern char *cam_init_object_table_c(void *);

extern char *cam_init_object_table_d(void *);

extern char *cam_init_object_table_a(void *);

/* Returns the index of the selected entry in the menu list. */
int list_menu_get_selected_index(int owner)
{
    return option_list_get_selected(&((UiListPage *)owner)->list);
}

/* Gives the menu list its entries and remembers where they are. */
void list_page_set_records(UiListPage *owner, float *records)
{
    extern void option_list_set_rows(unsigned char *, float *);
    option_list_set_rows(&owner->list, records);
    owner->rows = records;
}

extern void prompt_bar_update(char *);
extern void prompt_bar_set_position(char *, float, float);
extern void *option_list_update(char *, int);
extern void option_list_set_position(char *, float, float);

/* Handles input for the list menu page and keeps the list in place. */
int list_page_update(UiListPage *object, int flags)
{
    UiPromptBar *first = &object->prompts;
    UiOptionList *second;
    float *position;
    prompt_bar_update(first);
    second = &object->list;
    position = object->position;
    prompt_bar_set_position(first, position[0], position[1]);
    option_list_update(second, flags);
    option_list_set_position(second, (object->position)[0], (object->position)[1]);
    return (flags >> 6) & 1;
}



extern int prompt_bar_construct(void *);
extern void *label_construct(void *);

/* Cleans up a menu page that has a list. */
char *help_log_screen_construct(UiHelpLogScreen *object) {
    prompt_bar_construct(&object->prompts);
    label_construct(&object->label);
    return object;
}




extern void prompt_bar_update(char *p);
extern void prompt_bar_set_position(char *p, float x, float y);

/* Keeps the simple menu page in place and reports if confirm was pressed. */
int help_log_screen_update(UiHelpLogScreen *object, int flags)
{
    UiPromptBar *p = &object->prompts;
    float *v;
    prompt_bar_update(p);
    v = object->position;
    prompt_bar_set_position(p, v[0], v[1]);
    return (flags >> 6) & 1;
}

/* Draws the frame of a menu page. */
void help_log_screen_draw(UiHelpLogScreen *object) {
  prompt_bar_draw(&object->prompts);
}

/* Calls twelve sub-object handlers in sequence, each with the object base plus a fixed byte offset (8, 684, 744, 816, 888, 960, 1040, 1112, 1184, 1256, 1328, 1400), then returns the object pointer. */
/* Cleans up a menu page made of a frame and eleven text parts. */
char *planet_screen_construct(UiPlanetScreen *object)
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
