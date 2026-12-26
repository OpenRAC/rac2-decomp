#include "common.h"
#include "structs/ui_pal.h"





extern void Fd1c2476b_FUN_00336320(char *p);
extern void Fd1c2476b_FUN_00336A78(char *p);
extern void Fd1c2476b_FUN_003462A8(char *p);
extern void Fd1c2476b_FUN_003463C8(char *p);
extern void Fd1c2476b_FUN_003464D0(char *p);

/* func_00345F70 is built from 00345358-layout-g8.c. */

/* func_003462A8 is built from 00345358-descriptor-g8.c for small-data access. */

/* func_003463C8 and func_003464D0 are built from 00345358-g8.c for small-data access. */


/* Draws the large menu screen parts when the menu is active. (PAL) */
void gadget_screen_draw_pal(UiGadgetScreen *menu)
{
    if (menu->enabled == 0)
        return;
    Fd1c2476b_FUN_00336320(&menu->back);
    Fd1c2476b_FUN_00336320(&menu->inner);
    Fd1c2476b_FUN_00336320(&menu->frame);
    Fd1c2476b_FUN_00336320(&menu->border);
    Fd1c2476b_FUN_00336A78(&menu->title);
    Fd1c2476b_FUN_003462A8(menu);
    Fd1c2476b_FUN_003463C8(menu);
    Fd1c2476b_FUN_003464D0(menu);
    Fd1c2476b_FUN_00336320(&menu->cursor);
    Fd1c2476b_FUN_00336A78(&menu->group_titles[0]);
    Fd1c2476b_FUN_00336A78(&menu->hint);
    Fd1c2476b_FUN_00336A78(&menu->group_titles[1]);
    Fd1c2476b_FUN_00336A78(&menu->group_titles[2]);
    Fd1c2476b_FUN_00336A78(&menu->group_titles[3]);
}


extern void *F5a9e4f98_FUN_003361A8(char *p);
extern void *F5a9e4f98_FUN_003363D0(char *p);
extern char *F5a9e4f98_FUN_00336968(char *p);
extern void *F5a9e4f98_FUN_003366D0(char *p);

/* Initializes the large menu screen parts and returns the menu. (PAL) */
void *weapon_screen_construct_pal(UiWeaponScreen *menu)
{
    F5a9e4f98_FUN_003361A8(&menu->back);
    F5a9e4f98_FUN_003361A8(&menu->inner);
    F5a9e4f98_FUN_003361A8(&menu->frame);
    F5a9e4f98_FUN_003361A8(&menu->cursor);
    F5a9e4f98_FUN_003361A8(&menu->border);
    F5a9e4f98_FUN_003361A8(&menu->panel);
    F5a9e4f98_FUN_003363D0(&menu->experience);
    F5a9e4f98_FUN_00336968(&menu->name_label);
    F5a9e4f98_FUN_00336968(&menu->ammo_label);
    F5a9e4f98_FUN_00336968(&menu->hint_label);
    F5a9e4f98_FUN_00336968(&menu->first_mark);
    F5a9e4f98_FUN_00336968(&menu->second_mark);
    F5a9e4f98_FUN_003366D0(&menu->icon);
    F5a9e4f98_FUN_003361A8(menu->extra_sprites);
    F5a9e4f98_FUN_003361A8(&menu->extra_sprites[1]);
    F5a9e4f98_FUN_003361A8(&menu->extra_sprites[2]);

    return menu;
}


extern float *widget_get_position(char *);
extern void widget_set_position(char *, float, float, float, float);
typedef struct { int x; int y; } MenuLabelOffset;
typedef struct { short a, b, c, id, e; } MenuGridEntry;
extern MenuGridEntry g_menu_item_table_first[];
extern u8 g_item_owned_flags[] __attribute__((section(".sdata")));
extern u8 g_movie_seen_flags[] __attribute__((section(".sdata")));
extern MenuLabelOffset g_menu_grid_movie_label_offset;
extern void widget_set_visible(void *, int);
extern void widget_set_visible(void *, int);

/* Updates the two small labels of the selected grid entry from its seen flags and positions them from the menu origin. (PAL) */
void weapon_screen_update_marks_pal(UiWeaponScreen *menu)
{
    MenuLabelOffset label_offset;
    UiLabel *first_label;
    UiLabel *second_label;
    float x, y, second_x, second_y;
    u8 *flags;
    int bits;
    int index = g_menu_item_table_first[menu->column + menu->row * 4].id;

    if (g_item_owned_flags[index] == 0)
        return;
    first_label = &menu->first_mark;
    label_offset = g_menu_grid_movie_label_offset;
    flags = &g_movie_seen_flags[index];
    second_label = &menu->second_mark;
    bits = flags[0] & 4;
    widget_set_visible(first_label, (flags[0] & 1) | (bits != 0));
    {
        int bits_b = flags[0] & 0x10;
        widget_set_visible(second_label, bits_b != 0);
    }
    x = (menu->position)[0] + widget_get_position(first_label)[0] + (float)label_offset.x;
    y = (menu->position)[1] + widget_get_position(first_label)[1] + (float)label_offset.y;
    widget_set_position(first_label, x, y, 0.0f, 0.0f);
    second_x = (menu->position)[0] + widget_get_position(second_label)[0] + (float)label_offset.x;
    second_y = (menu->position)[1] + widget_get_position(second_label)[1] + (float)label_offset.y;
    widget_set_position(second_label, second_x, second_y, 0.0f, 0.0f);
}



