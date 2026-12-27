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
extern void gfx_draw_rotated_billboard(void *, int, int, int, float, float, float);
extern void part_draw_spark_quads(void *);

extern CameraSystem g_camera_l14;
extern float g_spark_quad_progress[32], g_spark_quad_angles[32];

/* Draws the pulse effect: a glowing center quad, two fading rotating quads and the sparks. */
void DrawAnimatedPrisonQuads(Moby *self)
{
    PrisonSparkVars *vars = self->pvars;
    int i;
    unsigned int color;
    float t, scale, angle;
    gfx_draw_rotated_billboard(self->position, vars->core_texture, vars->core_color, 1,
        vars->core_scale * vars->size, vars->size*0.5f, 0.0f);
    for (i=0; i<2; i++) {
        if (fast_dec_word_timer(&vars->ring_timer[i]))
            vars->ring_timer[i] = (int)((float)vars->ring_frames / vars->ring_rate[i]);
        t = 1.0f - (float)vars->ring_timer[i] /
            (float)(int)((float)vars->ring_frames / vars->ring_rate[i]);
        if (vars->ring_peak < t) {
            color = vars->ring_end_color[i];
            color = (color & 0xffffff) + (((int)((1.0f-t)/(1.0f-vars->ring_peak)*80.0f)+48)<<24);
        } else {
            color = FastTweenColor(vars->ring_start_color[i], vars->ring_end_color[i], t / vars->ring_peak);
            color = (color & 0xffffff) + (((int)(t / vars->ring_peak*80.0f)+48)<<24);
        }
        scale = vars->size * vars->ring_scale;
        angle = math_wrap_angle_full_turn(t * (vars->ring_turns[i] * (2 * PI)));
        gfx_draw_rotated_billboard(self->position, vars->ring_texture, color, 1, scale, vars->size*0.5f, angle + -PI);
    }
    vars->glow_angle = FastAddRotations(vars->glow_angle, 0.007f);
    gfx_draw_rotated_billboard(self->position, vars->glow_texture, vars->glow_color, 1,
        vars->glow_scale* vars->size, vars->size*0.5f, vars->glow_angle);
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
        g_spark_quad_progress[i]+=1.0f/ state->spark_frames;
        if (g_spark_quad_progress[i]>1.0f) { g_spark_quad_progress[i]=0; g_spark_quad_angles[i]=math_random_float_range(-(PI / 2),(PI / 2)); }
    }
    gfx_init_quad_packet_state(&q,state->spark_texture,1,alpha);
    q.clamp=mode;
    q.uv[0][0]=0; q.uv[0][1]=0; q.uv[1][0]=0; q.uv[1][1]=1;
    q.uv[2][0]=1; q.uv[2][1]=0; q.uv[3][0]=1; q.uv[3][1]=1;
    FastVecSub(right,(char *)g_camera_l14.pos,object->position);
    vec_scale_to_length(right,right,state->size*0.5f);
    vec_scale_to_length(axis,g_hero.gravity_dir,-1.0f);
    for (i = 0; i < 32; i++) {
        if (state->spark_peak<g_spark_quad_progress[i]) color=state->spark_end_color;
        else color=FastTweenColor(state->spark_start_color,state->spark_end_color,g_spark_quad_progress[i]/ state->spark_peak);
        q.colors[0]=q.colors[1]=q.colors[2]=q.colors[3]=color;
        math_apply_axis_rotation_to_quat(rotated,axis,right,g_spark_quad_angles[i]);
        FastVecCross(delta,right,rotated);
        vec_scale_to_length(delta,delta,state->spark_distance*(1.0f-g_spark_quad_progress[i]));
        scale=state->spark_start_scale+g_spark_quad_progress[i]*(state->spark_end_scale-state->spark_start_scale);
        if (scale>1.0f) scale=1.0f;
        VU1_addGSregister(reg,testOn);
        for (j = 0; j < corners; j++) {
            qcopy(q.corners[j],object->position);
            if (j>=2) FastVecAdd(q.corners[j],q.corners[j],delta);
            else FastVecSub(q.corners[j],q.corners[j],delta);
            if (!(j&1)) {
                vec_scale_to_length(rotated,rotated,state->size*(1.0f-scale));
                FastVecAdd(q.corners[j],q.corners[j],rotated);
            } else {
                vec_scale_to_length(rotated,rotated,state->size);
                FastVecAdd(q.corners[j],q.corners[j],rotated);
                q.colors[j]=state->glow_color;
            }
            FastVecAdd(q.corners[j],q.corners[j],right);
        }
        draw_world_quad(&q,0,0);
    }
    VU1_addGSregister(reg,testOff);
}
