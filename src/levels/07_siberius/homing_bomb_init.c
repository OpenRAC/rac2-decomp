#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "pvars/homing_bomb.h"


extern float g_bomb_spin_min SDATA(D_L07_001B0FD8);
extern float g_bomb_spin_max[] NOT_SDA;

/* Sets up a newly spawned homing bomb: places it, remembers who made it, picks a random turn, and switches it to state 2. */
void homing_bomb_init(Moby *object, int owner, void *position, float rest_yaw)
{
    HomingBombVars *state = object->pvars;
    *(int *)&object->parent = owner;
    qcopy(object->position, position);
    qzero(state->pad_50);
    *(float *)((char *)((u8 *)state) + 0x20) = (float)state->info.max_health;
    state->rest_yaw = rest_yaw;
    state->turn_speed = math_random_signed_float_range(g_bomb_spin_min, g_bomb_spin_max[0]) * DEG(1);
    object->flags = (object->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    object->collision = object->pclass->collision;
    moby_set_state(object, 2, -1);
}
