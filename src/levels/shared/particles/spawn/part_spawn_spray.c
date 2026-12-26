#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/particles/keyframes.h"
#include "vector_math.h"


/* The moby's own data, as far as this function reads it. */
typedef struct {
    u8 unk_00[0x90];
    /* 0x90 */ f32 spray_origin[4];
} SprayVars;

extern ParticleKeyframes g_spray_particle_settings __attribute__((sda));

/* Spawns one to five particles near a point of the moby's; each flies a little further to one side than the last. */
void part_spawn_spray(Moby *moby)
{
    f32 position[4];
    f32 velocity[4];
    SprayVars *vars = moby->pvars;
    s32 count, i;

    *(VecQuad *)velocity = 0;
    count = math_random_int_below(5);
    for (i = 0; i < count + 1; i++) {
        vec_copy(position, vars->spray_origin);
        vec_add_random_offset(position, 0.5f);
        vec_add_random_offset(velocity, PER_SEC_SQ(30));
        enemy_spawn_record(position, velocity, &g_spray_particle_settings, (void *)1, math_random_int_range(-5, 5));
    }
}
