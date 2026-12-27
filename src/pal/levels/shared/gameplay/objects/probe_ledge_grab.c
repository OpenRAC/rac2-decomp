/* ProbeLedgeGrab_pal, the PAL copy of ProbeLedgeGrab: the same C, where 0.058333337f
   becomes 0.07000001f. */
#include "common.h"
#include "enums/hero_state.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "pal_units.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/gameplay.h"

extern CollisionHit g_collision_hit_l01;

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 pad_2C[0x8];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ void *unk_38;
} ProbeLedgeGrabOut;

/* The ledge probe of hero_find_ledge_grab without its vehicle == 1 branch. */
int ProbeLedgeGrab_pal(void *position, void *unused, ProbeLedgeGrabOut *out)
{
    float probe_base[4], probe_top[4], probe_bottom[4], probe_step[4], offset[4], to_hit[4], top_point[4], above_top[4], behind_point[4], probe_point[4], ray_rise[4], wall_ray_end[4], wall_normal[4], edge_ray_end[4], edge_ray_start[4], start_offset[4], end_offset[4], half_gap[4], edge_point[4], hang_offset[4];
    MobyRide *collision_info;
    TargetInfo *model_info;
    void *grab_moby;
    int can_grab, found, i, material, grabbable;
    int found_wall, j;
    float height;
    float step, max;
    float down, top, hang_drop, travelled, length;
    Hero *hero;
    if (out) out->unk_28=0;
    if (g_hero.ledge_probe_cooldown) return 0;
    can_grab=0;
    if (g_hero.vehicle_mode==0) {
        if ((g_hero.state.control_mode==HERO_MODE_JUMP && (g_hero.past_jump_apex || cam_get_view_space_height(g_hero.motion.velocity)<PAL_SPEED(PER_SEC(3.5f)))) || g_hero.state.control_mode==HERO_MODE_FALL || g_hero.state.current==8 || g_hero.state.current==25 || g_hero.state.current==26) can_grab=1;
        if (g_hero.state.current==14 && g_hero.anim_frame<37.0f) can_grab=0;
    }
    if (out != (char *)g_hero.ledge_pull_pos) can_grab=1;
    if (!can_grab) return 0;
    hero=&g_hero;
    down=-0.7f; top=1.15f; hang_drop=-1.43f;
    found=0;
    qcopy(probe_base,position);
    vec_scale_to_length(offset,hero,hero->capsule_radius);
    FastVecAdd(probe_base,probe_base,offset);
    vec_scale_to_length(offset,&g_hero.rot_matrix[8],1.65f);
    FastVecAdd(probe_top,probe_base,offset);
    vec_scale_to_length(offset,&g_hero.rot_matrix[8],-top);
    FastVecAdd(probe_bottom,probe_base,offset);
    vec_scale_to_length(probe_step,hero,0.075f);
    for(i=0; i<4; i++) {
        FastVecAdd(probe_top,probe_top,probe_step);
        FastVecAdd(probe_bottom,probe_bottom,probe_step);
        if(CollLine(probe_top,probe_bottom,4,g_hero.moby,0)) {
            material=GetCollHitMaterial();
            if(material!=9 && material!=12 && material!=0 && cam_get_view_space_angle(g_collision_hit_l01.normal.f)<DEG(20)) found=1;
        }
        if(found) break;
    }
    grab_moby=0;
    if (found) {
        if(g_collision_hit_l01.moby) {
            grabbable=0;
            model_info=moby_get_target_info(g_collision_hit_l01.moby);
            collision_info=moby_get_ride(g_collision_hit_l01.moby);
            if(model_info && (model_info->flags&1)) grabbable=1;
            else if(collision_info) grabbable=collision_info->flags&1;
            if(!grabbable) return 0;
            grab_moby=g_collision_hit_l01.moby;
        }
        if(out) out->unk_38=g_collision_hit_l01.moby;
        qcopy(top_point,g_collision_hit_l01.point.f);
        FastVecSub(to_hit,top_point,position);
        if(1.5f<cam_get_view_space_height(to_hit)) return 0;
        vec_scale_to_length(above_top,&g_hero.rot_matrix[8],0.005f);
        FastVecAdd(above_top,above_top,top_point);
        vec_scale_to_length(behind_point,&g_hero,-1.0f);
        FastVecAdd(behind_point,behind_point,above_top);
        if(CollLine(behind_point,above_top,2,g_hero.moby,0)) {
            if(!g_collision_hit_l01.moby || g_collision_hit_l01.moby!=grab_moby) return 0;
        }
        if(out) {
            vec_scale_to_length(probe_point,&g_hero.rot_matrix[8],0.6f);
            FastVecAdd(probe_point,probe_point,top_point);
            if(coll_test_point(probe_point,4,g_hero.moby,0.45f)) out->unk_34|=1;
            else out->unk_34&=~1;
        }
        height=cam_get_view_space_height(to_hit);
        if(height+g_hero.ground_distance<1.8f || height<0.5f) return 0;
        *(VecQuad *)wall_ray_end=0; *(float *)(wall_ray_end)=1.0f; *(float *)((u8 *)wall_ray_end + 8)=down;
        matrix_mul_vec3(wall_ray_end,wall_ray_end,&g_hero);
        found_wall=0;
        FastVecAdd(wall_ray_end,wall_ray_end,top_point);
        FastVecSub(probe_point,position,wall_ray_end);
        cam_set_view_space_height(probe_point,probe_point,0.0f);
        FastVecAdd(probe_point,probe_point,wall_ray_end);
        vec_scale_to_length(ray_rise,&g_hero.rot_matrix[8],-down*0.2f);
        for(j=0;j<5;j++) {
            if(CollLine(probe_point,wall_ray_end,2,0,0)) {
                vec_scale_to_length(wall_normal,g_collision_hit_l01.normal.f,1.0f);
                found_wall=1;
                cam_set_view_space_height(wall_normal,wall_normal,0.0f);
                break;
            }
            FastVecAdd(probe_point,probe_point,ray_rise);
            FastVecAdd(wall_ray_end,wall_ray_end,ray_rise);
        }
        if(!found_wall) return 0;
        length=FastVecDot((char *)&g_hero,wall_normal);
        if(!(length<FastCos(DEG(65)))) return 0;
        step=0.03f;
        max=2.4f;
        qcopy(edge_point,top_point);
        vec_scale_to_length(half_gap,(char *)&g_hero+0x2c0,-0.05f);
        vec_scale_to_length(end_offset,wall_normal,step);
        FastVecAdd(start_offset,end_offset,half_gap);
        FastVecSub(end_offset,end_offset,half_gap);
        FastVecAdd(edge_ray_end,edge_point,end_offset);
        FastVecAdd(edge_ray_start,edge_point,start_offset);
        for(travelled=0.0f;travelled<max;travelled+=step) {
            if(!CollLine(edge_ray_start,edge_ray_end,4,g_hero.moby,0)) {
                if(out) {
                    qcopy((u8 *)out+0x10,edge_point);
                    vec_scale_to_length(hang_offset,wall_normal,0.5f);
                    vec_scale_to_length(out,(char *)&g_hero+0x2c0,-hang_drop);
                    FastVecAdd(out,hang_offset,out);
                    FastVecAdd(out,(u8 *)out+0x10,out);
                    out->unk_24=fast_arc_tan(*(float *)(wall_normal),*(float *)((u8 *)wall_normal + 4));
                    out->unk_28=1;
                }
                return 1;
            }
            qcopy(edge_point,g_collision_hit_l01.point.f);
            FastVecAdd(edge_ray_start,edge_point,start_offset);
            FastVecAdd(edge_ray_end,edge_point,end_offset);
        }
    }
    return 0;
}
