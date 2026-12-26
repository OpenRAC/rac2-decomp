#include "common.h"
#include "structs/moby.h"
extern void FastVecScale(void *, const void *, float);
extern void FastVecAdd(void *, const void *, const void *);
extern void FastVecSub(void *, const void *, const void *);
extern void FastVecCross(void *, const void *, const void *);
extern float FastVecLength(const void *);
/* Optional final argument is a 40-byte hit packet; both probes pass null. */
extern int CollLine(const void *, const void *, int, void *, const void *);
extern float FastAddRotations(float, float), fast_subtract_rotations(float, float);
extern unsigned char g_spark_origin_quad[];

typedef struct {
    float point[4];
    char gap[0x10];
    float normal[4];
} CollisionSteeringHit;

/* Steers a projectile away from walls by probing ahead and below it, then nudging its turn and climb. */
void projectile_steer_around_walls(Moby *projectile, float *heading, float *pitch)
{
    float probe[4] __attribute__((aligned(16)));
    float vector[4] __attribute__((aligned(16)));
    CollisionSteeringHit *hit;
    float distance, weight;
    qcopy(vector, projectile->rot_rows);
    FastVecScale(probe, vector, 17.0f);
    FastVecAdd(probe, probe, projectile->position);
    if (CollLine(projectile->position, probe, 0, projectile, 0)) {
        hit = (CollisionSteeringHit *)g_spark_origin_quad;
        FastVecSub(vector, projectile->position, hit->point);
        distance = FastVecLength(vector);
        FastVecCross(probe, vector, hit->normal);
        weight = (distance - 2.0f) * 0.06666667014360428f;
        if (weight < 0.0f) weight = 0.0f;
        if (probe[2] > 0.0f) *heading = FastAddRotations(*heading, (1.0f - weight) * 0.03781547397375107f);
        else *heading = fast_subtract_rotations(*heading, (1.0f - weight) * 0.03781547397375107f);
    }
    FastVecScale(vector, projectile->rot_rows[2], -3.0f);
    FastVecAdd(probe, vector, projectile->position);
    if (CollLine(projectile->position, probe, 0, projectile, 0)) {
        FastVecSub(vector, projectile->position, g_spark_origin_quad);
        distance = FastVecLength(vector);
        if (distance <= 1.0f) {
            if (*pitch > 0.0f) *pitch = 0.0f;
            *pitch = (1.0f - distance) * -1.5707963705062866f;
        } else {
            weight = distance - 1.0f;
            weight *= 0.5f;
            *pitch = weight * 0.3f;
        }
    } else *pitch = 0.3f;
}
