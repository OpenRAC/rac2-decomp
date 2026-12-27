/* KEPT: built with -g, because its line label puts a nop before the divide. */
#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"


#define HALF_TURN PI

/* The ring's own data. */
typedef struct {
    f32 unk_00[4]; /* the caller's second vector */
    Moby *parent;
    s32 duration; /* in frames */
    f32 full_size;
    u16 timer; /* starts at duration - 4, so the ring is not seen at size 0 (assumed) */
    u16 alpha;
} ShockwaveRing;


/* Makes a shockwave ring, turned at random. It starts at 4 / duration of its full size, which is scale times that of its
   class. Returns the moby, or 0. */
Moby *part_spawn_shockwave_ring(Moby *parent, void *position, void *unk_vector, s32 duration, u8 r, u8 g, u8 b, u8 alpha, f32 scale)
{
    Moby *moby;
    ShockwaveRing *ring;
    char rotation_copy[16];
    float rotation[4];

    moby = CreateMoby(MOBY_CLASS_GLOW_PARTICLE);
    if (moby != 0) {
        ring = moby->pvars;
        *(VecQuad *)rotation = 0;
        rotation[0] = math_random_float_range(-HALF_TURN, HALF_TURN);
        rotation[1] = math_random_float_range(-HALF_TURN, HALF_TURN);
        rotation[2] = math_random_float_range(-HALF_TURN, HALF_TURN);
        vec_copy(rotation_copy, rotation);
        moby->state = 0;
        moby->alpha = alpha;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        set_moby_color(moby, r, g, b);
        ring->full_size = moby->scale * scale;
        moby->scale = 0;
        ring->parent = parent;
        qcopy(moby->position, position);
        qcopy(ring->unk_00, unk_vector);
        qcopy(moby->rot, rotation_copy);
        ring->duration = duration;
        ring->timer = ring->duration - 4;
        moby->scale = IntToFloat(duration - (short)(ring->duration - 4)) * ring->full_size
                      / IntToFloat(ring->duration);
        ring->alpha = alpha;
        refresh_moby_spatial_bounds(moby);
    }
    return moby;
}
