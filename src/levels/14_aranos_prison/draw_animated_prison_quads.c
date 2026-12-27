#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/world_quad.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "pvars/prison_spark.h"
#include "game/render.h"
#include "game/math.h"
typedef struct { char pad[0x20]; float rate[4]; unsigned int start[4]; unsigned int end[4]; int timer[4]; float angle[4]; } PrisonVisualState;
extern void gfx_draw_rotated_billboard(void *, int, int, int, float, float, float);
extern void part_draw_spark_quads(void *);

extern CameraSystem g_camera_l14;
extern float g_spark_quad_progress[32], g_spark_quad_angles[32];

/* Draws the pulse effect: a glowing center quad, two fading rotating quads and the sparks. */
void DrawAnimatedPrisonQuads(Moby *self)
{
    char *state = self->pvars;
    int i;
    unsigned int color;
    float t, scale, angle;
    gfx_draw_rotated_billboard(self->position, *(int *)(state+0xb8), *(int *)(state+0xc0), 1,
        *(float *)(state+0xbc) * *(float *)(state+0x80), *(float *)(state+0x80)*0.5f, 0.0f);
    for (i=0; i<2; i++) {
        if (fast_dec_word_timer(state+0x50+i*4))
            ((PrisonVisualState *)state)->timer[i] = (int)((float)*(int *)(state+0x10) / ((PrisonVisualState *)state)->rate[i]);
        t = 1.0f - (float)((PrisonVisualState *)state)->timer[i] /
            (float)(int)((float)*(int *)(state+0x10) / ((PrisonVisualState *)state)->rate[i]);
        if (*(float *)(state+0x14) < t) {
            color = ((PrisonVisualState *)state)->end[i];
            color = (color & 0xffffff) + (((int)((1.0f-t)/(1.0f-*(float *)(state+0x14))*80.0f)+48)<<24);
        } else {
            color = FastTweenColor(((PrisonVisualState *)state)->start[i], ((PrisonVisualState *)state)->end[i], t / *(float *)(state+0x14));
            color = (color & 0xffffff) + (((int)(t / *(float *)(state+0x14)*80.0f)+48)<<24);
        }
        scale = *(float *)(state+0x80) * *(float *)(state+0x18);
        angle = math_wrap_angle_full_turn(t * (((PrisonVisualState *)state)->angle[i] * (2 * PI)));
        gfx_draw_rotated_billboard(self->position, *(int *)(state+0x1c), color, 1, scale, *(float *)(state+0x80)*0.5f, angle + -PI);
    }
    *(float *)state = FastAddRotations(*(float *)state, 0.007f);
    gfx_draw_rotated_billboard(self->position, *(int *)(state+4), *(int *)(state+0xC), 1,
        *(float *)(state+8)* *(float *)(state+0x80), *(float *)(state+0x80)*0.5f, *(float *)state);
    part_draw_spark_quads(self);
}

/* Draws 32 small spark quads that drift away from the object and fade out. */
void part_draw_spark_quads(void *owner)
{
    Moby *object = owner;
    WorldQuad q;
    float right[4], rotated[4], delta[4], axis[4];
    PrisonSparkVars *state = object->pvars;
    int i, j, color, corners = 4, reg = 0x47, mode = 5, alpha = 128;
    unsigned long testOn = 0x53001, testOff = 0x5360B;
    float scale;
    for (i = 0; i < 32; i++) {
        g_spark_quad_progress[i]+=1.0f/ *(int *)(&state->spark_frames);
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
