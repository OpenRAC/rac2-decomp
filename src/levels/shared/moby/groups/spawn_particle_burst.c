#include "common.h"


extern float math_random_float_range(float, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern void vec_local_offset_to_world(float, float, float, void *, void *);
extern int FloatToInt(float);
extern int FastTweenColor(float, int, int);
extern void *part_spawn_trail(void *, void *, void *, int, int, int, int, int, int);
extern void vec_clear_128(void *);
extern void FastVecAdd(void *, void *, void *);

typedef struct { float x, y, z, w; } SparkVector;
/* Spawns count trail particles at random points in a box local to the object, with random
   velocities in the given range (per second, converted to per frame) and colors chosen by style
   (1 to 3, anything else is the default). Each particle's end velocity is its start velocity
   pulled down by gravity over its lifetime. */
void SpawnParticleBurst(unsigned char *moby, float *min_position, float *max_position,
                      float *min_velocity, float *max_velocity, int count, unsigned char style) {
    SparkVector velocity, end_velocity, position;
    int flags = 0x1003C;
    float life_scale;
    float gravity = 0.0013888889f;
    int first_frames, second_frames, third_frames, start_color, end_color;
    int i;

    for (i = 0; i < count; i++) {
        velocity.x = math_random_float_range(min_velocity[0], max_velocity[0]) * 0.016666668f;
        velocity.y = math_random_float_range(min_velocity[1], max_velocity[1]) * 0.016666668f;
        velocity.z = math_random_float_range(min_velocity[2], max_velocity[2]) * 0.016666668f;
        position.x = math_random_float_range(min_position[0], max_position[0]);
        position.y = math_random_float_range(min_position[1], max_position[1]);
        position.z = math_random_float_range(min_position[2], max_position[2]);
        matrix_mul_vec3(&velocity, &velocity, moby + 0xC0);
        vec_local_offset_to_world(position.x, position.y, position.z, moby, &position);
        life_scale = math_random_float_range(0.5f, 1.5f);
        first_frames = FloatToInt(life_scale * 10.0f);
        second_frames = FloatToInt(life_scale * 35.0f);
        third_frames = FloatToInt(life_scale * 7.0f);
        velocity.w = math_random_float_range(0.1f, 0.4f);
        vec_clear_128(&end_velocity);
        end_velocity.z = -gravity * (float)(first_frames + second_frames + third_frames);
        FastVecAdd(&end_velocity, &end_velocity, &velocity);
        end_velocity.w = 0.01f;
        switch (style) {
        case 1:
            start_color = FastTweenColor(math_random_float_range(0.0f, 1.0f), 0x80102040, 0x801010A0);
            end_color = FastTweenColor(math_random_float_range(0.0f, 1.0f), 0x102040, 0x1010A0);
            break;
        case 3:
            start_color = FastTweenColor(math_random_float_range(0.0f, 1.0f), 0x80201608, 0x80402510);
            end_color = FastTweenColor(math_random_float_range(0.0f, 1.0f), 0x201608, 0x402510);
            break;
        case 2:
            start_color = FastTweenColor(math_random_float_range(0.0f, 1.0f), 0x80104010, 0x8020A020);
            end_color = FastTweenColor(math_random_float_range(0.0f, 1.0f), 0x104010, 0x20A020);
            break;
        case 0:
        default:
            start_color = FastTweenColor(math_random_float_range(0.0f, 1.0f), 0x80004080, 0x80408080);
            end_color = FastTweenColor(math_random_float_range(0.0f, 1.0f), 0x4080, 0x408080);
            break;
        }
        part_spawn_trail(&position, &velocity, &end_velocity, start_color, end_color, first_frames, second_frames, third_frames, flags);
    }
}
