#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"

extern float g_hero_ground_height;

/* Checks whether there is a ledge or step just in front of the hero that it can step onto. */
int hero_check_step_ahead_pal(void)
{
    float first[4], second[4];
    float angle_or_height;
    if ((unsigned char)(char)g_hero.gravity_mode == HERO_GRAVITY_TOWARD_REFERENCE_POINT) return 0;
    if (g_hero.motion.flat_speed < g_hero.capsule_radius * 0.05882353f) return 0;
    angle_or_height = FastDiffRots(fast_arc_tan(g_hero.motion.displacement[0], g_hero.motion.displacement[1]), g_hero.motion.rot[2]);
    if (0.5235988497734069824f < angle_or_height) return 0;
    *(VecQuad *)first = *(VecQuad *)&g_hero.motion;
    first[0] += FastCos(g_hero.motion.rot[2]) * g_hero.capsule_radius * 0.75f;
    first[1] += FastSin(g_hero.motion.rot[2]) * g_hero.capsule_radius * 0.75f;
    *(VecQuad *)second = *(VecQuad *)first;
    first[2] += 0.47f;
    second[2] -= 1.0f;
    if (!CollLine(first, second, 2, g_hero.moby, 0)) return 0;
    angle_or_height = g_hero_ground_height - g_hero.motion.pos[2];
    if (angle_or_height < 0.37f) {
        if (-1.0f < angle_or_height) return 1;
        else return 0;
    }
    return 0;
}
