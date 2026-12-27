#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/animation.h"

extern f32 g_thrown_object_scale_factor __attribute__((sda));

/* Measured state prefix; total allocation extent is unspecified. */
typedef struct SpawnState {
    VecQuad position;
    u8 *handle;
    u8 unknown14[4];
    f32 weight;
} SpawnState;

/* Creates the 0xB24 object, seeds its state block and copies the two vectors in. */
/* Creates a thrown object, sets up its state and copies the start position and target into it. */
u8 *moby_spawn_thrown_object(u8 *spawn_position, u8 *target_position, u8 *owner_handle, f32 weight)
{
    Moby *new_moby;
    SpawnState *state;

    new_moby = CreateMoby(MOBY_CLASS_FALLING_OBJECT_2);
    if (new_moby != 0) {
        new_moby->update_dist = 0xFF;
        new_moby->draw_dist = 0xFF;
        new_moby->in_view = 1;
        new_moby->state = 0;
        state = new_moby->pvars;
        new_moby->rot[2] = math_random_angle();
        new_moby->rot[1] = math_random_angle();
        new_moby->rot[0] = math_random_angle();
        new_moby->scale = new_moby->pclass->scale * g_thrown_object_scale_factor;
        state->handle = owner_handle;
        state->weight = weight;
        qcopy(new_moby->position, spawn_position);
        qcopy(&state->position, target_position);
        if (new_moby->next_seq != 0)
            anim_start_blended(new_moby, 0, 0, 0xA);
    }
    return new_moby;
}
