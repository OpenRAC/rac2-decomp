#include "include_asm.h"

#include "common.h"
#include "structs/hero.h"
extern void FastVecAdd(void *, void *, void *);
extern float FastVecLength(void *);
extern void vec_scale_to_length(float *, float *, float);
extern void FastVecSub(float *, float *, float *);
extern float FastVecDot(void *, void *);
extern void FastVecScale(void *, void *, float);
typedef int MovementQuadword __attribute__((mode(TI)));
extern void UpdateHeroAttachment_pal(int, void *, void *);
extern float cam_get_view_space_vector_length(void *);
extern float cam_get_view_space_height(void *);
extern void cam_set_view_space_vector_length(void *, void *, float);
extern void cam_set_view_space_height(void *, void *, float);
extern void cam_project_vector_onto_view_plane(void *, void *);
extern void vec_clear_128(void *);
extern void hero_resolve_collision_with_rewind(void);
extern void Hero_ProbeGround(void);
extern void EaseHeroPositionToGoal_pal(void);
extern float hero_get_speed_along_forward(void *);

/* Moves the hero by its velocity, impulse and surface motion, then measures the
   resolved displacement and the speeds derived from it. */
void ApplyHeroVelocityAndResolveDisplacement_pal(void) {
    float old[4];
    float horizontal[4];
    float flat[4];

    qcopy(old, (&g_hero.motion));
    UpdateHeroAttachment_pal((s32)g_hero.ledge_moby, (g_hero.motion.platform_delta),
                      (g_hero.motion.rot));
    if (g_hero.state.current == HERO_STATE_WRENCH_SLAM || g_hero.state.current == HERO_STATE_GIANT_CLANK_JUMP ||
        g_hero.state.current == HERO_STATE_GIANT_CLANK_FALL || g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
        if (g_hero.collision_off_frames == 0) {
            if (cam_get_view_space_vector_length((g_hero.motion.velocity)) > g_hero.capsule_radius - 0.02f) {
                cam_set_view_space_vector_length((g_hero.motion.velocity), (g_hero.motion.velocity),
                                  g_hero.capsule_radius - 0.02f);
            }
        }
        if (cam_get_view_space_height((g_hero.motion.velocity)) < -g_hero.ground_distance) {
            float fall = -g_hero.ground_distance - 0.02f;

            if (fall > 0.0f)
                fall = 0.0f;
            cam_set_view_space_height((g_hero.motion.velocity), (g_hero.motion.velocity), fall);
        }
    } else if (g_hero.state.control_mode != HERO_MODE_GRAPPLE) {
        if (g_hero.state.control_mode != HERO_MODE_GRAPPLE_SWING) {
            if (g_hero.collision_off_frames == 0) {
                if (FastVecLength((g_hero.motion.velocity)) > g_hero.capsule_radius - 0.02f) {
                    vec_scale_to_length((g_hero.motion.velocity), (g_hero.motion.velocity),
                                  g_hero.capsule_radius - 0.02f);
                }
            }
        }
    }
    FastVecAdd((&g_hero.motion), (&g_hero.motion), (g_hero.motion.velocity));
    FastVecAdd((&g_hero.motion), (&g_hero.motion), (g_hero.move_impulse));
    vec_clear_128((g_hero.move_impulse));
    g_hero.wall_hit = 0;
    *(s32 *)&g_hero.coll_hit_moby = 0;
    if (FastVecLength((g_hero.motion.platform_delta)) <= 0.0001f) {
        hero_resolve_collision_with_rewind();
        Hero_ProbeGround();
        FastVecSub((g_hero.motion.displacement), (&g_hero.motion), old);
        EaseHeroPositionToGoal_pal();
    } else {
        Hero_ProbeGround();
    }

    /* the move actually made, projected on the velocity in three variants */
    FastVecSub((g_hero.motion.resolved_velocity), (&g_hero.motion), old);
    qcopy((g_hero.motion.resolved_velocity_xy), (g_hero.motion.resolved_velocity));
    qcopy((g_hero.motion.resolved_velocity_z), (g_hero.motion.resolved_velocity));
    vec_scale_to_length((g_hero.motion.resolved_velocity), (g_hero.motion.resolved_velocity), 1.0f);
    {
        float dot = FastVecDot((g_hero.motion.resolved_velocity), (g_hero.motion.velocity));

        if (dot < 0.0f)
            dot = 0.0f;
        vec_scale_to_length((g_hero.motion.resolved_velocity), (g_hero.motion.velocity), dot);
    }
    qcopy(horizontal, (g_hero.motion.velocity));
    cam_project_vector_onto_view_plane(horizontal, horizontal);
    cam_project_vector_onto_view_plane((g_hero.motion.resolved_velocity_xy), (g_hero.motion.resolved_velocity_xy));
    vec_scale_to_length((g_hero.motion.resolved_velocity_xy), (g_hero.motion.resolved_velocity_xy),
                  1.0f);
    {
        float dot = FastVecDot((g_hero.motion.resolved_velocity_xy), horizontal);

        if (dot < 0.0f)
            dot = 0.0f;
        vec_scale_to_length((g_hero.motion.resolved_velocity_xy), horizontal, dot);
    }
    qcopy(flat, (g_hero.motion.velocity));
    cam_set_view_space_vector_length(flat, flat, 0.0f);
    cam_set_view_space_vector_length((g_hero.motion.resolved_velocity_z), (g_hero.motion.resolved_velocity_z), 0.0f);
    vec_scale_to_length((g_hero.motion.resolved_velocity_z), (g_hero.motion.resolved_velocity_z), 1.0f);
    {
        float dot = FastVecDot((g_hero.motion.resolved_velocity_z), flat);

        if (dot < 0.0f)
            dot = 0.0f;
        vec_scale_to_length((g_hero.motion.resolved_velocity_z), flat, dot);
    }

    g_hero.motion.full_speed = FastVecLength((g_hero.motion.resolved_velocity));
    g_hero.motion.flat_speed = cam_get_view_space_vector_length((g_hero.motion.resolved_velocity));
    *(MovementQuadword *)horizontal = *(MovementQuadword *)(g_hero.motion.resolved_velocity);
    g_hero.motion.forward_speed = hero_get_speed_along_forward(horizontal);
    g_hero.motion.vertical_speed = cam_get_view_space_height((g_hero.motion.resolved_velocity));
    if (g_hero.motion.forward_speed < 0.0f)
        g_hero.motion.forward_speed = 0.0f;

    /* the part of the move caused by the surface the hero stands on */
    qcopy(horizontal, (&g_hero.motion));
    if (FastVecLength((g_hero.motion.platform_delta)) > 0.0001f) {
        float surface_w;

        FastVecAdd((&g_hero.motion), (&g_hero.motion), (g_hero.motion.platform_delta));
        surface_w = g_hero.motion.platform_delta[3];
        vec_clear_128((g_hero.motion.platform_delta));
        g_hero.motion.platform_delta[3] = surface_w;
        hero_resolve_collision_with_rewind();
        Hero_ProbeGround();
        FastVecSub((g_hero.motion.displacement), (&g_hero.motion), old);
        EaseHeroPositionToGoal_pal();
    }
    FastVecSub((g_hero.motion.platform_carry), (&g_hero.motion), horizontal);
    g_hero.motion.platform_speed = FastVecLength((g_hero.motion.platform_carry));
    g_hero.motion.platform_carry[3] = g_hero.motion.platform_delta[3];
    g_hero.motion.platform_delta[3] = 0.0f;
    FastVecSub((g_hero.motion.displacement), (&g_hero.motion), old);

    g_hero.motion.move_slope = 0.0f;
    if (g_hero.motion.flat_speed > 0.004f) {
        g_hero.motion.move_slope = g_hero.motion.displacement[2] / g_hero.motion.flat_speed;
        if (g_hero.motion.move_slope > 0.5f)
            g_hero.motion.move_slope = 0.5f;
        else if (g_hero.motion.move_slope < -0.5f)
            g_hero.motion.move_slope = -0.5f;
    }
    if (g_hero.motion.full_speed > 1.0400001f) {
        FastVecScale((g_hero.motion.displacement), (g_hero.motion.displacement),
                      1.0400001f / g_hero.motion.full_speed);
        g_hero.motion.full_speed = 1.0400001f;
    }
}
