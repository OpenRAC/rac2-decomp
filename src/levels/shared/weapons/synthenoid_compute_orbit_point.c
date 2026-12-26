#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef int OrbitQuad __attribute__((mode(TI)));
typedef union { OrbitQuad q; float v[4]; } OrbitVector;

extern float IntToFloat(int value);
extern float FastCos(float angle);
extern float FastSin(float angle);
extern void vec_scale_to_length(void *out, void *vector, float scale);
extern void FastVecAdd(void *out, void *left, void *right);

/* Works out where a Synthenoid should hover as it circles around the player. */
void synthenoid_compute_orbit_point(void *unused, char *vars)
{
    OrbitVector offset;
    float scale = 1.2f;
    float angle = IntToFloat(*(int *)(vars + 0x38));
    Hero *hero;
    char *axis0, *axis1, *axis2;
    float wave;
    wave = IntToFloat(3);
    wave = 3.1415927f / wave;
    angle *= wave;
    hero = &g_hero;
    axis0 = hero->moby->rot_rows[1];
    wave = FastCos(angle);
    vec_scale_to_length(&offset, axis0, wave * scale);
    FastVecAdd(vars, &offset, hero->motion.pos);
    axis1 = hero->moby->rot_rows[2];
    wave = FastSin(angle);
    vec_scale_to_length(&offset, axis1, wave * scale + 2.2f);
    FastVecAdd(vars, vars, &offset);
    axis2 = hero->moby->rot_rows;
    wave = FastSin(angle);
    vec_scale_to_length(&offset, axis2, wave + wave);
    FastVecAdd(vars, vars, &offset);
}
