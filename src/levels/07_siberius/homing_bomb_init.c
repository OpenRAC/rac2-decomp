#include "common.h"
#include "structs/moby.h"
extern float g_bomb_spin_min SDATA(D_L07_001B0FD8);
extern float g_bomb_spin_max[] NOT_SDA;
extern float math_random_signed_float_range(float, float);
extern void moby_set_state(void *, int, int);

/* Sets up a newly spawned homing bomb: places it, remembers who made it, picks a random turn, and switches it to state 2. */
void homing_bomb_init(Moby *object, int owner, void *position, float rest_yaw)
{
    char *state = object->pvars;
    *(int *)&object->parent = owner;
    qcopy(object->position, position);
    qzero(state + 0x50);
    *(float *)(state + 0x20) = (float)*(short *)(state + 0x24);
    *(float *)(state + 0x60) = rest_yaw;
    *(float *)(state + 0x64) = math_random_signed_float_range(g_bomb_spin_min, g_bomb_spin_max[0]) * 0.01745329424738884f;
    object->flags = (object->flags & 0xffbe) | 0x1000;
    object->collision = *(int *)(object->pclass + 0x10);
    moby_set_state(object, 2, -1);
}
