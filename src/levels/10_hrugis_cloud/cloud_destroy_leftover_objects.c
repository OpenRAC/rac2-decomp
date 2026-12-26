#include "common.h"
#include "structs/moby.h"

extern unsigned char *g_cloud_object_list;
extern void DeleteMoby(void *);

/* Like func_L05_0037B108 without its first three kinds, with this function's own callees. */
/* Removes the leftover effect and decoration objects of several classes from the object list. */
void cloud_destroy_leftover_objects(void) {
    Moby *object = g_cloud_object_list;
    int kind;
    while (object) {
        kind = object->oclass;
        if (kind == 0x1315 /* moby class 4885 */ ||
            kind == 0x1327 /* moby class 4903 */ || kind == 0x1328 /* moby class 4904 */ || kind == 0x10F9 /* moby class 4345 */ || kind == 0x946 /* moby class 2374 */ ||
            kind == 0x10CF /* moby class 4303 */ || kind == 0x117C /* moby class 4476 */ || kind == 0x117D /* moby class 4477 */ || kind == 0x117F /* moby class 4479 */)
            DeleteMoby(object);
        object = object->next;
    }
}
