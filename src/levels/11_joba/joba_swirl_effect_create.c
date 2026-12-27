#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/particles.h"

extern float g_swirl_effect_scale __attribute__((sda));
extern int g_swirl_effect_arg __attribute__((sda));

typedef struct {
    float velocity[4];
    Moby *owner;
    float parameterA;
    float parameterB;
    float heading;
    float turn;
    float parameterD;
} SpawnState;

/* Creates the object-type 0xE7B effect for an owner: copies the start velocity and position,
   picks a random heading and turn rate, and registers it. Returns the new object or NULL. */
char *joba_swirl_effect_create(Moby *owner, void *velocity, void *position, float paramA, float paramB,
                        float scale, float paramD)
{
    Moby *obj = (Moby *)CreateMoby(MOBY_CLASS_THROWN_PROJECTILE_2);

    if (obj) {
        SpawnState *state;
        int arg;

        obj->update_dist = 255;
        obj->draw_dist = 255;
        obj->in_view = 1;
        obj->state = 0;
        obj->light = (long long)owner->light;
        qcopy(obj->position, position);

        state = obj->pvars;
        qcopy(state, velocity);
        state->owner = owner;
        state->parameterA = paramA;
        state->parameterB = paramB;
        state->heading = math_random_angle();
        state->turn = math_random_float_range(PER_SEC(DEG(180)), PER_SEC(DEG(360)));
        state->parameterD = paramD;

        obj->alpha = 255;
        obj->flags = MOBY_SEE_THROUGH;
        arg = g_swirl_effect_arg;
        obj->scale = g_swirl_effect_scale * scale;
        obj->flags = MOBY_SEE_THROUGH | MOBY_IS_TARGET;
        part_spawn_spark_ring_l11(obj->position, arg);
        snd_play_from_class_bank(0, 0, obj, 0xE7B);
    }
    return (char *)obj;
}
