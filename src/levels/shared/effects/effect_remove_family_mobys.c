#include "common.h"
#include "structs/moby.h"

extern unsigned char *g_moby_l05_list_head;
extern void DeleteMoby(void *);

/* Retire each active object belonging to this effect family. */
void effect_remove_family_mobys(void) {
    Moby *object = g_moby_l05_list_head;
    int kind;
    while (object) {
        kind = object->oclass;
        if (kind == 0x1173 || kind == 0x12D8 || kind == 0x974 || kind == 0x1161 ||
            kind == 0x1182 || kind == 0x1191 || kind == 0x10F9 || kind == 0x946 ||
            kind == 0x10CF || kind == 0x117C || kind == 0x117D || kind == 0x117F)
            DeleteMoby(object);
        object = object->next;
    }
}
