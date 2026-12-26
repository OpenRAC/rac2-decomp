#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"

typedef int Position __attribute__((mode(TI)));
extern float g_hero_ground_height;
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern int CollLine(void *, void *, int, void *, int);

/* Checks whether there is a ledge or step just in front of the hero that it can step onto. */
int hero_check_step_ahead_pal(void)
{
    Hero *base = &g_hero;
    float first[4], second[4];
    float angle_or_height;
    if ((unsigned char)(char)base->gravity_mode == HERO_GRAVITY_TOWARD_REFERENCE_POINT) return 0;
    if (base->motion.flat_speed < base->capsule_radius * 0.05882353f) return 0;
    angle_or_height = FastDiffRots(fast_arc_tan(base->motion.displacement[0], base->motion.displacement[1]), base->motion.rot[2]);
    if (0.5235988497734069824f < angle_or_height) return 0;
    *(Position *)first = *(Position *)&base->motion;
    first[0] += FastCos(base->motion.rot[2]) * base->capsule_radius * 0.75f;
    first[1] += FastSin(base->motion.rot[2]) * base->capsule_radius * 0.75f;
    *(Position *)second = *(Position *)first;
    first[2] += 0.47f;
    second[2] -= 1.0f;
    if (!CollLine(first, second, 2, base->moby, 0)) return 0;
    angle_or_height = g_hero_ground_height - base->motion.pos[2];
    if (angle_or_height < 0.37f) {
        if (-1.0f < angle_or_height) return 1;
        else return 0;
    }
    return 0;
}
