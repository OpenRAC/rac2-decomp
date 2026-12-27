#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pvars/brawler_legs.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

extern float g_boss_spark_spawn_record __attribute__((sda));
extern float g_boss_spark_jitter __attribute__((sda));
extern float g_boss_spark_speed_min __attribute__((sda));
extern float g_boss_spark_speed_max __attribute__((sda));
extern float g_boss_spark_height_offset __attribute__((sda));
extern float g_boss_spark_away_speed __attribute__((sda));
extern Moby *g_moby_pool_start_l02;
extern CameraSystem g_camera_l02;

/* Spawns a spray of sparks at joint 4 of the boss's part, pushed away from the hero. */
void boss_spawn_joint_sparks_pal(Moby *self) {
    float velocity[4];
    float position[4];
    float away[4];

    *(VecQuad *)velocity = 0;
    moby_transform_joint_to_world(&g_moby_pool_start_l02[((BrawlerLegsVars *)self->pvars)->body], 4, position);
    position[2] = position[2] + g_boss_spark_height_offset;
    FastVecSub(away, g_camera_l02.pos, position);
    away[2] = 0.0f;
    vec_scale_to_length(away, away, g_boss_spark_away_speed);
    FastVecAdd(position, position, away);
    vec_add_random_offset(position, g_boss_spark_jitter);
    velocity[2] = math_random_float_range(g_boss_spark_speed_min, g_boss_spark_speed_max) * PAL_SPEED(PER_SEC(1));
    enemy_spawn_record(position, velocity, &g_boss_spark_spawn_record, math_random_int_below(2), 1);
}
