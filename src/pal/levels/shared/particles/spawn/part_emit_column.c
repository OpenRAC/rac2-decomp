#include "common.h"
#include "pal_frames.h"
#include "pvars/barrier_pieces.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

/* part_emit_column_pal, the PAL copy of part_emit_column: the same C, where the kind and
 * duration take the 50 Hz scale, the constant 60 becomes 50, and the duration's bounds are
 * read as words 1 and 2 of g_column_int_params_b, absolute, instead of through $gp.
 *
 * -fno-gcse: retail rebuilds the object offsets and the size table's GP base in
 * every iteration, which gcse's PRE would hoist into saved registers. */

/* The level's emitter settings.  The first word of each pair is read through $gp,
 * the other words are absolute; `[1]` keeps a word out of a delay slot, as retail. */
extern float g_column_float_params_a_gp[] SDATA(D_L22_001B0A20);
extern int g_column_color_table[] __attribute__((sda));
extern int g_column_color_table_gp[] SDATA(D_L22_001B0A28);
extern float g_column_float_params_b_gp[] SDATA(D_L22_001B0A38);
extern int g_column_int_params_a_gp[] SDATA(D_L22_001B0A44);
extern int g_column_int_params_b[] __attribute__((sda));
extern int g_column_int_params_b_gp[] SDATA(D_L22_001B0A48);

/* The EE passes three vectors and five ints in registers, the ninth int on the stack. */

/* Spawn part_spawn_trail entries along the object's height: the count scales with the
 * height and the level's density (a fifth of it unless fullDensity), each at a
 * random spread transformed into the object's frame, with random colours and size. */
void part_emit_column_pal(Moby *moby, int full_density)
{
    Vec4 position, start_velocity, end_velocity;
    BarrierPiecesVars *vars = moby->pvars;
    float height = vars->height;
    float count = (height * 7.2900004f) * g_column_float_params_a_gp[0];
    float step;
    float zero;
    float base_width = 2.7f;
    int i;

    if (!full_density)
        count *= 0.2f;
    i = 0;
    step = height / count;
    if ((float)i < count) {
        zero = (float)i;
        do {
            float z = IntToFloat(i) * step;
            float radius = base_width + z * 0.1f;
            int start_color, end_color, kind, duration;
            float size;

            start_velocity.q = 0;
            start_velocity.f[0] = math_random_signed_float_range(zero, radius);
            start_velocity.f[1] = math_random_signed_float_range(zero, radius);
            start_velocity.f[2] = z;
            position.q = (VecQuad)start_velocity.q;
            matrix_mul_vec3(position.f, position.f, moby->rot_rows);
            FastVecAdd(position.f, position.f, moby->position);
            start_color = FastTweenColor(g_column_color_table_gp[0], g_column_color_table[1],
                                       math_random_float_range(zero, 1.0f));
            end_color = FastTweenColor(g_column_color_table[2], g_column_color_table[3],
                                        math_random_float_range(zero, 1.0f));
            size = g_column_float_params_b_gp[math_random_int_below(2)];
            vec_clear_128(start_velocity.f);
            start_velocity.f[3] = size;
            vec_clear_128(end_velocity.f);
            end_velocity.f[3] = size;
            kind = PAL_FRAMES(math_random_int_range(1, g_column_int_params_b_gp[0]));
            duration = PAL_FRAMES(math_random_int_range(g_column_int_params_b[1], g_column_int_params_b[2]));
            part_spawn_trail(position.f, start_velocity.f, end_velocity.f, start_color, end_color, kind, duration,
                          50, g_column_int_params_a_gp[0]);
            ++i;
        } while ((float)i < count);
    }
}
