/* KEPT: built with -fno-gcse, because retail works out the offsets of the moby again in each round of the loop. */
#include "structs/moby.h"
#include "vector_math.h"

typedef int EmissionQuad __attribute__((mode(TI)));
typedef union {
    EmissionQuad q;
    float f[4];
} EmissionVector;

/* The moby's own data, as far as this function reads it. */
typedef struct {
    u8 unk_00[0xA0];
    /* 0xA0 */ f32 height;
} ColumnVars;

#define BASE_RADIUS 2.7f

/* KEPT: the first word of each pair goes through small data and the others by their address. As arrays they stay out of
   a delay slot. */
extern float D_L22_001B0A20_gp[] SDATA(D_L22_001B0A20); /* how many, 1 is the usual number */
extern int g_column_color_table[] __attribute__((sda)); /* two start colours, then two end colours */
extern int D_L22_001B0A28_gp[] SDATA(D_L22_001B0A28); /* g_column_color_table[0] */
extern float D_L22_001B0A38_gp[] SDATA(D_L22_001B0A38); /* two sizes */
extern int D_L22_001B0A44_gp[] SDATA(D_L22_001B0A44); /* texture */
extern int D_L22_001B0A48_gp[] SDATA(D_L22_001B0A48); /* longest first phase */
extern int g_column_duration_range[] __attribute__((sda));

extern void *part_spawn_trail(void *position, float *start_velocity, float *end_velocity, int start_color,
                              int end_color, int in_frames, int mid_frames, int out_frames, int texture);

/* Fills a column above the moby with particles that stand still, spread evenly over its height. It gets a little wider
   to the top. Without is_full there are a fifth as many. */
void part_emit_column(Moby *moby, int is_full)
{
    EmissionVector position, start_velocity, end_velocity; /* w of the velocities: the size */
    ColumnVars *vars = moby->pvars;
    float height = vars->height;
    float count = (height * 7.2900004f) * D_L22_001B0A20_gp[0];
    float step;
    float zero;
    float base_radius = BASE_RADIUS;
    int i;

    if (!is_full) {
        count *= 0.2f;
    }
    i = 0;
    step = height / count;
    if ((float)i < count) {
        zero = (float)i;
        do {
            float z = IntToFloat(i) * step;
            float radius = base_radius + z * 0.1f;
            int start_color, end_color, in_frames, mid_frames;
            float size;

            start_velocity.q = 0;
            start_velocity.f[0] = math_random_signed_float_range(zero, radius);
            start_velocity.f[1] = math_random_signed_float_range(zero, radius);
            start_velocity.f[2] = z;
            position.q = start_velocity.q;
            matrix_mul_vec3(position.f, position.f, moby->rot_rows);
            FastVecAdd(position.f, position.f, moby->position);
            start_color = FastTweenColor(D_L22_001B0A28_gp[0], g_column_color_table[1],
                                         math_random_float_range(zero, 1.0f));
            end_color = FastTweenColor(g_column_color_table[2], g_column_color_table[3],
                                       math_random_float_range(zero, 1.0f));
            size = D_L22_001B0A38_gp[math_random_int_below(2)];
            vec_clear_128(start_velocity.f);
            start_velocity.f[3] = size;
            vec_clear_128(end_velocity.f);
            end_velocity.f[3] = size;
            in_frames = math_random_int_range(1, D_L22_001B0A48_gp[0]);
            mid_frames = math_random_int_range(g_column_duration_range[0], g_column_duration_range[1]);
            part_spawn_trail(position.f, start_velocity.f, end_velocity.f, start_color, end_color, in_frames,
                             mid_frames, 60, D_L22_001B0A44_gp[0]);
            ++i;
        } while ((float)i < count);
    }
}
