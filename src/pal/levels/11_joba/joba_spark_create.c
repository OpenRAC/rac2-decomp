#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "pvars/joba_beam_shot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"

/* joba_spark_create_pal, the PAL copy of joba_spark_create: the same C, where scale FloatToInt(g_spark_duration / frame_time). */


extern void moby_rebuild_frame_from_transform(u8 *);
extern float g_spark_create_speed __attribute__((sda));
extern float g_spark_frame_time_scale __attribute__((sda));
extern float g_spark_duration __attribute__((sda));

/* Same body as projectile_l02_spawn, minus the final call; this level's own data. */
u8 *joba_spark_create_pal(u8 *position, int owner, u8 *direction, float strength) {
    Moby *spark = CreateMoby(MOBY_CLASS_BEAM_SHOT);
    JobaBeamShotVars *vars;
    int frame_count;
    float frame_time;

    if (spark != 0) {
        spark->state = 0;
        spark->update_dist = 0xFF;
        frame_time = g_spark_frame_time_scale * PAL_SPEED(PER_SEC(1));
        vars = spark->pvars;
        vars->speed = strength;
        vec_scale_to_length(vars->direction, direction, frame_time);
        vec_copy(spark->position, position);
        vec_copy(spark->rot_rows, vars->direction);
        FastVecCross(spark->rot_rows[1], spark->rot_rows, g_hero.gravity_dir);
        vec_scale_to_length(spark->rot_rows[1], spark->rot_rows[1], -1.0f);
        FastVecCross(spark->rot_rows[2], spark->rot_rows[1], spark->rot_rows);
        frame_time = g_spark_frame_time_scale * PAL_SPEED(PER_SEC(1));
        frame_count = PAL_FRAMES(FloatToInt(g_spark_duration / frame_time));
        vars->timer = frame_count;
        vars->step = 1.0f / IntToFloat(frame_count);
        *(int *)&vars->owner = owner;
        spark->state = 0;
        vars->progress = g_spark_create_speed;
        moby_rebuild_frame_from_transform(spark);
    }
    return spark;
}
