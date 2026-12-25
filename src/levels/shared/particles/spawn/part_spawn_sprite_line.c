#include "common.h"
#include "vector_math.h"

typedef int TI128 __attribute__((mode(TI)));

extern void gfx_draw_billboard_quad(void *position, int texture, int color, int adds, float size, float to_camera,
                                    float spin);
extern int g_sprite_line_texture __attribute__((sda));

/* Draws a row of sprites, one step apart. Their size goes from from_size to to_size, and each one is moved up to jitter
   to a random side and turned at random. */
void part_spawn_sprite_line(void *start, void *step, int count, int color, float from_size, float to_size,
                            float jitter)
{
    TI128 points[2]; /* the place on the line, and the moved one */
    float inv_count;
    float progress;
    float spin;
    float size;
    float last_size;
    float first_size;
    float max_jitter;
    int i;

    first_size = from_size;
    last_size = to_size;
    max_jitter = jitter;
    qcopy(&points[0], start);
    inv_count = 1.0f / IntToFloat(count);
    for (i = 0; i < count; i++) {
        progress = IntToFloat(i) * inv_count;
        size = first_size + (last_size - first_size) * progress;
        spin = math_random_angle();
        qcopy(&points[1], &points[0]);
        vec_add_random_offset(&points[1], max_jitter);
        gfx_draw_billboard_quad(&points[1], g_sprite_line_texture, color, 1, size, 0.0f, spin);
        FastVecAdd(&points[0], &points[0], step);
    }
}
