#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/brawler_legs.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

/* boss_spawn_joint_sparks is a unit of its own: retail clears its first vector as plain C, with the
   zero materialised (`por $v0,$zero,$zero` ... `sq $v0,0($sp)`), which -frac2-zero-ti-por keeps
   (config/cflags.txt). */


extern float g_boss_spark_spawn_record __attribute__((sda));
extern float g_boss_spark_jitter __attribute__((sda));
extern float g_boss_spark_speed_min __attribute__((sda));
extern float g_boss_spark_speed_max __attribute__((sda));
extern float g_boss_spark_height_offset __attribute__((sda));
extern float g_boss_spark_away_speed __attribute__((sda));
extern Moby *g_moby_pool_start_l02;
extern CameraSystem g_camera_l02;


/* Spawns a spray of sparks at joint 4 of the boss's part, pushed away from the hero. */
void boss_spawn_joint_sparks(Moby *moby) {
    float launchVelocity[4];
    float jointPos[4];
    float awayDir[4];

    *(VecQuad *)launchVelocity = 0;
    moby_transform_joint_to_world(&g_moby_pool_start_l02[((BrawlerLegsVars *)moby->pvars)->body], 4, jointPos);
    jointPos[2] = jointPos[2] + g_boss_spark_height_offset;
    FastVecSub(awayDir, g_camera_l02.pos, jointPos);
    awayDir[2] = 0.0f;
    vec_scale_to_length(awayDir, awayDir, g_boss_spark_away_speed);
    FastVecAdd(jointPos, jointPos, awayDir);
    vec_add_random_offset(jointPos, g_boss_spark_jitter);
    launchVelocity[2] = math_random_float_range(g_boss_spark_speed_min, g_boss_spark_speed_max) * PER_SEC(1);
    enemy_spawn_record(jointPos, launchVelocity, &g_boss_spark_spawn_record, math_random_int_below(2), 1);
}
