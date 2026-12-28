#include "common.h"

/* Stores a value in the first of two adjacent object fields. */
void hud_set_has_fixed_weapon_jp(char *object, int value) {
    *(int *)(object + 0x159c) = value;
}
