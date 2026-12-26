#include "structs/world_quad.h"
#include "structs/hero.h"
#include "names.h"
#include "vector_math.h"

/* KEPT: built with -G8, as retail reads the spin counter and the default colours through $gp. */

#define QUARTER_TURN 1.57079637f

extern int ref_L00_002FDBD8_00; /* linker name; what it holds is not known */
extern int g_billboard_pair_spin_ticks[] __attribute__((sda));
extern int g_billboard_pair_default_colors[2] __attribute__((sda));

extern float square_root(float value);
extern float FastNormalizeAngle(float angle); /* brings an angle back into one turn (assumed) */
extern void euler_to_matrix(float *out, float *angles);
extern void multiply_matrix(float *out, float *a, float *b);
extern u64 GetEffectTextureDescriptor(int texture);
extern void draw_world_quad(void *quad, float *matrix, int unk_mode);

/* Draws two flat glowing squares at a place. They face a direction and spin in opposite ways. Some game modes do not
   show them. */
void part_draw_spinning_billboard_pair(float *origin, float *direction, float scale, int *colors)
{
    WorldQuad quad;
    float transform[16];
    float rotation[16];
    float angles[4];
    float spin[4];
    int n, i, odd;

    if (((unsigned int)(g_hero.state.current - 23) < 2) || (g_hero.state.current == HERO_STATE_LEDGE_JUMP) || (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) || (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW)
        || (g_hero.state.current == HERO_STATE_STAND_STILL) || (g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE) || (ref_L00_002FDBD8_00 == 2)) {
        return;
    }
    n = 0;
    do {
        odd = n & 1;
        angles[0] = FastAddRotations(-fast_arc_tan(square_root(direction[0] * direction[0] + direction[2] * direction[2]), direction[1]), QUARTER_TURN);
        angles[1] = fast_arc_tan(direction[2], direction[0]);
        angles[2] = 0;
        angles[3] = 0;
        spin[0] = 0;
        {
            float turn = FastNormalizeAngle(IntToFloat(g_billboard_pair_spin_ticks[0] % 180) * 0.0349065885f /* 2 degrees */);

            if (odd) {
                turn = -turn;
            }
            spin[1] = turn;
        }
        spin[2] = 0;
        spin[3] = 0;
        euler_to_matrix(rotation, spin);
        euler_to_matrix(transform, angles);
        multiply_matrix(transform, transform, rotation);
        qcopy(transform + 12, origin);
        {
            int offset;
            int color;
            int *out;

            /* KEPT: both cases keep the byte offset in one variable and add it to the address of the table. */
            if (!colors) {
                offset = n * 4;
                color = *(int *)(offset + (int)g_billboard_pair_default_colors);
                n++;
                for (i = 3; i >= 0; i--) {
                    quad.colors[i] = color;
                }
            } else {
                i = 3;
                offset = n * 4;
                color = *(int *)(offset + (int)colors);
                n++;
                out = (int *)quad.colors;
                for (; i >= 0; i--) {
                    *out++ = color;
                }
            }
        }
        quad.tex0 = GetEffectTextureDescriptor(odd ? 18 : 17);
        quad.tex1 = TEX1_SMOOTH;
        quad.alpha = ALPHA_BLENDS;
        quad.clamp = 0;
        quad.corners[0][0] = -1.0f; quad.corners[0][1] = 0; quad.corners[0][2] = 1.0f; quad.corners[0][3] = 1.0f;
        quad.corners[1][0] = 1.0f; quad.corners[1][1] = 0; quad.corners[1][2] = 1.0f; quad.corners[1][3] = 1.0f;
        quad.corners[2][0] = -1.0f; quad.corners[2][1] = 0; quad.corners[2][2] = -1.0f; quad.corners[2][3] = 1.0f;
        quad.corners[3][0] = 1.0f; quad.corners[3][1] = 0; quad.corners[3][2] = -1.0f; quad.corners[3][3] = 1.0f;
        FastVecScale(quad.corners[0], quad.corners[0], scale);
        FastVecScale(quad.corners[1], quad.corners[1], scale);
        FastVecScale(quad.corners[2], quad.corners[2], scale);
        FastVecScale(quad.corners[3], quad.corners[3], scale);
        quad.uv[0][0] = 0; quad.uv[0][1] = 1; quad.uv[1][0] = 1; quad.uv[1][1] = 1;
        quad.uv[2][0] = 0; quad.uv[2][1] = 0; quad.uv[3][0] = 1; quad.uv[3][1] = 0;
        draw_world_quad(&quad, transform, 1);
    } while (n < 2);
}
