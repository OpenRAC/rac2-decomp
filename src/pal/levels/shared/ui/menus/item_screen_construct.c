#include "common.h"


/* Initialises the chain of sub-objects (six at 76-byte steps, then the larger ones) and returns the base pointer. */
char *item_screen_construct_l00_pal(char *p)
{
    sprite_construct(p);
    sprite_construct(p + 76);
    sprite_construct(p + 152);
    sprite_construct(p + 228);
    sprite_construct(p + 304);
    sprite_construct(p + 380);
    label_construct(p + 456);
    label_construct(p + 544);
    icon_construct(p + 632);
    label_construct(p + 696);
    label_construct(p + 784);
    label_construct(p + 872);
    label_construct(p + 960);
    label_construct(p + 1048);
    return p;
}


/* Initialises the chain of sub-objects (six at 76-byte steps, then the larger ones) and returns the base pointer. */
char *gadget_screen_construct_l00_pal(char *p)
{
    sprite_construct(p);
    sprite_construct(p + 76);
    sprite_construct(p + 152);
    sprite_construct(p + 228);
    sprite_construct(p + 304);
    sprite_construct(p + 380);
    label_construct(p + 456);
    label_construct(p + 544);
    icon_construct(p + 632);
    label_construct(p + 696);
    label_construct(p + 784);
    label_construct(p + 872);
    label_construct(p + 960);
    label_construct(p + 1048);
    return p;
}
