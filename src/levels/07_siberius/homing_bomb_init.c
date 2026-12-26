#include "common.h"
#include "structs/moby.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct HomingBombVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x3A];
    /* 0x60 */ f32 rest_yaw;
    /* 0x64 */ f32 unk_64;
} HomingBombVars;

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
