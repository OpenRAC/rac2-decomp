#include "common.h"
#include "structs/ui_us2.h"





extern void Fd1c2476b_FUN_00336320(char *p);
extern void Fd1c2476b_FUN_00336A78(char *p);
extern void Fd1c2476b_FUN_003462A8(char *p);
extern void Fd1c2476b_FUN_003463C8(char *p);
extern void Fd1c2476b_FUN_003464D0(char *p);

/* func_00345F70 is built from 00345358-layout-g8.c. */

/* func_003462A8 is built from 00345358-descriptor-g8.c for small-data access. */

/* func_003463C8 and func_003464D0 are built from 00345358-g8.c for small-data access. */


/* Draws the large menu screen: its parts and three item grid pages, when it is active (USA v2.00 copy). */
void gadget_screen_draw_us2(char *menu)
{
    if (*(int *)(menu + 0x4F8) == 0)
        return;
    Fd1c2476b_FUN_00336320(menu);
    Fd1c2476b_FUN_00336320(menu + 76);
    Fd1c2476b_FUN_00336320(menu + 152);
    Fd1c2476b_FUN_00336320(menu + 228);
    Fd1c2476b_FUN_00336A78(menu + 456);
    Fd1c2476b_FUN_003462A8(menu);
    Fd1c2476b_FUN_003463C8(menu);
    Fd1c2476b_FUN_003464D0(menu);
    Fd1c2476b_FUN_00336320(menu + 380);
    Fd1c2476b_FUN_00336A78(menu + 784);
    Fd1c2476b_FUN_00336A78(menu + 696);
    Fd1c2476b_FUN_00336A78(menu + 872);
    Fd1c2476b_FUN_00336A78(menu + 960);
    Fd1c2476b_FUN_00336A78(menu + 1048);
}


extern void *F449e2f67_FUN_003361A8(char *p);
extern char *F449e2f67_FUN_00336968(char *p);
extern void *F449e2f67_FUN_003366D0(char *p);
extern void *bar_construct(char *p);
extern char *label_construct(char *p);
extern void *icon_construct(char *p);

extern void *sprite_construct(char *p);

/* Constructs the parts of the large menu screen (USA v2.00 copy). */
char *weapon_screen_construct_us2(UiWeaponScreen *menu)
{
    sprite_construct(&menu->back);
    sprite_construct(&menu->inner);
    sprite_construct(&menu->frame);
    sprite_construct(&menu->cursor);
    sprite_construct(&menu->border);
    sprite_construct(&menu->panel);
    bar_construct(&menu->experience);
    label_construct(&menu->name_label);
    label_construct(&menu->ammo_label);
    label_construct(&menu->description_label);
    icon_construct(&menu->icon);
    sprite_construct(menu->extra_sprites);
    sprite_construct(&menu->extra_sprites[1]);
    sprite_construct(&menu->extra_sprites[2]);
    return menu;
}






