#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "game/moby.h"

extern Moby *g_moby_list_head_l10;

/* Like effect_remove_family_mobys without its first three kinds, with this function's own callees. */
/* Removes the leftover effect and decoration objects of several classes from the object list. */
void cloud_destroy_leftover_objects(void) {
    Moby *object = g_moby_list_head_l10;
    int kind;
    while (object) {
        kind = object->oclass;
        if (kind == MOBY_CLASS_CLOUD_OBJECT ||
            kind == MOBY_CLASS_CLOUD_OBJECT_2 || kind == MOBY_CLASS_CLOUD_OBJECT_3 || kind == MOBY_CLASS_SPACE_PICKUP_B || kind == MOBY_CLASS_SPACE_PICKUP_HEAL ||
            kind == MOBY_CLASS_HOMING_PICKUP || kind == MOBY_CLASS_SPACE_PICKUP_A || kind == MOBY_CLASS_SPACE_PICKUP_C || kind == MOBY_CLASS_SPACE_PICKUP_D)
            DeleteMoby(object);
        object = object->next;
    }
}
