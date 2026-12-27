#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"
/* Reconstructed from retail; standalone all-placement checks pass in both USA releases (canonical name absent in PAL).
 * The lead must still verify strict linked builds. */
#include "moby_classes.h"
#include "pvars/gravity_bomb.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* Creates a Gravity Bomb projectile at the given position with the given direction and random spin. */
char *gravity_bomb_spawn_projectile(struct Moby *owner, char *position, char *direction)
{
    Moby *object = CreateMoby(MOBY_CLASS_GRAVITY_BOMB_PROJECTILE);
    GravityBombVars *state;
    float first,second;
    unsigned char stamp;
    if (object != 0) {
        state = object->pvars;
        stamp = 0xff;
        object->draw_dist = stamp;
        object->update_dist = stamp;
        object->state = 0;
        vec_copy(object->position, position);
        vec_copy(state->velocity, direction);
        object->scale = 0.01f;
        first = math_random_float_range(PER_SEC(DEG(180)),PER_SEC(DEG(360)));
        state->roll_speed = first;
        second = math_random_float_range(PER_SEC(DEG(180)),PER_SEC(DEG(360)));
        state->owner = owner;
        state->unk_18 = 0;
        state->pitch_speed = second;
        state->effect_slot = part_alloc_effect_slot(object,0,1.0f,1.0f,1.0f);
        refresh_moby_spatial_bounds(object);
    }
    return object;
}
