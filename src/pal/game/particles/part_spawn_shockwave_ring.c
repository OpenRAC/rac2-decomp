#include "common.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/moby.h"

#include "moby_classes.h"
#include "pvars/debris_shrinking_spinning.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* Creates a ring-shaped shockwave effect at a position. The ring starts with a random spin and grows in size (PAL copy). */
char *part_spawn_shockwave_ring_pal(char *parent, char *position, char *child_pos, s32 index, u8 r, u8 g, u8 b, u8 a, f32 scale)
{
    Moby *moby;
    DebrisShrinkingSpinningVars *ring;
    char rotation_copy[16];
    float rotation[3];

    moby = CreateMoby(MOBY_CLASS_GLOW_PARTICLE);
    if (moby != 0) {
        ring = moby->pvars;
        *(VecQuad *)rotation = 0;
        rotation[0] = math_random_float_range(-3.1415927f, 3.1415927f);
        rotation[1] = math_random_float_range(-3.1415927f, 3.1415927f);
        rotation[2] = math_random_float_range(-3.1415927f, 3.1415927f);
        vec_copy(rotation_copy, rotation);
        moby->state = 0;
        moby->alpha = a;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        set_moby_color(moby, r, g, b);
        ring->full_size = moby->scale * scale;
        moby->scale = 0;
        ring->parent = parent;
        qcopy(moby->position, position);
        qcopy(ring, child_pos);
        qcopy(moby->rot, rotation_copy);
        ring->duration = index;
        ring->timer = ring->duration - 3;
        moby->scale = IntToFloat(index - (short)(ring->duration - 3))
                * ring->full_size / IntToFloat(ring->duration);
        ring->full_alpha = a;
        refresh_moby_spatial_bounds(moby);
    }
    return moby;
}
