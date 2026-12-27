#include "common.h"
#include "game/camera.h"

/* Initializes a chain of 14 camera/sub-object tables at fixed offsets and returns the base pointer. */
char *item_screen_construct_l00_us2(char *p)
{
    sprite_construct_l00(p);
    sprite_construct_l00(p + 76);
    sprite_construct_l00(p + 152);
    sprite_construct_l00(p + 228);
    sprite_construct_l00(p + 304);
    sprite_construct_l00(p + 380);
    label_construct_l00(p + 456);
    label_construct_l00(p + 544);
    icon_construct_l00(p + 632);
    label_construct_l00(p + 696);
    label_construct_l00(p + 784);
    label_construct_l00(p + 872);
    label_construct_l00(p + 960);
    label_construct_l00(p + 1048);
    return p;
}

/* Same table-chain initializer, a second copy used by another menu. */
char *gadget_screen_construct_l00_us2(char *p)
{
    sprite_construct_l00(p);
    sprite_construct_l00(p + 76);
    sprite_construct_l00(p + 152);
    sprite_construct_l00(p + 228);
    sprite_construct_l00(p + 304);
    sprite_construct_l00(p + 380);
    label_construct_l00(p + 456);
    label_construct_l00(p + 544);
    icon_construct_l00(p + 632);
    label_construct_l00(p + 696);
    label_construct_l00(p + 784);
    label_construct_l00(p + 872);
    label_construct_l00(p + 960);
    label_construct_l00(p + 1048);
    return p;
}
