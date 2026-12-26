#include "names.h"
/* Shares the typed hero-motion layout with L04_002CC748-movement.c.
 * The dedicated -g profile retains retail padding before the slope division.
 */
#include "common.h"
#include "structs/hero.h"

extern void FastVecAdd(void *, void *, void *);
extern float FastVecLength(void *);
extern void vec_scale_to_length(float *, float *, float);
extern void FastVecSub(float *, float *, float *);
extern float FastVecDot(void *, void *);
extern void FastVecScale(void *, void *, float);

typedef int MovementQuadword __attribute__((mode(TI)));
typedef struct {
    float x, y, z, w;
} MovementVector;
extern void UpdateHeroAttachment(int, void *, void *);
extern float cam_get_view_space_vector_length(void *);
extern float cam_get_view_space_height(void *);
extern void cam_set_view_space_vector_length(void *, void *, float);
extern void cam_set_view_space_height(void *, void *, float);
extern void cam_project_vector_onto_view_plane(void *, void *);
extern void vec_clear_128(void *);
extern float vec_length_xy(void *);
extern void vec_set_length_xy(void *, void *, float);
extern void hero_resolve_collision_with_rewind(void);
extern void hero_l00_update_ground_contact(void);
extern void EaseHeroPositionToGoal(void);
extern float hero_get_speed_along_forward(void *);
/* Apply the hero's velocity and surface motion, then measure resolved displacement. */
void ApplyHeroMotionAndResolveCollisions(void) {
    float old[4], horizontal[4], flat[4];

    qcopy(old, g_hero.motion.pos);
    UpdateHeroAttachment((int)g_hero.ledge_moby, (MovementVector *)g_hero.motion.platform_delta,
                      g_hero.motion.rot);
    if (g_hero.state.current == HERO_STATE_WRENCH_SLAM || g_hero.state.current == HERO_STATE_GIANT_CLANK_JUMP ||
        g_hero.state.current == HERO_STATE_GIANT_CLANK_FALL || g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
        if (g_hero.collision_off_frames == 0) {
            if (cam_get_view_space_vector_length(g_hero.motion.velocity) > g_hero.capsule_radius - 0.02f) {
                cam_set_view_space_vector_length(g_hero.motion.velocity, g_hero.motion.velocity,
                                  g_hero.capsule_radius - 0.02f);
            }
        }
        if (cam_get_view_space_height(g_hero.motion.velocity) < -g_hero.ground_distance) {
            float x = -g_hero.ground_distance - 0.02f;
            if (x > 0.0f) x = 0.0f;
            cam_set_view_space_height(g_hero.motion.velocity, g_hero.motion.velocity, x);
        }
    } else if (g_hero.state.control_mode == HERO_MODE_GRIND) {
        if (g_hero.collision_off_frames == 0) {
            if (vec_length_xy(g_hero.motion.velocity) > g_hero.capsule_radius - 0.02f) {
                vec_set_length_xy(g_hero.motion.velocity, g_hero.motion.velocity,
                             g_hero.capsule_radius - 0.02f);
            }
        }
    } else {
        if (g_hero.state.control_mode == HERO_MODE_GRAPPLE) goto integrate;
        if (g_hero.state.control_mode == HERO_MODE_GRAPPLE_SWING) goto integrate;
        if (g_hero.state.current == 68) goto integrate;
        if (g_hero.collision_off_frames != 0) goto integrate;
        if (FastVecLength(g_hero.motion.velocity) > g_hero.capsule_radius - 0.02f) {
            vec_scale_to_length((float *)g_hero.motion.velocity, (float *)g_hero.motion.velocity,
                          g_hero.capsule_radius - 0.02f);
        }
    }
integrate:
    FastVecAdd(g_hero.motion.pos, g_hero.motion.pos, g_hero.motion.velocity);
    FastVecAdd(g_hero.motion.pos, g_hero.motion.pos, g_hero.move_impulse);
    vec_clear_128(g_hero.move_impulse);
    g_hero.wall_hit = 0;
    *(int *)&g_hero.coll_hit_moby = 0;
    if (FastVecLength((MovementVector *)g_hero.motion.platform_delta) <= 0.0001f) {
        hero_resolve_collision_with_rewind();
        hero_l00_update_ground_contact();
        FastVecSub((float *)(MovementVector *)g_hero.motion.displacement, (float *)g_hero.motion.pos, old);
        EaseHeroPositionToGoal();
    } else {
        hero_l00_update_ground_contact();
    }
    FastVecSub((float *)g_hero.motion.resolved_velocity, (float *)g_hero.motion.pos, old);
    qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.resolved_velocity);
    qcopy(g_hero.motion.resolved_velocity_z, g_hero.motion.resolved_velocity);
    vec_scale_to_length((float *)g_hero.motion.resolved_velocity,
                  (float *)g_hero.motion.resolved_velocity, 1.0f);
    {
        float x = FastVecDot(g_hero.motion.resolved_velocity, g_hero.motion.velocity);
        if (x < 0.0f) x = 0.0f;
        vec_scale_to_length((float *)g_hero.motion.resolved_velocity, (float *)g_hero.motion.velocity, x);
    }
    qcopy(horizontal, g_hero.motion.velocity);
    cam_project_vector_onto_view_plane(horizontal, horizontal);
    cam_project_vector_onto_view_plane(g_hero.motion.resolved_velocity_xy, g_hero.motion.resolved_velocity_xy);
    vec_scale_to_length((float *)g_hero.motion.resolved_velocity_xy,
                  (float *)g_hero.motion.resolved_velocity_xy, 1.0f);
    {
        float x = FastVecDot(g_hero.motion.resolved_velocity_xy, horizontal);
        if (x < 0.0f) x = 0.0f;
        vec_scale_to_length((float *)g_hero.motion.resolved_velocity_xy, horizontal, x);
    }
    qcopy(flat, g_hero.motion.velocity);
    cam_set_view_space_vector_length(flat, flat, 0.0f);
    cam_set_view_space_vector_length(g_hero.motion.resolved_velocity_z, g_hero.motion.resolved_velocity_z, 0.0f);
    vec_scale_to_length((float *)g_hero.motion.resolved_velocity_z,
                  (float *)g_hero.motion.resolved_velocity_z, 1.0f);
    {
        float x = FastVecDot(g_hero.motion.resolved_velocity_z, flat);
        if (x < 0.0f) x = 0.0f;
        vec_scale_to_length((float *)g_hero.motion.resolved_velocity_z, flat, x);
    }
    g_hero.motion.full_speed = FastVecLength(g_hero.motion.resolved_velocity);
    g_hero.motion.flat_speed = cam_get_view_space_vector_length(g_hero.motion.resolved_velocity);
    *(MovementQuadword *)horizontal = *(MovementQuadword *)g_hero.motion.resolved_velocity;
    g_hero.motion.forward_speed = hero_get_speed_along_forward(horizontal);
    g_hero.motion.vertical_speed = cam_get_view_space_height(g_hero.motion.resolved_velocity);
    if (g_hero.motion.forward_speed < 0.0f) g_hero.motion.forward_speed = 0.0f;
    qcopy(horizontal, g_hero.motion.pos);
    if (FastVecLength((MovementVector *)g_hero.motion.platform_delta) > 0.0001f) {
        float x;
        FastVecAdd(g_hero.motion.pos, g_hero.motion.pos, (MovementVector *)g_hero.motion.platform_delta);
        x = g_hero.motion.platform_delta[3];
        vec_clear_128((MovementVector *)g_hero.motion.platform_delta);
        g_hero.motion.platform_delta[3] = x;
        hero_resolve_collision_with_rewind();
        hero_l00_update_ground_contact();
        FastVecSub((float *)(MovementVector *)g_hero.motion.displacement, (float *)g_hero.motion.pos, old);
        EaseHeroPositionToGoal();
    }
    FastVecSub((float *)(MovementVector *)g_hero.motion.platform_carry, (float *)g_hero.motion.pos,
                  horizontal);
    g_hero.motion.platform_speed = FastVecLength((MovementVector *)g_hero.motion.platform_carry);
    g_hero.motion.platform_carry[3] = g_hero.motion.platform_delta[3];
    g_hero.motion.platform_delta[3] = 0.0f;
    FastVecSub((float *)(MovementVector *)g_hero.motion.displacement, (float *)g_hero.motion.pos, old);
    g_hero.motion.move_slope = 0.0f;
    if (g_hero.motion.flat_speed > 0.004f) {
        g_hero.motion.move_slope = g_hero.motion.displacement[2] / g_hero.motion.flat_speed;
        if (g_hero.motion.move_slope > 0.5f) g_hero.motion.move_slope = 0.5f;
        else if (g_hero.motion.move_slope < -0.5f) g_hero.motion.move_slope = -0.5f;
    }
    if (g_hero.motion.full_speed > 0.8666667342185974f) {
        FastVecScale((MovementVector *)g_hero.motion.displacement, (MovementVector *)g_hero.motion.displacement,
                      0.8666667342185974f / g_hero.motion.full_speed);
        g_hero.motion.full_speed = 0.8666667342185974f;
    }
}
