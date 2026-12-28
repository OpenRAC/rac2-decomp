#include "common.h"

/* Stores a value in the second of two adjacent object fields. */
void hud_set_fixed_weapon_kr(char *object, int value) {
    *(int *)(object + 0x15a0) = value;
}
