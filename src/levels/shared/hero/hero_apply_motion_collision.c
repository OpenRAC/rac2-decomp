#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"


extern void UpdateHeroAttachment(u32, void *, void *);
extern float cam_get_view_space_vector_length(char *);
extern void cam_set_view_space_vector_length(char *, int, float);
extern float cam_get_view_space_height(char *);
extern void cam_set_view_space_height(VecQuad *, VecQuad *, float);
extern float FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void vec_clear_128(VecQuad *);
extern void hero_resolve_collision_with_rewind(void);
extern void hero_probe_ground(void);
extern void FastVecSub(void *, void *, void *);
extern void EaseHeroPositionToGoal(void);
extern float FastVecDot(void *, void *);
extern void cam_project_vector_onto_view_plane(char *, char *);
extern float hero_get_speed_along_forward(void *);
extern void FastVecScale(void *, void *, float);

/* Measured resident prefix; this view does not claim the full hero extent. */



/* Integrate hero motion, resolve contacts, and measure the resulting displacement. */
void HeroApplyMotionCollision(void)
{
    Vec4 initial, planar, vertical;
    Vec4 *resolved;
    float limit, magnitude, component, savedW;
    int state;

    qcopy(initial.f, (char *)(Vec4 *)g_hero.motion.pos);
    UpdateHeroAttachment((u32)g_hero.ledge_moby, (char *)(Vec4 *)g_hero.motion.platform_delta, g_hero.motion.rot);
    state = g_hero.state.current;
    if (state == 0x14 || state == 0x5B || state == 0x58 || state == 0x81) {
        if (g_hero.collision_off_frames == 0) {
            magnitude = cam_get_view_space_vector_length((char *)(Vec4 *)g_hero.motion.velocity);
            limit = g_hero.capsule_radius - 0.02f;
            if (limit < magnitude)
                cam_set_view_space_vector_length((char *)(Vec4 *)g_hero.motion.velocity, (int)(char *)(Vec4 *)g_hero.motion.velocity, limit);
        }
        component = cam_get_view_space_height((char *)(Vec4 *)g_hero.motion.velocity);
        if (component < -g_hero.ground_distance) {
            limit = -g_hero.ground_distance - 0.02f;
            if (limit > 0.0f)
                limit = 0.0f;
            cam_set_view_space_height((VecQuad *)(char *)(Vec4 *)g_hero.motion.velocity, (VecQuad *)(char *)(Vec4 *)g_hero.motion.velocity, limit);
        }
    } else if (g_hero.state.control_mode != HERO_MODE_GRAPPLE) {
        if (g_hero.state.control_mode != HERO_MODE_GRAPPLE_SWING) {
            if (state != 0x44 && g_hero.collision_off_frames == 0) {
                magnitude = FastVecLength((char *)(Vec4 *)g_hero.motion.velocity);
                limit = g_hero.capsule_radius - 0.02f;
                if (limit < magnitude)
                    vec_scale_to_length((char *)(Vec4 *)g_hero.motion.velocity, (char *)(Vec4 *)g_hero.motion.velocity, limit);
            }
        }
    }
    FastVecAdd((char *)(Vec4 *)g_hero.motion.pos, (char *)(Vec4 *)g_hero.motion.pos, (char *)(Vec4 *)g_hero.motion.velocity);
    FastVecAdd((char *)(Vec4 *)g_hero.motion.pos, (char *)(Vec4 *)g_hero.motion.pos, (Vec4 *)g_hero.move_impulse);
    vec_clear_128((VecQuad *)(Vec4 *)g_hero.move_impulse);
    g_hero.wall_hit = 0;
    *(u32 *)&g_hero.coll_hit_moby = 0;
    if (FastVecLength((char *)(Vec4 *)g_hero.motion.platform_delta) <= 0.0001f) {
        hero_resolve_collision_with_rewind();
        hero_probe_ground();
        FastVecSub((char *)(Vec4 *)g_hero.motion.displacement, (char *)(Vec4 *)g_hero.motion.pos, initial.f);
        EaseHeroPositionToGoal();
    } else {
        hero_probe_ground();
    }

    resolved = (Vec4 *)g_hero.motion.resolved_velocity;
    FastVecSub((char *)resolved, (char *)(Vec4 *)g_hero.motion.pos, initial.f);
    qcopy((char *)(Vec4 *)g_hero.motion.resolved_velocity_xy, (char *)resolved);
    qcopy((char *)(Vec4 *)g_hero.motion.resolved_velocity_z, (char *)resolved);
    vec_scale_to_length((char *)resolved, (char *)resolved, 1.0f);
    magnitude = FastVecDot((char *)resolved, (char *)(Vec4 *)g_hero.motion.velocity);
    if (magnitude < 0.0f)
        magnitude = 0.0f;
    vec_scale_to_length((char *)resolved, (char *)(Vec4 *)g_hero.motion.velocity, magnitude);
    qcopy(planar.f, (char *)(Vec4 *)g_hero.motion.velocity);
    cam_project_vector_onto_view_plane((char *)planar.f, (char *)planar.f);
    cam_project_vector_onto_view_plane((char *)(Vec4 *)g_hero.motion.resolved_velocity_xy, (char *)(Vec4 *)g_hero.motion.resolved_velocity_xy);
    vec_scale_to_length((char *)(Vec4 *)g_hero.motion.resolved_velocity_xy, (char *)(Vec4 *)g_hero.motion.resolved_velocity_xy, 1.0f);
    magnitude = FastVecDot((char *)(Vec4 *)g_hero.motion.resolved_velocity_xy, planar.f);
    if (magnitude < 0.0f)
        magnitude = 0.0f;
    vec_scale_to_length((char *)(Vec4 *)g_hero.motion.resolved_velocity_xy, planar.f, magnitude);
    qcopy(vertical.f, (char *)(Vec4 *)g_hero.motion.velocity);
    cam_set_view_space_vector_length((char *)vertical.f, (int)vertical.f, 0.0f);
    cam_set_view_space_vector_length((char *)(Vec4 *)g_hero.motion.resolved_velocity_z, (int)(char *)(Vec4 *)g_hero.motion.resolved_velocity_z, 0.0f);
    vec_scale_to_length((char *)(Vec4 *)g_hero.motion.resolved_velocity_z, (char *)(Vec4 *)g_hero.motion.resolved_velocity_z, 1.0f);
    magnitude = FastVecDot((char *)(Vec4 *)g_hero.motion.resolved_velocity_z, vertical.f);
    if (magnitude < 0.0f)
        magnitude = 0.0f;
    vec_scale_to_length((char *)(Vec4 *)g_hero.motion.resolved_velocity_z, vertical.f, magnitude);
    g_hero.motion.full_speed = FastVecLength((char *)resolved);
    magnitude = cam_get_view_space_vector_length((char *)resolved);
    planar.q = (VecQuad)resolved->q;
    g_hero.motion.flat_speed = magnitude;
    g_hero.motion.forward_speed = hero_get_speed_along_forward(planar.f);
    g_hero.motion.vertical_speed = cam_get_view_space_height((char *)resolved);
    if (g_hero.motion.forward_speed < 0.0f)
        g_hero.motion.forward_speed = 0.0f;
    qcopy(planar.f, (char *)(Vec4 *)g_hero.motion.pos);
    if (FastVecLength((char *)(Vec4 *)g_hero.motion.platform_delta) > 0.0001f) {
        FastVecAdd((char *)(Vec4 *)g_hero.motion.pos, (char *)(Vec4 *)g_hero.motion.pos, (char *)(Vec4 *)g_hero.motion.platform_delta);
        savedW = g_hero.motion.platform_delta[3];
        vec_clear_128((VecQuad *)(char *)(Vec4 *)g_hero.motion.platform_delta);
        g_hero.motion.platform_delta[3] = savedW;
        hero_resolve_collision_with_rewind();
        hero_probe_ground();
        FastVecSub((char *)(Vec4 *)g_hero.motion.displacement, (char *)(Vec4 *)g_hero.motion.pos, initial.f);
        EaseHeroPositionToGoal();
    }
    FastVecSub((char *)(Vec4 *)g_hero.motion.platform_carry, (char *)(Vec4 *)g_hero.motion.pos, planar.f);
    g_hero.motion.platform_speed = FastVecLength((char *)(Vec4 *)g_hero.motion.platform_carry);
    g_hero.motion.platform_carry[3] = g_hero.motion.platform_delta[3];
    g_hero.motion.platform_delta[3] = 0.0f;
    FastVecSub((char *)(Vec4 *)g_hero.motion.displacement, (char *)(Vec4 *)g_hero.motion.pos, initial.f);
    g_hero.motion.move_slope = 0.0f;
    if (g_hero.motion.flat_speed > 0.004f) {
        g_hero.motion.move_slope = g_hero.motion.displacement[2] / g_hero.motion.flat_speed;
        if (g_hero.motion.move_slope > 0.5f)
            g_hero.motion.move_slope = 0.5f;
        else if (g_hero.motion.move_slope < -0.5f)
            g_hero.motion.move_slope = -0.5f;
    }
    if (g_hero.motion.full_speed > 0.86666673f) {
        FastVecScale((char *)(Vec4 *)g_hero.motion.displacement, (char *)(Vec4 *)g_hero.motion.displacement, 0.86666673f / g_hero.motion.full_speed);
        g_hero.motion.full_speed = 0.86666673f;
    }
}
