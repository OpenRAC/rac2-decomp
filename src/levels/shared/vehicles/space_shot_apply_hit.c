#include "common.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "units.h"
#include "structs/particle.h"
#include "pvars/space_shot.h"
#include "structs/moby.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
extern float g_hit_damage_b __attribute__((sda));
extern float g_hit_damage_a __attribute__((sda));
extern CollisionHit g_collision_hit_l05;
extern Particle *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, int, int);
/* Applies damage to the thing a shot hit and makes a small spray of sparks when the target is
   a special one. */
void space_shot_apply_hit(Moby *moby, SpaceShotVars *shot_pvars, float *spark_position)
{
    HitInfo impact __attribute__((aligned(16)));
    float center[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    int i;
    CollisionHit *collision;
    impact.flags = 0x810000;
    impact.source = moby;
    if (shot_pvars->is_large)
        impact.damage = g_hit_damage_b;
    else
        impact.damage = g_hit_damage_a;
    impact.has_push = 1;
    qcopy(impact.push.f, shot_pvars);
    vec_scale_to_length(&impact, &impact, 1.0f);
    collision = &g_collision_hit_l05;
    impact.push.f[3] = HIT_PUSH_MARK;
    impact.kind = 3;
    impact.strength = 2;
    impact.source_class = (u16)moby->oclass;
    if (collision->moby)
        QueueMobyImpact(collision->moby, &impact);
    space_explosion_allocate_slot(moby->position, 0, 0);
    if ((char *)collision->moby && collision->moby->oclass == MOBY_CLASS_SPACE_DEBRIS_PIECE_3) {
        float count = 20.0f, size = 3.0f, spread = 2.0f;
        qcopy(center, moby->position);
        for (i = 0; (float)i < count; i++) {
            float angle_a, angle_b;
            Particle *particle;
            spark_position[0] = center[0] + math_random_signed_float_range(0.0f, spread);
            spark_position[1] = center[1] + math_random_signed_float_range(0.0f, spread);
            spark_position[2] = center[2] + math_random_signed_float_range(0.0f, spread);
            angle_a = math_random_angle();
            angle_b = math_random_angle();
            vec_build_spherical_offset(velocity, PER_SEC(3), angle_a, angle_b);
            particle = SpawnSpinningSparkParticle(spark_position, 0.0f, 1.0f, 1.0f, math_random_int_range(-3, 3), velocity, size * 210000.0f, 0x7FFFFFFF, 0);
            if (particle) {
                char *particle_data = particle->data;
                particle->timer = 120;
                particle->spin = math_random_int_below(255);
                particle->blend = 0x44;
                *(int *)(particle_data + 4) = 2;
                particle_data[0xA] = 127;
                particle_data[0xB] = *(unsigned char *)(&particle->timer);
            }
        }
    }
}
