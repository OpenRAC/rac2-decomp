#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

/* part_l00_spawn_spark_burst_pal, the PAL copy of part_l00_spawn_spark_burst: the same C, where the gravity
   scale 0.00027777778f becomes 0.00040000002f and the two lifetimes are rescaled to 50 Hz
   in float, PAL_FRAMES(scale * 10), written as (scale * 50 + 2) * (1 / 6). */


/* Spawns a burst of sparks around an object, with colours picked by the palette number (PAL: 50 Hz timings). */
void part_l00_spawn_spark_burst_pal(Moby *object, void *position_offset, void *velocity_offset,
                     int count, int palette, float position_spread, float velocity_spread,
                     float width, float gravity, float duration)
{
    Vec4f position, velocity, endpoint;
    int start, end, i;
    int first, middle, last;
    int texture = 0x1003C;
    float scale, small;
    gravity *= PAL_ACCEL(PER_SEC_SQ(1));
    palette &= 0xFF;
    for (i = 0; i < count; i++) {
        vec_random_direction(&position, 0.0f, position_spread);
        FastVecAdd(&position, &position, position_offset);
        vec_local_offset_to_world(object, &position, position.x, position.y, position.z);
        vec_random_direction(&velocity, 0.0f, velocity_spread);
        FastVecAdd(&velocity, &velocity, velocity_offset);
        matrix_mul_vec3(&velocity, &velocity, object->rot_rows);
        scale = duration * math_random_float_range(0.5f, 1.5f);
        small = (scale * 50.0f + 2.0f) * 0.16666667f;
        first = FloatToInt(small);
        middle = FloatToInt((scale * 200.0f + 2.0f) * 0.16666667f);
        last = FloatToInt(small);
        velocity.w = width * math_random_float_range(0.1f, 0.4f);
        vec_clear_128(&endpoint);
        endpoint.z = -gravity * (float)(first + middle + last);
        FastVecAdd(&endpoint, &endpoint, &velocity);
        switch (palette) {
        case 1:
            start = FastTweenColor(0x80102040, 0x801010A0, math_random_float_range(0.0f, 1.0f));
            end = FastTweenColor(0x00102040, 0x001010A0, math_random_float_range(0.0f, 1.0f));
            break;
        case 3:
            start = FastTweenColor(0x80201608, 0x80402510, math_random_float_range(0.0f, 1.0f));
            end = FastTweenColor(0x00201608, 0x00402510, math_random_float_range(0.0f, 1.0f));
            break;
        case 2:
            start = FastTweenColor(0x80104010, 0x8020A020, math_random_float_range(0.0f, 1.0f));
            end = FastTweenColor(0x00104010, 0x0020A020, math_random_float_range(0.0f, 1.0f));
            break;
        case 0:
        default:
            start = FastTweenColor(0x80004080, 0x80408080, math_random_float_range(0.0f, 1.0f));
            end = FastTweenColor(0x00004080, 0x00408080, math_random_float_range(0.0f, 1.0f));
            break;
        }
        part_spawn_trail(&position, &velocity, &endpoint, start, end,
                     first, middle, last, texture);
    }
}
