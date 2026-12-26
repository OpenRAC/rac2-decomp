#include "common.h"
#include "pvars/spark_effect.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern char *part_spawn_object_following_effect(void *, void *, unsigned int, int, int, int, int, float, float, int);
extern void moby_set_state(char *, int, int);
extern int func_0035CBA0(char *, int, int);
extern void func_00350388(char *);
extern void part_explode_object_into_pieces(char *, void *, void *, void *, int, int, int, int, int, int, int);
extern void moby_compute_local_point(char *, void *, float, float, float);
extern char *SpawnExplosion(void *, int, int, int, int, int, int, int, int, int, int, int, float, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern void SpawnTintedEffects(char *, void *, int, float, int, void *, float, unsigned int, float, float, int);
extern float g_spark_effect_param_b __attribute__((sda));
extern float g_spark_effect_param_c __attribute__((sda));
extern float g_spark_effect_param_a __attribute__((sda));
extern float g_spark_local_offset_x __attribute__((sda));
extern float g_spark_local_offset_y, g_spark_local_point_z;
/* Updates a Notak effect object: it waits for a trigger, then sprays sparks and particles and removes itself. */
void spark_l06_effect_update(Moby *moby) {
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
        part_spawn_object_following_effect(pos, moby, 0x300033FF, -1, 1, -1, 0, scale * 525000.0f, 0.75f, -1);
        part_spawn_object_following_effect(pos, moby, 0x280033FF, -1, 0, -1, 0, scale * 525000.0f, 0.75f, -1);
        moby->glow_color = -16192;
        moby_set_state(moby, 1, -1);
        /* fall through */
    }
    case 1:
        if (func_0035CBA0(moby, 0x4010000, 0) && vars->stays_on == 0) moby_set_state(moby, 2, -1);
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces(moby, &g_spark_effect_param_a, &g_spark_effect_param_b, &g_spark_effect_param_c, 0xFFFF, 0, -1, 6, 0xFF, 0xFF, 0);
        moby_compute_local_point(moby, pos, g_spark_local_offset_x, g_spark_local_offset_y, g_spark_local_point_z);
        SpawnExplosion(pos, 0, 5, 5, 5, 20, 5, 0, 1, 1, 1, 0, 1.0f, 20.0f);
        for (i = 0; i < 4; i++) {
            vel[0] = (i / 2 * 2 - 1) * 0.05000000447f;
            vel[1] = (i % 2 * 2 - 1) * 0.05000000447f;
            vel[2] = 0.1166666746f;
            matrix_mul_vec3(vel, vel, moby->rot_rows);
            SpawnTintedEffects(moby, pos, 3, 0.2f, 1, vel, 5.0f, 0x7F40FFFF, 1.45f, 2.2f, 0);
        }
        func_00350388(moby);
        break;
    }
}
