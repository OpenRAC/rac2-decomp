#include "common.h"
#include "pvars/particle_burst.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void moby_set_state(unsigned char *, unsigned char, int);
extern void *moby_get_hit(void *, unsigned int, int);
extern void part_spawn_glow_fade_effects_pal(void *, void *, int, int, void *, unsigned int, void *, float, float, float, float);
extern void part_spawn_scaled_bolts_pal(void *, int, float);
extern int PlayMobySound(int, int, char *);
extern void DeleteMoby(void *);

/* Idle, active, and terminal states of an effect emitter. */
void particle_burst_update_pal(Moby *object)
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
        velocity.f[2] = -0.060000002f;
        part_spawn_glow_fade_effects_pal(object, object->position, 0x12, 1, &velocity, 0x80404040, 0,
                          1.5f, 3.0f, 0.75f, 1.5f);
        part_spawn_scaled_bolts_pal(object, 1, 0.0f);
        PlayMobySound(0, 0, (char *)object);
        DeleteMoby(object);
        break;
    }
}
