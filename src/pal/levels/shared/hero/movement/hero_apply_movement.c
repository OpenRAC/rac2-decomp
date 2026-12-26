#include "include_asm.h"

#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern void UpdateHeroAttachment_pal(int,void *,void *);
extern float cam_get_view_space_vector_length(char *);
extern float cam_get_view_space_height(char *);
extern void cam_set_view_space_vector_length(char *,char *,float);
extern void cam_set_view_space_height(VecQuad *,VecQuad *,float);
extern float vec_length_xy(void *);
extern void vec_set_length_xy(void *,void *,float);
extern float FastVecLength(void *);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern void FastVecSub(void *,void *,void *);
extern void vec_clear_128(VecQuad *);
extern float FastVecDot(void *,void *);
extern void FastVecScale(void *,void *,float);
extern void hero_resolve_collision_with_rewind(void);
extern void hero_probe_ground(void);
extern void EaseHeroPositionToGoal_pal(void);
extern void cam_project_vector_onto_view_plane(char *,char *);
extern float hero_get_speed_along_forward(void *);

/* Applies the player's movement for this frame, limits the speed, and records how far the player
 * moved (PAL). */
void hero_apply_movement_pal(void)
{
    float old_position[4],horizontal[4],vertical[4];
    float limit,saved;
    qcopy(old_position,g_hero.motion.pos);
    UpdateHeroAttachment_pal((int)g_hero.ledge_moby,g_hero.motion.platform_delta,g_hero.motion.rot);
    if (g_hero.state.current==HERO_STATE_WRENCH_SLAM || g_hero.state.current==HERO_STATE_GIANT_CLANK_JUMP || g_hero.state.current==HERO_STATE_GIANT_CLANK_FALL || g_hero.state.current==HERO_STATE_BOUNCE_JUMP) {
        if (g_hero.collision_off_frames==0 && cam_get_view_space_vector_length(g_hero.motion.velocity)>g_hero.capsule_radius-0.02f)
            cam_set_view_space_vector_length(g_hero.motion.velocity,g_hero.motion.velocity,g_hero.capsule_radius-0.02f);
        if (cam_get_view_space_height(g_hero.motion.velocity) < -g_hero.ground_distance) {
            limit=-g_hero.ground_distance-0.02f;
            if (limit>0.0f) limit=0.0f;
            cam_set_view_space_height((VecQuad *)g_hero.motion.velocity,(VecQuad *)g_hero.motion.velocity,limit);
        }
    } else if (g_hero.state.control_mode==HERO_MODE_GRIND) {
        if (g_hero.collision_off_frames==0 && vec_length_xy(g_hero.motion.velocity)>g_hero.capsule_radius-0.02f)
            vec_set_length_xy(g_hero.motion.velocity,g_hero.motion.velocity,g_hero.capsule_radius-0.02f);
    } else {
        if (g_hero.state.control_mode != HERO_MODE_GRAPPLE) {
            if (g_hero.state.control_mode != HERO_MODE_GRAPPLE_SWING) {
                if (g_hero.collision_off_frames==0 && FastVecLength(g_hero.motion.velocity)>g_hero.capsule_radius-0.02f)
                    vec_scale_to_length(g_hero.motion.velocity,g_hero.motion.velocity,g_hero.capsule_radius-0.02f);
            }
        }
    }
    FastVecAdd(g_hero.motion.pos,g_hero.motion.pos,g_hero.motion.velocity);
    FastVecAdd(g_hero.motion.pos,g_hero.motion.pos,g_hero.move_impulse);
    vec_clear_128((VecQuad *)g_hero.move_impulse);
    g_hero.wall_hit=0;
    *(int *)&g_hero.coll_hit_moby=0;
    if (FastVecLength(g_hero.motion.platform_delta)<=0.0001f) {
        hero_resolve_collision_with_rewind();
        hero_probe_ground();
        FastVecSub(g_hero.motion.displacement,g_hero.motion.pos,old_position);
        EaseHeroPositionToGoal_pal();
    } else hero_probe_ground();
    FastVecSub(g_hero.motion.resolved_velocity,g_hero.motion.pos,old_position);
    qcopy(g_hero.motion.resolved_velocity_xy,g_hero.motion.resolved_velocity);
    qcopy(g_hero.motion.resolved_velocity_z,g_hero.motion.resolved_velocity);
    vec_scale_to_length(g_hero.motion.resolved_velocity,g_hero.motion.resolved_velocity,1.0f);
    { float dot;
    dot=FastVecDot(g_hero.motion.resolved_velocity,g_hero.motion.velocity);
    if (dot<0.0f) dot=0.0f;
    vec_scale_to_length(g_hero.motion.resolved_velocity,g_hero.motion.velocity,dot);
    }
    qcopy(horizontal,g_hero.motion.velocity);
    cam_project_vector_onto_view_plane((char *)horizontal,(char *)horizontal);
    cam_project_vector_onto_view_plane(g_hero.motion.resolved_velocity_xy,g_hero.motion.resolved_velocity_xy);
    vec_scale_to_length(g_hero.motion.resolved_velocity_xy,g_hero.motion.resolved_velocity_xy,1.0f);
    { float dot;
    dot=FastVecDot(g_hero.motion.resolved_velocity_xy,horizontal);
    if (dot<0.0f) dot=0.0f;
    vec_scale_to_length(g_hero.motion.resolved_velocity_xy,horizontal,dot);
    }
    qcopy(vertical,g_hero.motion.velocity);
    cam_set_view_space_vector_length((char *)vertical,(char *)vertical,0.0f);
    cam_set_view_space_vector_length(g_hero.motion.resolved_velocity_z,g_hero.motion.resolved_velocity_z,0.0f);
    vec_scale_to_length(g_hero.motion.resolved_velocity_z,g_hero.motion.resolved_velocity_z,1.0f);
    { float dot;
    dot=FastVecDot(g_hero.motion.resolved_velocity_z,vertical);
    if (dot<0.0f) dot=0.0f;
    vec_scale_to_length(g_hero.motion.resolved_velocity_z,vertical,dot);
    }
    g_hero.motion.full_speed=FastVecLength(g_hero.motion.resolved_velocity);
    g_hero.motion.flat_speed=cam_get_view_space_vector_length(g_hero.motion.resolved_velocity);
    *(VecQuad *)horizontal=*(VecQuad *)g_hero.motion.resolved_velocity;
    g_hero.motion.forward_speed=hero_get_speed_along_forward(horizontal);
    g_hero.motion.vertical_speed=cam_get_view_space_height(g_hero.motion.resolved_velocity);
    if (g_hero.motion.forward_speed<0.0f) g_hero.motion.forward_speed=0.0f;
    qcopy(horizontal,g_hero.motion.pos);
    if (FastVecLength(g_hero.motion.platform_delta)>0.0001f) {
        FastVecAdd(g_hero.motion.pos,g_hero.motion.pos,g_hero.motion.platform_delta);
        saved=g_hero.motion.platform_delta[3];
        vec_clear_128((VecQuad *)g_hero.motion.platform_delta);
        g_hero.motion.platform_delta[3]=saved;
        hero_resolve_collision_with_rewind();
        hero_probe_ground();
        FastVecSub(g_hero.motion.displacement,g_hero.motion.pos,old_position);
        EaseHeroPositionToGoal_pal();
    }
    FastVecSub(g_hero.motion.platform_carry,g_hero.motion.pos,horizontal);
    g_hero.motion.platform_speed=FastVecLength(g_hero.motion.platform_carry);
    g_hero.motion.platform_carry[3]=g_hero.motion.platform_delta[3];
    g_hero.motion.platform_delta[3]=0.0f;
    FastVecSub(g_hero.motion.displacement,g_hero.motion.pos,old_position);
    g_hero.motion.move_slope=0.0f;
    if (g_hero.motion.flat_speed>0.004f) {
        g_hero.motion.move_slope=g_hero.motion.displacement[2]/ g_hero.motion.flat_speed;
        if (g_hero.motion.move_slope>0.5f) g_hero.motion.move_slope=0.5f;
        else if (g_hero.motion.move_slope<-0.5f) g_hero.motion.move_slope=-0.5f;
    }
    if (g_hero.motion.full_speed>1.0400001f) {
        FastVecScale(g_hero.motion.displacement,g_hero.motion.displacement,1.0400001f/ g_hero.motion.full_speed);
        g_hero.motion.full_speed=1.0400001f;
    }
}
