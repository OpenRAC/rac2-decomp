#include "common.h"
#include "structs/moby.h"
#include "pvars/homing_bomb.h"
extern float g_bomb_spin_min SDATA(D_L07_001B0FD8);
extern float g_bomb_spin_max[] NOT_SDA;
extern float math_random_signed_float_range(float, float);
extern void moby_set_state(void *, int, int);

/* Sets up a newly spawned homing bomb: places it, remembers who made it, picks a random turn, and switches it to state 2. */
void homing_bomb_init(Moby *object, int owner, void *position, float rest_yaw)
{
    HomingBombVars *state = object->pvars;
    *(int *)&object->parent = owner;
    qcopy(object->position, position);
    qzero((char *)state + 0x50);
    *(float *)((char *)state + 0x20) = (float)state->unk_24;
    state->rest_yaw = rest_yaw;
    state->unk_64 = math_random_signed_float_range(g_bomb_spin_min, g_bomb_spin_max[0]) * 0.01745329424738884f;
    object->flags = (object->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    object->collision = object->pclass->collision;
    moby_set_state(object, 2, -1);
}
