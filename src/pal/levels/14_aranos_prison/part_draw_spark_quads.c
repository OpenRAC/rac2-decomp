#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "pal_frames.h"
#include "structs/world_quad.h"
#include "vector_math.h"
#include "game/render.h"
/* part_draw_spark_quads_pal, the PAL copy of part_draw_spark_quads: the same C, where the frame count at 0xA8
   is scaled for 50 Hz. The initial value of color takes gcse's expression table from 109 to 111 buckets,
   which gives the three spilled PRE bases retail's stack slots. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/prison_spark.h"
extern CameraSystem g_camera_l14;
extern float g_spark_quad_progress[32], g_spark_quad_angles[32];

/* Draws 32 spark quads that rise from the effect, fade through their colours and turn about the view axis. */
void part_draw_spark_quads_pal(void *owner)
{
    Moby *object = owner;
    WorldQuad q;
    float right[4], rotated[4], delta[4], axis[4];
    PrisonSparkVars *state = object->pvars;
    int i, j, color = 0, corners = 4, reg = 0x47, mode = 5, alpha = 128;
    unsigned long testOn = 0x53001, testOff = 0x5360B;
    float scale;
    for (i = 0; i < 32; i++) {
        g_spark_quad_progress[i]+=1.0f/PAL_FRAMES(*(int *)(&state->spark_frames));
        if (g_spark_quad_progress[i]>1.0f) { g_spark_quad_progress[i]=0; g_spark_quad_angles[i]=math_random_float_range(-(PI / 2),(PI / 2)); }
    }
    gfx_init_quad_packet_state(&q,*(int *)(&state->spark_texture),1,alpha);
    q.clamp=mode;
    q.uv[0][0]=0; q.uv[0][1]=0; q.uv[1][0]=0; q.uv[1][1]=1;
    q.uv[2][0]=1; q.uv[2][1]=0; q.uv[3][0]=1; q.uv[3][1]=1;
    FastVecSub(right,(char *)g_camera_l14.pos,object->position);
    vec_scale_to_length(right,right,*(float *)(&state->size)*0.5f);
    vec_scale_to_length(axis,g_hero.gravity_dir,-1.0f);
    for (i = 0; i < 32; i++) {
        if (*(float *)(&state->spark_peak)<g_spark_quad_progress[i]) color=*(int *)(&state->spark_end_color);
        else color=FastTweenColor(*(int *)(&state->spark_start_color),*(int *)(&state->spark_end_color),g_spark_quad_progress[i]/ *(float *)(&state->spark_peak));
        q.colors[0]=q.colors[1]=q.colors[2]=q.colors[3]=color;
        math_apply_axis_rotation_to_quat(rotated,axis,right,g_spark_quad_angles[i]);
        FastVecCross(delta,right,rotated);
        vec_scale_to_length(delta,delta,*(float *)(&state->spark_distance)*(1.0f-g_spark_quad_progress[i]));
        scale=*(float *)(&state->spark_start_scale)+g_spark_quad_progress[i]*(*(float *)(&state->spark_end_scale)-*(float *)(&state->spark_start_scale));
        if (scale>1.0f) scale=1.0f;
        VU1_addGSregister(reg,testOn);
        for (j = 0; j < corners; j++) {
            qcopy(q.corners[j],object->position);
            if (j>=2) FastVecAdd(q.corners[j],q.corners[j],delta);
            else FastVecSub(q.corners[j],q.corners[j],delta);
            if (!(j&1)) {
                vec_scale_to_length(rotated,rotated,*(float *)(&state->size)*(1.0f-scale));
                FastVecAdd(q.corners[j],q.corners[j],rotated);
            } else {
                vec_scale_to_length(rotated,rotated,*(float *)(&state->size));
                FastVecAdd(q.corners[j],q.corners[j],rotated);
                q.colors[j]=*(int *)(&state->glow_color);
            }
            FastVecAdd(q.corners[j],q.corners[j],right);
        }
        draw_world_quad(&q,0,0);
    }
    VU1_addGSregister(reg,testOff);
}
