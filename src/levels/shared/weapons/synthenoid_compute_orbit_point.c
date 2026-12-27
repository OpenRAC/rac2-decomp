#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "pvars/synthenoid.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"


/* Works out where a Synthenoid should hover as it circles around the player. */
void synthenoid_compute_orbit_point(void *unused, SynthenoidVars *vars)
{
    Vec4 offset;
    float scale = 1.2f;
    float angle = IntToFloat(vars->slot);
    char *axis0, *axis1, *axis2;
    float wave;
    wave = IntToFloat(3);
    wave = PI / wave;
    angle *= wave;
    axis0 = g_hero.moby->rot_rows[1];
    wave = FastCos(angle);
    vec_scale_to_length(&offset, axis0, wave * scale);
    FastVecAdd(vars->goal, &offset, g_hero.motion.pos);
    axis1 = g_hero.moby->rot_rows[2];
    wave = FastSin(angle);
    vec_scale_to_length(&offset, axis1, wave * scale + 2.2f);
    FastVecAdd(vars->goal, vars->goal, &offset);
    axis2 = g_hero.moby->rot_rows;
    wave = FastSin(angle);
    vec_scale_to_length(&offset, axis2, wave + wave);
    FastVecAdd(vars->goal, vars->goal, &offset);
}
