#include "common.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "units.h"
#include "structs/particle.h"
#include "pvars/projectile4482.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"

extern float g_impact_spark_scale_b __attribute__((sda));
extern float g_impact_spark_scale_a __attribute__((sda));
extern float g_projectile_hit_radius_alt __attribute__((sda));
extern float g_projectile_hit_radius_normal __attribute__((sda));
extern CollisionHit g_collision_hit_l05 __attribute__((nosda));
extern int coll_process_hit(void *, float, int, char *, void *);
extern Particle *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, u32, int);


/* Queues an impact request (coll_process_hit) from the object at pos, then, when the
   object in g_hit_result_l05 has class 0x956, spawns twenty spark particles there. */
void projectile_apply_impact_sparks(Moby *object, Projectile4482Vars *state, float *position)
{
    HitInfo impact;
    Vec4 origin, direction;
    int i;
    int spin;
    float angle_a, angle_b;
    float count, speed, spread;
    char *data;
    Particle *particle;

    impact.flags = 0x810000;
    impact.source = object;
    if (state->is_large)
        impact.damage = g_impact_spark_scale_b;
    else
        impact.damage = g_impact_spark_scale_a;
    impact.has_push = 1;
    qcopy(&impact.push, state);
    vec_scale_to_length(&impact, &impact, 1.0f);
    impact.push.f[3] = HIT_PUSH_MARK;
    impact.kind = 3;
    impact.strength = 2;
    impact.source_class = (u16)object->oclass;
    coll_process_hit(position, state->is_large ? g_projectile_hit_radius_alt : g_projectile_hit_radius_normal, 1, (char *)state->target, &impact);
    if ((char *)g_collision_hit_l05.moby && g_collision_hit_l05.moby->oclass == MOBY_CLASS_SPACE_DEBRIS_PIECE_3) {
        count = 20.0f;
        speed = 3.0f;
        spread = 2.0f;
        qcopy(&origin, object->position);
        for (i = 0; (float)i < count; i++) {
            position[0] = origin.f[0] + math_random_signed_float_range(0.0f, spread);
            position[1] = origin.f[1] + math_random_signed_float_range(0.0f, spread);
            position[2] = origin.f[2] + math_random_signed_float_range(0.0f, spread);
            angle_a = math_random_angle();
            angle_b = math_random_angle();
            vec_build_spherical_offset(&direction, PER_SEC(3), angle_a, angle_b);
            spin = math_random_int_range(-3, 3);
            particle = SpawnSpinningSparkParticle(position, 0.0f, 1.0f, 1.0f, spin, &direction, speed * 210000.0f, 0x7fffffff, 0);
            if (particle) {
                particle->timer = 120;
                data = particle->data;
                particle->spin = math_random_int_below(255);
                particle->blend = 0x44;
                *(int *)(data + 4) = 2;
                data[0xA] = 127;
                data[0xB] = *(unsigned char *)(&particle->timer);
            }
        }
    }
}
