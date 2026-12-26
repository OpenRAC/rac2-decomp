#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
struct EffectState98 {
    short timer, duration, delay, pad6;
    float scale2, scale4, fade, scale;
    int visible, pad1c, a2, a3, a4, a5, a6, pad34, pad38, a7;
};
struct Camera98 {
    char pad0[0x140];
    float position[4];
    char pad150[0x10];
    float shake;
    int pad164, duration, timer;
    char pad170[0x200];
    float forward[4];
};
extern struct Camera98 g_camera_l05_state;
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void gravity_get_up_direction(void *, void *, int);
extern void FastVecCross(void *, void *, void *);
extern int fast_bsphere_check(void *, float);
extern float fast_vec_dist(void *, void *);
extern float FastVecDot(void *, void *);
extern float FastArcSin(float);
extern void emit_scaled_particle_burst_pal(void *, void *);

/* Spawns an explosion effect at the position, with a camera shake when the hero is near, and starts
   its particles (PAL). */
char *moby_spawn_explosion_effect_pal(void *position, int shake, int a2, int a3, int a4, int a5, int a6, int a7, float scale)
{
    float direction[4], normal[4], sphere[4], delta[4];
    Moby *obj;
    struct EffectState98 *state;
    obj = CreateMoby(0x12e8);
    if (obj) {
        state = obj->pvars;
        obj->update_dist = 0xff;
        obj->draw_dist = 0xff;
        obj->state = 0;
        qcopy(obj->position, position);
        obj->position[3] = 1.0f;
        FastVecSub(direction, g_camera_l05_state.position, obj->position);
        vec_scale_to_length(direction, direction, 1.0f);
        gravity_get_up_direction(obj->position, normal, 1);
        qcopy(obj->rot_rows, direction);
        FastVecCross(obj->rot_rows[1], obj->rot_rows, normal);
        vec_scale_to_length(obj->rot_rows[1], obj->rot_rows[1], 1.0f);
        FastVecCross(obj->rot_rows[2], obj->rot_rows[1], obj->rot_rows);
        obj->rot_rows[0][3] = obj->rot_rows[1][3] = obj->rot_rows[2][3] = 0.0f;
        state->duration = state->timer = 50;
        state->scale2 = scale * 2.0f;
        state->scale4 = scale * 4.0f;
        state->a2 = a2;
        state->a3 = a3;
        state->a4 = a4;
        state->a5 = a5;
        state->a6 = a6;
        state->a7 = a7;
        state->scale = scale;
        qcopy(sphere, obj->position);
        sphere[3] = scale * 3.0f;
        if (fast_bsphere_check(sphere, 128.0f) == 1) {
            state->delay = 8;
            state->fade = 0.125f;
            if (fast_vec_dist(position, g_camera_l05_state.position) < 48.0f && shake) {
                char *camera = (char *)&g_camera_l05_state;
                *(int *)(camera + 0x16c) = 0;
                *(int *)(camera + 0x168) = 33;
                *(float *)(camera + 0x160) = 0.075f;
            }
            if (state->visible) {
                FastVecSub(delta, obj->position, g_camera_l05_state.position);
                vec_scale_to_length(delta, delta, 1.0f);
                if (1.57079637f - FastArcSin(FastVecDot(delta, g_camera_l05_state.forward)) < 0.45378566f)
                    state->visible = 1;
                else
                    state->visible = 0;
            }
        } else {
            state->delay = 0;
            state->visible = 0;
        }
        emit_scaled_particle_burst_pal(obj, normal);
    }
    return obj;
}
