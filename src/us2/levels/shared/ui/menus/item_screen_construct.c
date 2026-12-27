#include "common.h"
#include "game/camera.h"

/* Initializes a chain of 14 camera/sub-object tables at fixed offsets and returns the base pointer. */
char *item_screen_construct_l00_us2(char *p)
{
    cam_init_object_table_a(p);
    cam_init_object_table_a(p + 76);
    cam_init_object_table_a(p + 152);
    cam_init_object_table_a(p + 228);
    cam_init_object_table_a(p + 304);
    cam_init_object_table_a(p + 380);
    cam_init_object_table_d(p + 456);
    cam_init_object_table_d(p + 544);
    cam_init_object_table_c(p + 632);
    cam_init_object_table_d(p + 696);
    cam_init_object_table_d(p + 784);
    cam_init_object_table_d(p + 872);
    cam_init_object_table_d(p + 960);
    cam_init_object_table_d(p + 1048);
    return p;
}

/* Same table-chain initializer, a second copy used by another menu. */
char *gadget_screen_construct_l00_us2(char *p)
{
    cam_init_object_table_a(p);
    cam_init_object_table_a(p + 76);
    cam_init_object_table_a(p + 152);
    cam_init_object_table_a(p + 228);
    cam_init_object_table_a(p + 304);
    cam_init_object_table_a(p + 380);
    cam_init_object_table_d(p + 456);
    cam_init_object_table_d(p + 544);
    cam_init_object_table_c(p + 632);
    cam_init_object_table_d(p + 696);
    cam_init_object_table_d(p + 784);
    cam_init_object_table_d(p + 872);
    cam_init_object_table_d(p + 960);
    cam_init_object_table_d(p + 1048);
    return p;
}
