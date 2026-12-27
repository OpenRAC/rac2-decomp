#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "game/moby.h"

extern Moby *g_moby_list_head_l05;

/* Retire each active object belonging to this effect family. */
void effect_remove_family_mobys(void) {
    Moby *object = g_moby_list_head_l05;
    int kind;
    while (object) {
        kind = object->oclass;
        if (kind == MOBY_CLASS_HOMING_PROJECTILE_3 || kind == MOBY_CLASS_HOMING_PROJECTILE_4 || kind == 0x974 || kind == 0x1161 ||
            kind == MOBY_CLASS_PROJECTILE_4 || kind == MOBY_CLASS_TRAILING_PROJECTILE || kind == 0x10F9 || kind == 0x946 ||
            kind == MOBY_CLASS_HOMING_PICKUP || kind == 0x117C || kind == 0x117D || kind == 0x117F)
            DeleteMoby(object);
        object = object->next;
    }
}
