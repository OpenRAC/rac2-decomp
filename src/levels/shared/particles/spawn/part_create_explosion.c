#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"

/* KEPT: a unit of its own, for its compiler options (config/cflags.txt). */


/* The moby's own data: the same as that of part_spawn_shockwave_ring. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ int parent; /* (assumed) */
    /* 0x14 */ s32 duration; /* in frames */
    /* 0x18 */ f32 full_size;
    /* 0x1C */ s16 timer;
    /* 0x1E */ s16 alpha;
} ExplosionEffectVars;

extern void set_moby_color(void *moby, unsigned char red, unsigned char green, unsigned char blue);
extern void func_002A0F48(void *moby);

/* Creates the moby of an explosion, turned at random. It starts at size 0; its full size is scale times that of its
   class. Returns it, or 0. */
Moby *part_create_explosion(int parent, VecQuad *position, VecQuad *velocity, int duration, unsigned char red,
                            unsigned char green, unsigned char blue, unsigned char alpha, float scale)
{
    Moby *moby = CreateMoby(MOBY_CLASS_EXPLOSION_EFFECT);
    ExplosionEffectVars *vars;
    /* KEPT: in one struct, for their places on the stack. */
    struct {
        VecQuad rotation;
        union {
            VecQuad quad;
            float f[4];
        } random;
    } scratch;

    if (moby) {
        vars = moby->pvars;
        scratch.random.quad = 0;
        scratch.random.f[0] = math_random_float_range(-3.1415927f, 3.1415927f);
        scratch.random.f[1] = math_random_float_range(-3.1415927f, 3.1415927f);
        scratch.random.f[2] = math_random_float_range(-3.1415927f, 3.1415927f);
        scratch.rotation = scratch.random.quad;
        moby->state = 0;
        moby->alpha = alpha;
        moby->update_dist = 255;
        moby->draw_dist = 255;
        moby->in_view = 1;
        set_moby_color(moby, red, green, blue);
        vars->full_size = moby->scale * scale;
        moby->scale = 0.0f;
        vars->parent = parent;
        qcopy(moby->position, position);
        qcopy(vars->velocity, velocity);
        qcopy(moby->rot, &scratch.rotation);
        vars->alpha = alpha;
        vars->duration = duration;
        vars->timer = *(u16 *)&vars->duration; /* KEPT: reads it back from memory, as 16 bits */
        func_002A0F48(moby);
    }
    return moby;
}
