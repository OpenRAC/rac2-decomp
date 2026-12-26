#include "common.h"
#include "structs/vector.h"

/* Copies the position and the rotation out of an object into two separate vectors. */
void moby_copy_pos_rot(char *object, char *out_position, char *out_rotation) {
    *(VecQuad *)out_position = *(VecQuad *)(object + 0x10);
    *(VecQuad *)out_rotation = *(VecQuad *)(object + 0xF0);
}
