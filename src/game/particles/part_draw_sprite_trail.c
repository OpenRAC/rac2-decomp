/* Small sprites along a line, and the sparks an object throws off. */
/* KEPT: built with -frac2-qcopy, because retail keeps the addresses of the 16-byte copies in registers. */
#include "structs/moby.h"
#include "vector_math.h"

typedef int TI128 __attribute__((mode(TI)));

extern int g_hero_moby_default[];
extern void vec_add_random_offset(float *vector, float radius);
extern void gfx_draw_billboard_quad(void *position, unsigned int texture, unsigned int color, int blend, float size,
                                    float to_camera, float angle);

/* Draws a line of glowing sprites from a place on, one step apart. Their size goes from one value to another, and each
   is moved a little at random. */
void part_draw_sprite_trail(void *start, void *step, int count, unsigned int color, float from_size, float to_size,
                            float radius)
{
    TI128 places[2]; /* on the line, and moved off it */
    float amount_step;
    int i;

    places[0] = *(TI128 *)start;
    amount_step = 1.0f / IntToFloat(count);
    for (i = 0; i < count; i++) {
        short *state = (short *)g_hero_moby_default;
        float amount = IntToFloat(i) * amount_step;
        float size = from_size + (to_size - from_size) * amount;
        float angle = math_random_angle();

        places[1] = places[0];
        vec_add_random_offset((float *)&places[1], radius);
        /* What the short at 0x20 stands for is not known. */
        gfx_draw_billboard_quad(&places[1], state[0x10] == 2 ? 5 : 46, color, 1, size, 0.0f, angle);
        FastVecAdd(&places[0], &places[0], step);
    }
}

#define OBJECT_SPARK_COUNT 6

/* Linker name of the table of places the sparks start at, from the moby. */
extern float ref_L00_002E8F80_00[][4];
extern void matrix_mul_vec3(void *out, void *vector, void *matrix);
extern void *part_spawn_trail(void *position, void *from, void *to, int start_color, int end_color, int timer,
                              int duration, int size, int texture_flags);

/* Throws six small sparks off a moby, each with a little random speed. rise is added to their upward speed. */
void part_spawn_object_sparks(Moby *moby, float rise)
{
    float from[4] __attribute__((aligned(16)));
    float to[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    int i;

    for (i = 0; i < OBJECT_SPARK_COUNT; i++) {
        from[0] = math_random_float_range(-0.016666668f, 0.016666668f);
        from[1] = math_random_float_range(-0.016666668f, 0.016666668f);
        from[2] = rise + math_random_float_range(-0.004166667f, 0.004166667f);
        from[3] = 0.4f;
        qcopy(to, from);
        to[3] = 0.6f;
        qcopy(position, ref_L00_002E8F80_00[i]);
        matrix_mul_vec3(position, position, moby->rot_rows);
        FastVecAdd(position, position, moby->position);
        part_spawn_trail(position, from, to, 0x30F0F0F0, 0x14F0F0F0, 4, 4, math_random_int_below(4) + 4, 0x17);
    }
}
