#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"

/* Related ledge-probe flow: OpenRAC/rac1-decomp hero_idle_and_animation.c,
 * check_ledge_grab (GPL-3.0); this version uses oriented vector helpers. */
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern float FastCos(float);
extern float fast_arc_tan(float, float);
extern float cam_get_view_space_height(void *);
extern void cam_set_view_space_height(void *, void *, float);
extern float cam_get_view_space_angle(void *);
extern int CollLine(void *, void *, int, void *, int);
extern int GetCollHitMaterial(void);
extern char *moby_get_private_value_0(void *);
extern char *moby_get_private_value_2(void *);
extern int coll_test_point(void *, int, void *, float);
extern CollisionHit g_collision_result;
/* Checks whether the hero can grab a ledge in front of it. Returns 1 and fills in the grab position if it can. */
int hero_find_ledge_grab(void *position, void *unused, char *out)
{
    float probe_base[4], upper_point[4], lower_point[4], step_offset[4], scratch_offset[4], to_ledge[4], ledge_point[4], above_ledge[4], behind_ledge[4], probe_start[4], edge_step[4], probe_end[4], edge_normal[4], sweep_end_a[4], sweep_end_b[4], near_offset[4], far_offset[4], down_offset[4], sweep_point[4], back_offset[4];
    char *moby_data, *moby_info;
    void *object;
    int can_grab, found, i, kind, grabbable;
    int edge, j;
    float height;
    float step, max;
    float down, fwd, up, top, drop, rise, back, sweep_distance, length;
    if (out) *(int *)((u8 *)out + 0x28)=0;
    if (g_hero.ledge_probe_cooldown) return 0;
    can_grab=0;
    if (g_hero.vehicle_mode==HERO_AS_RATCHET) {
        if ((g_hero.state.control_mode==HERO_MODE_JUMP && (g_hero.past_jump_apex || cam_get_view_space_height(g_hero.motion.velocity)<0.05833333730697632f)) || g_hero.state.control_mode==HERO_MODE_FALL || g_hero.state.current==HERO_STATE_PACK_GLIDE || g_hero.state.current==HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW || g_hero.state.current==HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW) can_grab=1;
        if (g_hero.state.current==HERO_STATE_DOUBLE_JUMP && g_hero.anim_frame<37.0f) can_grab=0;
    }
    if (g_hero.vehicle_mode==HERO_AS_CLANK) {
        if ((g_hero.state.control_mode==HERO_MODE_JUMP && g_hero.past_jump_apex) || g_hero.state.control_mode==HERO_MODE_FALL || g_hero.state.current==HERO_STATE_CLANK_GLIDE || g_hero.state.current==HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90 || g_hero.state.current==HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_MINUS_90) can_grab=1;
    }
    if (out != g_hero.ledge_pull_pos) can_grab=1;
    if (!can_grab) return 0;
    down=-0.7f; fwd=0.3f; up=1.5f; top=1.15f; drop=-1.43f; rise=1.8f; back=0.5f;
    found=0;
    if (g_hero.vehicle_mode==HERO_AS_CLANK) { down=-0.4f; fwd=0.25f; up=0.725f; top=0.7f; drop=-0.71f; rise=0.7f; back=0.32f; }
    qcopy(probe_base,position);
    vec_scale_to_length(scratch_offset,&g_hero,g_hero.capsule_radius);
    FastVecAdd(probe_base,probe_base,scratch_offset);
    vec_scale_to_length(scratch_offset,&g_hero.rot_matrix[8],up+0.15f);
    FastVecAdd(upper_point,probe_base,scratch_offset);
    vec_scale_to_length(scratch_offset,&g_hero.rot_matrix[8],-top);
    FastVecAdd(lower_point,probe_base,scratch_offset);
    vec_scale_to_length(step_offset,&g_hero,fwd*0.25f);
    for(i=0; i<4; i++) {
        FastVecAdd(upper_point,upper_point,step_offset);
        FastVecAdd(lower_point,lower_point,step_offset);
        if(CollLine(upper_point,lower_point,4,g_hero.moby,0)) {
            kind=GetCollHitMaterial();
            if(kind!=9 && kind!=12 && kind!=0 && cam_get_view_space_angle(g_collision_result.normal.f)<0.349065899848938f) found=1;
        }
        if(found) break;
    }
    object=0;
    if (found) {
        if((void *)g_collision_result.moby) {
            grabbable=0;
            moby_data=moby_get_private_value_0((void *)g_collision_result.moby);
            moby_info=moby_get_private_value_2((void *)g_collision_result.moby);
            if(moby_data && (*(unsigned short *)(moby_data+0x1e)&1)) grabbable=1;
            else if(moby_info) grabbable=*(int *)((u8 *)moby_info + 0x3c)&1;
            if(!grabbable) return 0;
            object=(void *)g_collision_result.moby;
        }
        if(out) *(void **)(out+0x38)=(void *)g_collision_result.moby;
        qcopy(ledge_point,g_collision_result.point.f);
        FastVecSub(to_ledge,ledge_point,position);
        if(up<cam_get_view_space_height(to_ledge)) return 0;
        vec_scale_to_length(above_ledge,&g_hero.rot_matrix[8],0.005f);
        FastVecAdd(above_ledge,above_ledge,ledge_point);
        vec_scale_to_length(behind_ledge,&g_hero,-1.0f);
        FastVecAdd(behind_ledge,behind_ledge,above_ledge);
        if(CollLine(behind_ledge,above_ledge,2,g_hero.moby,0)) {
            if(!(void *)g_collision_result.moby || (void *)g_collision_result.moby!=object) return 0;
        }
        if(out) {
            vec_scale_to_length(probe_start,&g_hero.rot_matrix[8],0.6f);
            FastVecAdd(probe_start,probe_start,ledge_point);
            if(coll_test_point(probe_start,4,g_hero.moby,0.45f)) *(int *)((u8 *)out + 0x34)|=1;
            else *(int *)((u8 *)out + 0x34)&=~1;
        }
        height=cam_get_view_space_height(to_ledge);
        if(height+g_hero.ground_distance<rise || height<0.5f) return 0;
        *(VecQuad *)probe_end=0; *(float *)((u8 *)probe_end + 0)=1.0f; *(float *)((u8 *)probe_end + 8)=down;
        matrix_mul_vec3(probe_end,probe_end,&g_hero);
        edge=0;
        FastVecAdd(probe_end,probe_end,ledge_point);
        FastVecSub(probe_start,position,probe_end);
        cam_set_view_space_height(probe_start,probe_start,0.0f);
        FastVecAdd(probe_start,probe_start,probe_end);
        vec_scale_to_length(edge_step,&g_hero.rot_matrix[8],-down*0.2f);
        for(j=0;j<5;j++) {
            if(CollLine(probe_start,probe_end,2,0,0)) {
                vec_scale_to_length(edge_normal,g_collision_result.normal.f,1.0f);
                edge=1;
                cam_set_view_space_height(edge_normal,edge_normal,0.0f);
                break;
            }
            FastVecAdd(probe_start,probe_start,edge_step);
            FastVecAdd(probe_end,probe_end,edge_step);
        }
        if(!edge) return 0;
        length=FastVecDot(&g_hero,edge_normal);
        if(!(length<FastCos(1.134464144706726f))) return 0;
        step=0.03f;
        max=2.4f;
        qcopy(sweep_point,ledge_point);
        vec_scale_to_length(down_offset,g_hero.gravity_dir,-0.05f);
        vec_scale_to_length(far_offset,edge_normal,step);
        FastVecAdd(near_offset,far_offset,down_offset);
        FastVecSub(far_offset,far_offset,down_offset);
        FastVecAdd(sweep_end_a,sweep_point,far_offset);
        FastVecAdd(sweep_end_b,sweep_point,near_offset);
        for(sweep_distance=0.0f;sweep_distance<max;sweep_distance+=step) {
            if(!CollLine(sweep_end_b,sweep_end_a,4,g_hero.moby,0)) {
                if(out) {
                    qcopy(out+0x10,sweep_point);
                    vec_scale_to_length(back_offset,edge_normal,back);
                    vec_scale_to_length(out,g_hero.gravity_dir,-drop);
                    FastVecAdd(out,back_offset,out);
                    FastVecAdd(out,out+0x10,out);
                    *(float *)((u8 *)out + 0x24)=fast_arc_tan(*(float *)((u8 *)edge_normal + 0),*(float *)((u8 *)edge_normal + 4));
                    *(int *)((u8 *)out + 0x28)=1;
                }
                return 1;
            }
            qcopy(sweep_point,g_collision_result.point.f);
            FastVecAdd(sweep_end_b,sweep_point,near_offset);
            FastVecAdd(sweep_end_a,sweep_point,far_offset);
        }
    }
    return 0;
}
