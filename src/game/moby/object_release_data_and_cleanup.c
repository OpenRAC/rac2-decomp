#include "common.h"
#include "game/text.h"


extern char g_object_release_vtable[];
extern void object_reset_type_and_free(void *, int);

typedef struct ObjectView {
    void *f00;
    void *f04;
    char pad08[0x20];
    unsigned char *f28;
    unsigned char *f2C;
} ObjectView;

/* Sets the object type pointer, releases the attached data and runs the shared base cleanup. */
void object_release_data_and_cleanup(ObjectView *obj, int flags)
{
    obj->f04 = g_object_release_vtable;
    pool_free_cell(obj->f2C, obj->f28);
    object_reset_type_and_free(obj, flags);
}
