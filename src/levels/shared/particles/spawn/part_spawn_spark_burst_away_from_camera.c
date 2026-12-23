#include "include_asm.h"
#include "common.h"
typedef int Quad __attribute__((mode(TI)));
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern float math_random_angle(void);
extern int math_random_int_below(int);
extern float IntToFloat(int);
extern char *SpawnSpinningSparkParticle(char *, float, float, float, float, int, char *, int, int);
extern char g_camera_l00_position[];
extern char g_default_vector[] MACRO_ADDR;
extern float g_spark_burst_speed __attribute__((sda));
extern int g_spark_burst_color __attribute__((sda));
extern int g_spark_burst_angle_count __attribute__((sda));
extern float g_spark_burst_depth __attribute__((sda));
extern float g_spark_second_speed __attribute__((sda));
extern int g_spark_second_color __attribute__((sda));
extern int g_spark_second_alpha __attribute__((sda));

/* Spawns one spark at a random point of a circle around the line to the camera, moving inward so
   that it reaches the object as it expires. One call in three also spawns a still particle half
   a unit behind the object, away from the camera. */
void part_spawn_spark_burst_away_from_camera(char *object)
{
    union { Quad q; float f[4]; } unrotated_offset;
    float to_camera[4], offset[4], spawn_position[4], velocity[4];
    int lifetime;
    int spin;
    float step;
    char *particle;
    unrotated_offset.q = 0;
    unrotated_offset.f[2] = g_spark_burst_depth;
    FastVecSub(to_camera, g_camera_l00_position, object + 0x10);
    math_apply_axis_rotation_to_quat(offset, &unrotated_offset, to_camera, math_random_angle());
    FastVecAdd(spawn_position, object + 0x10, offset);
    spin = math_random_int_below(0x10);
    if (math_random_int_below(2))
        spin = -spin;
    lifetime = g_spark_burst_angle_count;
    step = g_spark_burst_depth / IntToFloat(lifetime);
    vec_scale_to_length(velocity, offset, -step);
    particle = SpawnSpinningSparkParticle((char *)spawn_position, 0.5f, 1.0f, 0.99f, g_spark_burst_speed * 210000.0f, spin, (char *)velocity, g_spark_burst_color, 0);
    if (particle) {
        char *payload = particle + 0x20;
        *(short *)(particle + 0xA) = lifetime;
        *(int *)(payload + 4) = 3;
        payload[0xA] = 0x7F;
        payload[0xB] = *(unsigned char *)(particle + 0xA);
    }
    if (math_random_int_below(3) == 0) {
        vec_scale_to_length(to_camera, to_camera, -0.5f);
        FastVecAdd(spawn_position, object + 0x10, to_camera);
        particle = SpawnSpinningSparkParticle((char *)spawn_position, 0.1f, 1.0f, 0.8f, g_spark_second_speed * 210000.0f, spin, g_default_vector, (g_spark_second_color & 0xFFFFFF) | (g_spark_second_alpha << 24), 0);
        if (particle) {
            char *payload = particle + 0x20;
            *(short *)(particle + 0xA) = 0x3C;
            particle[3] = 0x44;
            *(int *)(payload + 4) = 3;
            payload[0xA] = *(unsigned char *)&g_spark_second_alpha;
            payload[0xB] = *(unsigned char *)(particle + 0xA);
        }
    }
}
