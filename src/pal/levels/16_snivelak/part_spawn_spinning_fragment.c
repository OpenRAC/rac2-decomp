#include "common.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"


extern f32 func_002E73F8(f32);
extern f32 func_00313F98(f32, f32);
extern f32 func_00313F38(f32, f32);
extern void *part_spawn_hero_relative(char *, char *, u32, u32, f32, u32, u32);

/* spawns the level's score pickup effect for this object */
void part_spawn_spinning_fragment_pal(Moby *self) {
    char position[0x10];
    char *vars = self->pvars;
    Particle *particle;
    s32 kind;
    s32 alpha;

    FastVecSub(position, self->position, vars);
    kind = PAL_FRAMES(math_random_int_range(3, 7)) & 0xFF;
    alpha = math_random_int_below(0xFF) & 0xFF;
    particle = (char *)part_spawn_hero_relative(position, vars, 0x60006080, kind, 2.5f, alpha, 0);
    if (particle == 0)
        return;
    particle->draw_range = (u8)(FloatToInt(4.0f) - 16);
}
