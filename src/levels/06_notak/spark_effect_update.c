#include "common.h"
#include "units.h"
#include "pvars/spark_effect.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/particles.h"
#include "vector_math.h"
extern char *part_spawn_object_following_effect(void *, void *, unsigned int, float, int, int, float, int, int, int);
extern char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);
extern void SpawnTintedEffects(char *, void *, float, int, int, void *, float, float, unsigned int, float, int);
extern float g_spark_effect_param_b __attribute__((sda));
extern float g_spark_effect_param_c __attribute__((sda));
extern float g_spark_effect_param_a __attribute__((sda));
extern float g_spark_local_offset_x __attribute__((sda));
extern float g_spark_local_offset_y, g_spark_local_point_z;
/* Updates a Notak effect object: it waits for a trigger, then sprays sparks and particles and removes itself. */
void spark_effect_update_l06(Moby *moby) {
    float pos[4], vel[4];
    SparkEffectVars *vars = moby->pvars;
    int i;
    switch (moby->state) {
    case 0: {
        float scale;
        *(VecQuad *)pos = 0;
        pos[2] = 3.75f;
        scale = moby->scale / moby->pclass->scale;
        pos[2] *= scale;
        part_spawn_object_following_effect(pos, moby, 0x300033FF, scale * 525000.0f, -1, 1, 0.75f, -1, 0, -1);
        part_spawn_object_following_effect(pos, moby, 0x280033FF, scale * 525000.0f, -1, 0, 0.75f, -1, 0, -1);
        moby->glow_color = -16192;
        moby_set_state(moby, 1, -1);
        /* fall through */
    }
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0) && vars->stays_on == 0) moby_set_state(moby, 2, -1);
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces(moby, &g_spark_effect_param_a, &g_spark_effect_param_b, &g_spark_effect_param_c, 0xFFFF, 0, -1, 6, 0xFF, 0xFF, 0);
        moby_compute_local_point(moby, pos, g_spark_local_offset_x, g_spark_local_offset_y, g_spark_local_point_z);
        SpawnExplosion(pos, 1.0f, 0, 5, 5, 5, 20, 5, 0, 1, 1, 1, 0, 20.0f);
        for (i = 0; i < 4; i++) {
            vel[0] = (i / 2 * 2 - 1) * PER_SEC(3);
            vel[1] = (i % 2 * 2 - 1) * PER_SEC(3);
            vel[2] = PER_SEC(7);
            matrix_mul_vec3(vel, vel, moby->rot_rows);
            SpawnTintedEffects(moby, pos, 0.2f, 3, 1, vel, 5.0f, 1.45f, 0x7F40FFFF, 2.2f, 0);
        }
        DeleteMoby(moby);
        break;
    }
}
