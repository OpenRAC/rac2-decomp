#include "common.h"
#include "structs/moby.h"
extern float g_hit_damage_b __attribute__((sda));
extern float g_hit_damage_a __attribute__((sda));
extern char g_collision_l05_result[];
extern void vec_scale_to_length(void *, void *, float);
extern void QueueMobyImpact(void *, void *);
extern char *space_explosion_allocate_slot(void *, int, int);
extern float math_random_signed_float_range(float, float);
extern float math_random_angle(void);
extern void vec_build_spherical_offset(void *, float, float, float);
extern int math_random_int_range(int, int);
extern char *SpawnSpinningSparkParticle(void *, int, float, float, float, void *, int, int, float);
extern int math_random_int_below(int);
struct HitRecord {
    float pos[4];
    void *obj;
    int flags;
    unsigned char type, subtype;
    unsigned short id;
    float damage;
    int one;
    char pad[12];
};
/* Applies damage to the thing a shot hit and makes a small spray of sparks when the target is
   a special one. */
void space_shot_apply_hit(Moby *moby, char *shot_pvars, float *spark_position)
{
    struct HitRecord impact __attribute__((aligned(16)));
    float center[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    int i;
    char *collision;
    impact.flags = 0x810000;
    impact.obj = moby;
    if (*(int *)(shot_pvars + 0x24))
        impact.damage = g_hit_damage_b;
    else
        impact.damage = g_hit_damage_a;
    impact.one = 1;
    qcopy(impact.pos, shot_pvars);
    vec_scale_to_length(&impact, &impact, 1.0f);
    collision = g_collision_l05_result;
    impact.pos[3] = 5627.9248046875f;
    impact.type = 3;
    impact.subtype = 2;
    impact.id = (u16)moby->oclass;
    if (*(char **)(collision + 0x18))
        QueueMobyImpact(*(char **)(collision + 0x18), &impact);
    space_explosion_allocate_slot(moby->position, 0, 0);
    if (*(char **)(collision + 0x18) && *(short *)(*(char **)(collision + 0x18) + 0xAA) == 0x956) {
        float count = 20.0f, size = 3.0f, spread = 2.0f;
        qcopy(center, moby->position);
        for (i = 0; (float)i < count; i++) {
            float angle_a, angle_b;
            char *particle;
            spark_position[0] = center[0] + math_random_signed_float_range(0.0f, spread);
            spark_position[1] = center[1] + math_random_signed_float_range(0.0f, spread);
            spark_position[2] = center[2] + math_random_signed_float_range(0.0f, spread);
            angle_a = math_random_angle();
            angle_b = math_random_angle();
            vec_build_spherical_offset(velocity, 0.05000000447034836f, angle_a, angle_b);
            particle = SpawnSpinningSparkParticle(spark_position, math_random_int_range(-3, 3), 0.0f, 1.0f, 1.0f, velocity, 0x7FFFFFFF, 0, size * 210000.0f);
            if (particle) {
                char *particle_data = particle + 0x20;
                *(short *)(particle + 0xA) = 120;
                *(unsigned char *)(particle + 8) = math_random_int_below(255);
                particle[3] = 0x44;
                *(int *)(particle_data + 4) = 2;
                particle_data[0xA] = 127;
                particle_data[0xB] = *(unsigned char *)(particle + 0xA);
            }
        }
    }
}
