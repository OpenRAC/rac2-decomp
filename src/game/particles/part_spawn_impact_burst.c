#include "structs/particle.h"
#include "vector_math.h"

typedef int Quad __attribute__((mode(TI)));
typedef union {
    Quad q;
    f32 f[4];
} VecQuad;

extern VecQuad ref_00306680_00 __attribute__((nosda)); /* a place the burst turns to, the camera (assumed) */
extern float g_impact_burst_speed_min __attribute__((sda)); /* speeds are in units a second */
extern float g_impact_burst_speed_max __attribute__((sda));
extern float g_impact_burst_rise_speed_min __attribute__((sda));
extern float g_impact_burst_rise_speed_max __attribute__((sda));
extern float ref_00306680_05 __attribute__((sda)); /* the gravity */
extern float g_impact_burst_size_min __attribute__((sda));
extern float g_impact_burst_size_max __attribute__((sda));
extern void moby_get_facing_direction(void *position, void *out);
extern void math_apply_axis_rotation_to_quat(void *out, void *vector, void *axis, float angle);
extern int func_001163B0(void); /* rand */
extern Particle *part_spawn_ground_effect(void *position, int life, float size_start, float size_end, u32 color,
                                          int picture, int spin_side, void *velocity, float gravity, int position_w);

#define ANGLE_60 1.0471977f /* 60 degrees */
#define PER_FRAME 0.016666668f /* 1 / 60 */
#define RED 0x7F000080
#define WHITE 0x7F7F7F7F

/* Spawns count sparks at a position, each a red particle with a smaller white one that spins the other way. Half of
   them fly up to 60 degrees off the way to the anchor, the other half also come towards it. */
void part_spawn_impact_burst(void *origin, int count)
{
    VecQuad velocity, position, direction, axis, along_axis, pull;
    VecQuad *anchor = &ref_00306680_00;
    Particle *particle;
    float size, speed, angle, axis_length;
    int unused, side, i;

    /* The way to the anchor without its part along the axis. */
    FastVecSub(&direction, anchor, origin);
    moby_get_facing_direction(origin, &axis);
    axis_length = FastVecDot(&axis, &direction);
    FastVecScale(&along_axis, &axis, axis_length);
    FastVecSub(&direction, &direction, &along_axis);
    for (i = 0; i < count; i++) {
        size = math_random_float_range(g_impact_burst_size_min, g_impact_burst_size_max);
        side = math_random_int_below(2);
        if (side == 0) {
            side--;
        }
        angle = math_random_float_range(-ANGLE_60, ANGLE_60);
        math_apply_axis_rotation_to_quat(&velocity, &direction, &axis, angle);
        speed = math_random_float_range(g_impact_burst_speed_min, g_impact_burst_speed_max) * PER_FRAME;
        vec_scale_to_length(&velocity, &velocity, speed);
        velocity.f[2] = math_random_float_range(g_impact_burst_rise_speed_min, g_impact_burst_rise_speed_max)
            * PER_FRAME;
        position.q = *(Quad *)origin;
        position.f[0] += math_random_signed_float_range(0.0f, 0.15f);
        position.f[1] += math_random_signed_float_range(0.0f, 0.15f);
        position.f[2] += math_random_signed_float_range(0.0f, 0.15f);
        if (!(func_001163B0() & 1)) {
            FastVecScale(&velocity, &velocity, 1.5f);
            particle = part_spawn_ground_effect(&position, 60, size * 0.35f, size, RED, 0, side, &velocity,
                                                ref_00306680_05, 1);
            if (particle) {
                particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
            }
            particle = part_spawn_ground_effect(&position, 60, size * 0.245f, size * 0.7f, WHITE, 1, -side, &velocity,
                                                ref_00306680_05, 1);
        } else {
            FastVecSub(&pull, &ref_00306680_00, &position);
            vec_scale_to_length(&pull, &pull, speed);
            FastVecAdd(&velocity, &velocity, &pull);
            particle = part_spawn_ground_effect(&position, 40, size * 2.05f, size, RED, 0, side, &velocity,
                                                ref_00306680_05, 1);
            if (particle) {
                particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
            }
            particle = part_spawn_ground_effect(&position, 40, size * 1.4350001f, size * 0.7f, WHITE, 1, -side,
                                                &velocity, ref_00306680_05, 1);
        }
        if (particle) {
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
    }
}
