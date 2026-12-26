#include "common.h"
#include "units.h"
#include "pvars/particle_burst.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/audio.h"

extern void SpawnTintedEffects(void *, void *, float, int, int, void *, float, float, unsigned int, float, void *);

/* Idle, active, and terminal states of an effect emitter. */
/* Updates an effect object (moby class 4808): it waits to be hit, then throws out a burst of particles and disappears. */
void particle_burst_update(Moby *object)
{
    ParticleBurstVars *state = object->pvars;
    Vec4 velocity;
    switch (object->state) {
    case 0:
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (moby_get_hit(object, 0x4010000, 0) != 0 && state->unbreakable == 0)
            moby_set_state(object, 2, -1);
        object->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        velocity.q = 0;
        velocity.f[2] = -PER_SEC(3);
        SpawnTintedEffects(object, object->position, 1.5f, 0x12, 1, &velocity, 3.0f, 0.75f, 0x80404040, 1.5f, 0);
        part_spawn_scaled_bolts(object, 1, 0.0f);
        PlayMobySound(0, 0, (char *)object);
        DeleteMoby(object);
        break;
    }
}
