#include "common.h"
#include "pvars/hover_enemy.h"
#include "structs/moby.h"

extern void FastVecSub(void *, void *, void *);
extern unsigned int moby_get_motion_params(unsigned int);
extern float moby_turn_toward_direction(void *, unsigned int, void *, int);

/* Turns the object to face its target object. */
void moby_turn_toward_target(Moby *object)
{
    HoverEnemyVars *data = object->pvars;
    Moby *other = (void *)data->aim.moby;
    if (other != 0) {
        float vector[4];
        FastVecSub(vector, (float *)(other->position), object->position);
        moby_turn_toward_direction(object, moby_get_motion_params((unsigned int)object), vector, 0);
    }
}
