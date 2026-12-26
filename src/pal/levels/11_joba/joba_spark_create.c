#include "common.h"
#include "pvars/joba_beam_shot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* func_PAL_L11_0045EBA0, the PAL copy of func_L11_00458F90: the same C, where scale func_00283CF0(D_L11_001B1FDC / frame_time). */


extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern int FloatToInt(float);
extern float IntToFloat(int);
extern void moby_rebuild_frame_from_transform(u8 *);
extern float g_spark_create_speed __attribute__((sda));
extern float g_spark_frame_time_scale __attribute__((sda));
extern float g_spark_duration __attribute__((sda));

/* Same body as func_L02_004216F0, minus the final call; this level's own data. */
u8 *joba_spark_create_pal(u8 *position, int owner, u8 *direction, float strength) {
    Moby *spark = CreateMoby(0xE2D);
    JobaBeamShotVars *vars;
    int frame_count;
    float frame_time;

    if (spark != 0) {
        spark->state = 0;
        spark->update_dist = 0xFF;
        frame_time = g_spark_frame_time_scale * 0.020000001f;
        vars = spark->pvars;
        vars->speed = strength;
        vec_scale_to_length(vars->direction, direction, frame_time);
        *(VecQuad *)spark->position = *(VecQuad *)position;
        *(VecQuad *)spark->rot_rows = *(VecQuad *)vars->direction;
        FastVecCross(spark->rot_rows[1], spark->rot_rows, g_hero.gravity_dir);
        vec_scale_to_length(spark->rot_rows[1], spark->rot_rows[1], -1.0f);
        FastVecCross(spark->rot_rows[2], spark->rot_rows[1], spark->rot_rows);
        frame_time = g_spark_frame_time_scale * 0.020000001f;
        frame_count = (((int)(FloatToInt(g_spark_duration / frame_time)) * 5 + 2) / 6);
        vars->timer = frame_count;
        vars->step = 1.0f / IntToFloat(frame_count);
        *(int *)&vars->owner = owner;
        spark->state = 0;
        vars->progress = g_spark_create_speed;
        moby_rebuild_frame_from_transform(spark);
    }
    return spark;
}
