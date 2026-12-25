#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"

extern int g_frame_l00_counter MACRO_ADDR;
/* out = velocity with gravity at the position added for an amount. */
extern void gravity_offset_position(void *position, float *out, float *velocity, float amount);
extern void *part_spawn_trail(void *position, void *start_velocity, void *end_velocity, int start_color, int end_color,
                              int in_frames, int mid_frames, int out_frames, int texture);

/* Every eighth frame, throws an orange spark that flies with half the moby's velocity and then falls. */
void part_emit_sparkle(Moby *moby)
{
    f32 *moby_velocity = moby->pvars;
    float start_velocity[4], end_velocity[4], jitter[4]; /* w: the size */
    float *jitter_pointer, *end_pointer;
    int start_color, end_color, in_frames, mid_frames, out_frames, count;

    if (g_frame_l00_counter & 7) {
        return;
    }
    jitter_pointer = jitter;
    end_pointer = end_velocity;
    count = 0;
    do {
        count--;
        FastVecScale(start_velocity, moby_velocity, 0.5f);
        vec_random_direction(jitter_pointer, 0.0f, 0.016666668f);
        FastVecAdd(start_velocity, jitter_pointer, start_velocity);
        vec_clear_128(end_pointer);
        start_velocity[3] = math_random_float_range(0.25f, 0.15f);
        end_velocity[3] = math_random_float_range(0.15f, 0.05f);
        start_color = FastTweenColor(0x804080FF, 0x8040FFFF, math_random_float_range(0.0f, 1.0f));
        end_color = FastTweenColor(0x80104040, 0x80002080, math_random_float_range(0.0f, 1.0f));
        in_frames = FloatToInt(math_random_float_range(0.0f, 1.0f) + 1.0f);
        mid_frames = FloatToInt((math_random_float_range(-0.5f, 0.5f) + 1.0f) * 30.0f);
        out_frames = FloatToInt((math_random_float_range(-0.5f, 0.5f) + 1.0f) * 10.0f);
        gravity_offset_position(moby->position, end_pointer, end_pointer, (float)mid_frames * 0.0011111111f);
        part_spawn_trail(moby->position, start_velocity, end_pointer, start_color, end_color, in_frames, mid_frames,
                         out_frames, 0x10019);
    } while (count >= 0);
}
