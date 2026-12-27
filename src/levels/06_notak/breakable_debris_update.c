#include "common.h"
#include "structs/impact.h"
#include "units.h"
#include "pvars/breakable_debris4483.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"
extern void *part_spawn_object_following_effect(void *, void *, unsigned int, float, int, int, float, int, int, int);
extern void SpawnTintedEffects(char *, void *, float, int, int, void *, float, float, unsigned int, float, int);
extern char g_debris_param_b[] SDATA(D_L06_001B1C08);
extern char g_debris_param_c[] SDATA(D_L06_001B1C00);
extern char g_debris_param_a[] SDATA(D_L06_001B1C10);
extern Vec4 g_zero_vector_l06 MACRO_ADDR;
extern int g_debris_piece_color __attribute__((sda));

/* Updates a breakable object: once hit it throws out debris and sparks, then removes itself. */
void breakable_l06_debris_update(Moby *obj)
{
    float pos[4], vec_a[4], vec_b[4], vec_c[4];
    BreakableDebris4483Vars *vars = obj->pvars;
    Impact *hit;
    int state = obj->state;
    int i;

    *(VecQuad *)vec_a = 0;
    vec_a[2] = obj->scale * 21.5f;
    vec_copy(pos, vec_a);
    switch (state) {
    case 0:
        part_spawn_object_following_effect(pos, obj, 0x50801420, 430500.0f, -1, 0, 0.0f, -1, 0, 96);
        part_spawn_object_following_effect(pos, obj, 0x40801420, 73500.0f, -1, 1, 0.75f, -1, 0, 96);
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        hit = moby_get_hit(obj, 0x4010000, 0);
        if (hit && !vars->unbreakable) {
            *(VecQuad *)vec_a = 0;
            vec_a[1] = vec_a[0] = 3.0f;
            hit->push[2] = 0.75f;
            FastVecScale(vec_b, hit->push, math_random_float_range(6.0f, 8.0f));
            qcopy(vec_c, vec_b);
            FastVecSub(vec_b, vec_b, vec_a);
            FastVecAdd(vec_c, vec_c, vec_a);
            part_explode_object_into_pieces(obj, vec_b, g_debris_param_b, g_debris_param_c,
                             65535, -1, g_debris_piece_color, 9, state, 255, 0);
            moby_set_state(obj, 2, -1);
        }
        ((unsigned char *)obj)[0xA8] = 255;
        break;
    case 2:
        part_explode_object_into_pieces(obj, g_debris_param_a, g_debris_param_b, g_debris_param_c,
                         65535, 0, g_debris_piece_color, 7, 62, 255, 0);
        part_spawn_scaled_bolts(obj, 1, pos[2] * PER_SEC(20));
        moby_compute_local_point(obj, vec_a, pos[0], pos[1], pos[2]);
        SpawnExplosionEffects(obj, &g_zero_vector_l06, vec_a, 0, 0, 8, 3, 3, 0, 0, 9, 0.35f,
                      -1, 0, 0, 0, -1, 0, 0x810001);
        for (i = 0; i < 4; i++) {
            vec_b[0] = (i / 2 * 2 - 1) * PER_SEC(1);
            vec_b[1] = (i % 2 * 2 - 1) * PER_SEC(1);
            vec_b[2] = PER_SEC(7);
            matrix_mul_vec3(vec_b, vec_b, obj->rot_rows);
            SpawnTintedEffects(obj, vec_a, 0, 3, 1, vec_b, 5, 0.45f, 0x7FFF8080, 0.6f, 0);
        }
        DeleteMoby(obj);
        break;
    }
}
