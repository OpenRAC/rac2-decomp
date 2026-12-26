#include "include_asm.h"

#include "common.h"
#include "structs/hero.h"
typedef struct MotionVector {
    float x, y, z, w;
} MotionVector;
typedef int VectorBits __attribute__((mode(TI)));
extern void UpdateHeroAttachment_pal(void *, void *, void *);
extern float cam_get_view_space_vector_length(void *);
extern float cam_get_view_space_height(void *);
extern void cam_set_view_space_height(void *, void *, float);
extern void cam_set_view_space_vector_length(void *, void *, float);
extern void cam_project_vector_onto_view_plane(void *, void *);
extern float hero_get_speed_along_forward(MotionVector *);
extern void hero_resolve_collision_with_rewind(void);
extern void EaseHeroPositionToGoal_pal(void);
extern void UpdateOozlaHeroGroundContacts(void);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void vec_clear_128(void *);
extern float FastVecLength(void *);
extern float FastVecDot(void *, void *);
extern void vec_scale_to_length(void *, void *, float);

/* Apply the hero's velocity, resolve contacts, then measure the movement that resulted. */
void ApplyHeroMovementAndResolveDisplacement_pal(void)
{
    MotionVector start __attribute__((aligned(16)));
    /* The horizontal velocity, then the resolved velocity, then the position before the platform move. */
    MotionVector work __attribute__((aligned(16)));
    MotionVector vertical __attribute__((aligned(16)));
    float amount;
    float zero;

    qcopy(&start, (MotionVector *)g_hero.motion.pos);
    UpdateHeroAttachment_pal(g_hero.ledge_moby, (MotionVector *)g_hero.motion.platform_delta, (MotionVector *)g_hero.motion.rot);

    /* Keep a step within the collision radius, and a fall within the ground distance. */
    if (g_hero.state.current == HERO_STATE_WRENCH_SLAM || g_hero.state.current == HERO_STATE_GIANT_CLANK_JUMP ||
        g_hero.state.current == HERO_STATE_GIANT_CLANK_FALL || g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
        if (g_hero.collision_off_frames == 0) {
            amount = cam_get_view_space_vector_length((MotionVector *)g_hero.motion.velocity);
            if (g_hero.capsule_radius - 0.02f < amount)
                cam_set_view_space_vector_length((MotionVector *)g_hero.motion.velocity, (MotionVector *)g_hero.motion.velocity, g_hero.capsule_radius - 0.02f);
        }
        amount = cam_get_view_space_height((MotionVector *)g_hero.motion.velocity);
        if (amount < -g_hero.ground_distance) {
            amount = -g_hero.ground_distance - 0.02f;
            if (0.0f < amount)
                amount = 0.0f;
            cam_set_view_space_height((MotionVector *)g_hero.motion.velocity, (MotionVector *)g_hero.motion.velocity, amount);
        }
    } else if (g_hero.collision_off_frames == 0) {
        amount = FastVecLength((MotionVector *)g_hero.motion.velocity);
        if (g_hero.capsule_radius - 0.02f < amount)
            vec_scale_to_length((MotionVector *)g_hero.motion.velocity, (MotionVector *)g_hero.motion.velocity, g_hero.capsule_radius - 0.02f);
    }

    /* Move, then resolve the collisions. */
    FastVecAdd((MotionVector *)g_hero.motion.pos, (MotionVector *)g_hero.motion.pos, (MotionVector *)g_hero.motion.velocity);
    FastVecAdd((MotionVector *)g_hero.motion.pos, (MotionVector *)g_hero.motion.pos, (MotionVector *)g_hero.move_impulse);
    vec_clear_128((MotionVector *)g_hero.move_impulse);
    g_hero.wall_hit = 0;
    g_hero.coll_hit_moby = 0;
    if (FastVecLength((MotionVector *)g_hero.motion.platform_delta) <= 0.0001f) {
        hero_resolve_collision_with_rewind();
        UpdateOozlaHeroGroundContacts();
        FastVecSub((MotionVector *)g_hero.motion.displacement, (MotionVector *)g_hero.motion.pos, &start);
        EaseHeroPositionToGoal_pal();
    } else {
        UpdateOozlaHeroGroundContacts();
    }

    /* The part of the movement along the velocity, in full and split horizontally and vertically. */
    FastVecSub((MotionVector *)g_hero.motion.resolved_velocity, (MotionVector *)g_hero.motion.pos, &start);
    qcopy((MotionVector *)g_hero.motion.resolved_velocity_xy, (MotionVector *)g_hero.motion.resolved_velocity);
    qcopy((MotionVector *)g_hero.motion.resolved_velocity_z, (MotionVector *)g_hero.motion.resolved_velocity);
    zero = 0.0f;
    vec_scale_to_length((MotionVector *)g_hero.motion.resolved_velocity, (MotionVector *)g_hero.motion.resolved_velocity, 1.0f);
    {
        float projection = FastVecDot((MotionVector *)g_hero.motion.resolved_velocity, (MotionVector *)g_hero.motion.velocity);
        if (projection < zero)
            projection = zero;
        vec_scale_to_length((MotionVector *)g_hero.motion.resolved_velocity, (MotionVector *)g_hero.motion.velocity, projection);
    }
    qcopy(&work, (MotionVector *)g_hero.motion.velocity);
    cam_project_vector_onto_view_plane(&work, &work);
    cam_project_vector_onto_view_plane((MotionVector *)g_hero.motion.resolved_velocity_xy, (MotionVector *)g_hero.motion.resolved_velocity_xy);
    vec_scale_to_length((MotionVector *)g_hero.motion.resolved_velocity_xy, (MotionVector *)g_hero.motion.resolved_velocity_xy, 1.0f);
    {
        float projection = FastVecDot((MotionVector *)g_hero.motion.resolved_velocity_xy, &work);
        if (projection < zero)
            projection = zero;
        vec_scale_to_length((MotionVector *)g_hero.motion.resolved_velocity_xy, &work, projection);
    }
    qcopy(&vertical, (MotionVector *)g_hero.motion.velocity);
    cam_set_view_space_vector_length(&vertical, &vertical, zero);
    cam_set_view_space_vector_length((MotionVector *)g_hero.motion.resolved_velocity_z, (MotionVector *)g_hero.motion.resolved_velocity_z, zero);
    vec_scale_to_length((MotionVector *)g_hero.motion.resolved_velocity_z, (MotionVector *)g_hero.motion.resolved_velocity_z, 1.0f);
    {
        float projection = FastVecDot((MotionVector *)g_hero.motion.resolved_velocity_z, &vertical);
        if (projection < zero)
            projection = zero;
        vec_scale_to_length((MotionVector *)g_hero.motion.resolved_velocity_z, &vertical, projection);
    }
    g_hero.motion.full_speed = FastVecLength((MotionVector *)g_hero.motion.resolved_velocity);
    g_hero.motion.flat_speed = cam_get_view_space_vector_length((MotionVector *)g_hero.motion.resolved_velocity);
    /* A plain value copy here; the other transfers go through qcopy. */
    *(VectorBits *)&work = *(VectorBits *)(MotionVector *)g_hero.motion.resolved_velocity;
    g_hero.motion.forward_speed = hero_get_speed_along_forward(&work);
    g_hero.motion.vertical_speed = cam_get_view_space_height((MotionVector *)g_hero.motion.resolved_velocity);
    if (g_hero.motion.forward_speed < zero)
        g_hero.motion.forward_speed = zero;

    /* Then follow the platform, keeping the w of its delta. */
    qcopy(&work, (MotionVector *)g_hero.motion.pos);
    if (0.0001f < FastVecLength((MotionVector *)g_hero.motion.platform_delta)) {
        float saved;

        FastVecAdd((MotionVector *)g_hero.motion.pos, (MotionVector *)g_hero.motion.pos, (MotionVector *)g_hero.motion.platform_delta);
        saved = g_hero.motion.platform_delta[3];
        vec_clear_128((MotionVector *)g_hero.motion.platform_delta);
        g_hero.motion.platform_delta[3] = saved;
        hero_resolve_collision_with_rewind();
        UpdateOozlaHeroGroundContacts();
        FastVecSub((MotionVector *)g_hero.motion.displacement, (MotionVector *)g_hero.motion.pos, &start);
        EaseHeroPositionToGoal_pal();
    }
    FastVecSub((MotionVector *)g_hero.motion.platform_carry, (MotionVector *)g_hero.motion.pos, &work);
    g_hero.motion.platform_speed = FastVecLength((MotionVector *)g_hero.motion.platform_carry);
    g_hero.motion.platform_carry[3] = g_hero.motion.platform_delta[3];
    g_hero.motion.platform_delta[3] = zero;

    /* Total displacement, its slope and a cap on its length. */
    FastVecSub((MotionVector *)g_hero.motion.displacement, (MotionVector *)g_hero.motion.pos, &start);
    g_hero.motion.move_slope = zero;
    if (0.004f < g_hero.motion.flat_speed) {
        g_hero.motion.move_slope = g_hero.motion.displacement[2] / g_hero.motion.flat_speed;
        if (0.5f < g_hero.motion.move_slope)
            g_hero.motion.move_slope = 0.5f;
        else if (g_hero.motion.move_slope < -0.5f)
            g_hero.motion.move_slope = -0.5f;
    }
    if (1.0400001f < g_hero.motion.full_speed) {
        FastVecScale((MotionVector *)g_hero.motion.displacement, (MotionVector *)g_hero.motion.displacement, 1.0400001f / g_hero.motion.full_speed);
        g_hero.motion.full_speed = 1.0400001f;
    }
}
