#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "pvars/joba_beam_shot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"

/* joba_spark_create_pal, the PAL copy of joba_spark_create: the same C, where scale FloatToInt(g_spark_duration / frame_time). */

extern float g_spark_create_speed __attribute__((sda));
extern float g_spark_frame_time_scale __attribute__((sda));
extern float g_spark_duration __attribute__((sda));

/* Same body as projectile_spawn_l02, minus the final call; this level's own data. */
u8 *joba_spark_create_pal(u8 *position, int owner, u8 *direction, float strength) {
    Moby *moby = CreateMoby(MOBY_CLASS_BEAM_SHOT);
    JobaBeamShotVars *vars;
    int frameCount;
    float frameTime;

    if (moby != 0) {
        moby->state = 0;
        moby->update_dist = 0xFF;
        frameTime = g_spark_frame_time_scale * PAL_SPEED(PER_SEC(1));
        vars = moby->pvars;
        vars->speed = strength;
        vec_scale_to_length(vars->direction, direction, frameTime);
        vec_copy(moby->position, position);
        vec_copy(moby->rot_rows, vars->direction);
        FastVecCross(moby->rot_rows[1], moby->rot_rows, g_hero.gravity_dir);
        vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], -1.0f);
        FastVecCross(moby->rot_rows[2], moby->rot_rows[1], moby->rot_rows);
        frameTime = g_spark_frame_time_scale * PAL_SPEED(PER_SEC(1));
        frameCount = PAL_FRAMES(FloatToInt(g_spark_duration / frameTime));
        vars->timer = frameCount;
        vars->step = 1.0f / IntToFloat(frameCount);
        *(int *)&vars->owner = owner;
        moby->state = 0;
        vars->progress = g_spark_create_speed;
        moby_rebuild_frame_from_transform(moby);
    }
    return moby;
}
