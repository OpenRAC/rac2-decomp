#include "common.h"
#include "pvars/joba_beam_shot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"


extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern int FloatToInt(float);
extern float IntToFloat(int);
extern void moby_rebuild_frame_from_transform(u8 *);
extern float g_spark_create_speed __attribute__((sda));
extern float g_spark_frame_time_scale __attribute__((sda));
extern float g_spark_duration __attribute__((sda));

/* Same body as func_L02_004216F0, minus the final call; this level's own data. */
u8 *joba_spark_create(u8 *position, int owner, u8 *direction, float speed) {
    Moby *moby = CreateMoby(0xE2D /* moby class 3629 */);
    JobaBeamShotVars *vars;
    int frameCount;
    float frameTime;

    if (moby != 0) {
        moby->state = 0;
        moby->update_dist = 0xFF;
        frameTime = g_spark_frame_time_scale * 0.016666668f;
        vars = moby->pvars;
        vars->speed = speed;
        vec_scale_to_length(vars->direction, direction, frameTime);
        *(VecQuad *)moby->position = *(VecQuad *)position;
        *(VecQuad *)moby->rot_rows = *(VecQuad *)vars->direction;
        FastVecCross(moby->rot_rows[1], moby->rot_rows, g_hero.gravity_dir);
        vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], -1.0f);
        FastVecCross(moby->rot_rows[2], moby->rot_rows[1], moby->rot_rows);
        frameTime = g_spark_frame_time_scale * 0.016666668f;
        frameCount = FloatToInt(g_spark_duration / frameTime);
        vars->timer = frameCount;
        vars->step = 1.0f / IntToFloat(frameCount);
        *(int *)&vars->owner = owner;
        moby->state = 0;
        vars->progress = g_spark_create_speed;
        moby_rebuild_frame_from_transform(moby);
    }
    return moby;
}
