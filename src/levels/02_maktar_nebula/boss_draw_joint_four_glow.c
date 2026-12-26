#include "common.h"
#include "pvars/brawler_legs.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/render.h"

typedef struct { float position[4]; float original[4]; } EmitterOrigin;
extern float g_boss_four_glow_local_offset[4] __attribute__((sda));
extern float g_boss_four_glow_size_b __attribute__((sda));
extern float g_boss_four_glow_size_a __attribute__((sda));

/* Emit at joint four after transforming the local offset into world space. */
/* Draws a glow at joint 4, moved by a fixed offset in the joint's own direction. */
void boss_draw_joint_four_glow(Moby *moby)
{
    EmitterOrigin emitter;
    float jointMatrix[16];
    float localOffset[4];
    BrawlerLegsVars *vars = moby->parent->pvars;

    moby_transform_joint_to_world(moby, 4, (char *)emitter.position);
    vec_copy(emitter.original, emitter.position);
    moby_transform_joint_point(moby, 4, (char *)jointMatrix);
    transform_vector(localOffset, g_boss_four_glow_local_offset, jointMatrix);
    FastVecAdd(emitter.position, emitter.position, localOffset);
    gfx_l00_draw_billboard_quad(emitter.position, vars->glow_color,
            g_boss_four_glow_size_b, g_boss_four_glow_size_a);
}
