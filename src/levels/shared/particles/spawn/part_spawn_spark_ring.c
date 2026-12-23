#include "include_asm.h"
#include "common.h"

typedef int Quadword __attribute__((mode(TI)));
typedef union {
    Quadword bits;
    float f[4];
} Vec4;

typedef struct {
    unsigned char pad0[4];
    int w4;
    unsigned char pad8[2];
    unsigned char ba;
    unsigned char bb;
} Sub;

extern float g_spark_ring_axis_z __attribute__((sda));
extern int g_spark_ring_spark_count __attribute__((sda));
extern unsigned short g_spark_ring_effect_id __attribute__((sda));
extern float g_spark_ring_speed __attribute__((sda));
extern float g_spark_ring_size __attribute__((sda));
extern int g_spark_ring_spin_param __attribute__((sda));
extern unsigned char g_spark_ring_alpha __attribute__((sda));
extern float g_spark_ring_scale __attribute__((sda));
extern float g_camera_l00_position[];

extern void FastVecSub(void *, void *, void *);
extern float IntToFloat(int);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern int math_random_int_below(int);
extern u8 *SpawnSpinningSparkParticle(u8 *p, float fa, float fb, float fc, float fd, int v, void *local, int a3, int t0);

/* Throws a ring of sparks outward from the object, evenly spaced around the line to the camera
   so that the ring faces the viewer. */
void part_l00_spawn_spark_ring(u8 *obj)
{
    Vec4 radius_vector;
    Vec4 to_camera;
    Vec4 direction;
    Vec4 velocity;
    float angle_step;
    int i;

    radius_vector.bits = 0;
    radius_vector.f[2] = g_spark_ring_axis_z;
    FastVecSub(&to_camera, g_camera_l00_position, obj + 0x10);
    angle_step = 6.2831855f / IntToFloat(g_spark_ring_spark_count);
    for (i = 0; i < g_spark_ring_spark_count; i++) {
        u8 *particle;
        int spin;
        math_apply_axis_rotation_to_quat(&direction, &radius_vector, &to_camera, (float)i * angle_step);
        vec_scale_to_length(&velocity, &direction, g_spark_ring_speed * 0.016666668f);
        spin = math_random_int_below(16);
        if (math_random_int_below(2) != 0) {
            spin = -spin;
        }
        particle = SpawnSpinningSparkParticle(obj + 0x10, 0.5f, 1.0f, g_spark_ring_scale, g_spark_ring_size * 210000.0f, spin, &velocity, g_spark_ring_spin_param, 0);
        if (particle != 0) {
            Sub *payload = (Sub *)(particle + 0x20);
            *(unsigned short *)(particle + 0xA) = g_spark_ring_effect_id;
            payload->w4 = 2;
            payload->ba = g_spark_ring_alpha;
            payload->bb = particle[0xA];
        }
    }
}
