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
int hero_find_ledge_grab_pal(void *position, void *unused, char *out)
{
    float v0[4], v1[4], v2[4], v3[4], v4[4], v5[4], v6[4], v7[4], v8[4], v9[4], v10[4], v11[4], v12[4], v13[4], v14[4], v15[4], v16[4], v17[4], v18[4], v19[4];
    char *a, *b;
    void *object;
    int go, found, i, kind, ok;
    int edge, j;
    float height;
    float step, max;
    float down, fwd, up, top, drop, rise, back, d, length;
    if (out) *(int *)((u8 *)out + 0x28)=0;
    if (g_hero.ledge_probe_cooldown) return 0;
    go=0;
    if (g_hero.vehicle_mode==HERO_AS_RATCHET) {
        if ((g_hero.state.control_mode==HERO_MODE_JUMP && (g_hero.past_jump_apex || cam_get_view_space_height(g_hero.motion.velocity)<0.0700000077f)) || g_hero.state.control_mode==HERO_MODE_FALL || g_hero.state.current==HERO_STATE_PACK_GLIDE || g_hero.state.current==HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW || g_hero.state.current==HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW) go=1;
        if (g_hero.state.current==HERO_STATE_DOUBLE_JUMP && g_hero.anim_frame<37.0f) go=0;
    }
    if (g_hero.vehicle_mode==HERO_AS_CLANK) {
        if ((g_hero.state.control_mode==HERO_MODE_JUMP && g_hero.past_jump_apex) || g_hero.state.control_mode==HERO_MODE_FALL || g_hero.state.current==HERO_STATE_CLANK_GLIDE || g_hero.state.current==HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90 || g_hero.state.current==HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_MINUS_90) go=1;
    }
    if (out != g_hero.ledge_pull_pos) go=1;
    if (!go) return 0;
    down=-0.7f; fwd=0.3f; up=1.5f; top=1.15f; drop=-1.43f; rise=1.8f; back=0.5f;
    found=0;
    if (g_hero.vehicle_mode==HERO_AS_CLANK) { down=-0.4f; fwd=0.25f; up=0.725f; top=0.7f; drop=-0.71f; rise=0.7f; back=0.32f; }
    qcopy(v0,position);
    vec_scale_to_length(v4,&g_hero,g_hero.capsule_radius);
    FastVecAdd(v0,v0,v4);
    vec_scale_to_length(v4,&g_hero.rot_matrix[8],up+0.15f);
    FastVecAdd(v1,v0,v4);
    vec_scale_to_length(v4,&g_hero.rot_matrix[8],-top);
    FastVecAdd(v2,v0,v4);
    vec_scale_to_length(v3,&g_hero,fwd*0.25f);
    for(i=0; i<4; i++) {
        FastVecAdd(v1,v1,v3);
        FastVecAdd(v2,v2,v3);
        if(CollLine(v1,v2,4,g_hero.moby,0)) {
            kind=GetCollHitMaterial();
            if(kind!=9 && kind!=12 && kind!=0 && cam_get_view_space_angle(g_collision_result.normal.f)<0.349065899848938f) found=1;
        }
        if(found) break;
    }
    object=0;
    if (found) {
        if((void *)g_collision_result.moby) {
            ok=0;
            a=moby_get_private_value_0((void *)g_collision_result.moby);
            b=moby_get_private_value_2((void *)g_collision_result.moby);
            if(a && (*(unsigned short *)(a+0x1e)&1)) ok=1;
            else if(b) ok=*(int *)((u8 *)b + 0x3c)&1;
            if(!ok) return 0;
            object=(void *)g_collision_result.moby;
        }
        if(out) *(void **)(out+0x38)=(void *)g_collision_result.moby;
        qcopy(v6,g_collision_result.point.f);
        FastVecSub(v5,v6,position);
        if(up<cam_get_view_space_height(v5)) return 0;
        vec_scale_to_length(v7,&g_hero.rot_matrix[8],0.005f);
        FastVecAdd(v7,v7,v6);
        vec_scale_to_length(v8,&g_hero,-1.0f);
        FastVecAdd(v8,v8,v7);
        if(CollLine(v8,v7,2,g_hero.moby,0)) {
            if(!(void *)g_collision_result.moby || (void *)g_collision_result.moby!=object) return 0;
        }
        if(out) {
            vec_scale_to_length(v9,&g_hero.rot_matrix[8],0.6f);
            FastVecAdd(v9,v9,v6);
            if(coll_test_point(v9,4,g_hero.moby,0.45f)) *(int *)((u8 *)out + 0x34)|=1;
            else *(int *)((u8 *)out + 0x34)&=~1;
        }
        height=cam_get_view_space_height(v5);
        if(height+g_hero.ground_distance<rise || height<0.5f) return 0;
        *(VecQuad *)v11=0; *(float *)((u8 *)v11 + 0)=1.0f; *(float *)((u8 *)v11 + 8)=down;
        matrix_mul_vec3(v11,v11,&g_hero);
        edge=0;
        FastVecAdd(v11,v11,v6);
        FastVecSub(v9,position,v11);
        cam_set_view_space_height(v9,v9,0.0f);
        FastVecAdd(v9,v9,v11);
        vec_scale_to_length(v10,&g_hero.rot_matrix[8],-down*0.2f);
        for(j=0;j<5;j++) {
            if(CollLine(v9,v11,2,0,0)) {
                vec_scale_to_length(v12,g_collision_result.normal.f,1.0f);
                edge=1;
                cam_set_view_space_height(v12,v12,0.0f);
                break;
            }
            FastVecAdd(v9,v9,v10);
            FastVecAdd(v11,v11,v10);
        }
        if(!edge) return 0;
        length=FastVecDot(&g_hero,v12);
        if(!(length<FastCos(1.134464144706726f))) return 0;
        step=0.03f;
        max=2.4f;
        qcopy(v18,v6);
        vec_scale_to_length(v17,g_hero.gravity_dir,-0.05f);
        vec_scale_to_length(v16,v12,step);
        FastVecAdd(v15,v16,v17);
        FastVecSub(v16,v16,v17);
        FastVecAdd(v13,v18,v16);
        FastVecAdd(v14,v18,v15);
        for(d=0.0f;d<max;d+=step) {
            if(!CollLine(v14,v13,4,g_hero.moby,0)) {
                if(out) {
                    qcopy(out+0x10,v18);
                    vec_scale_to_length(v19,v12,back);
                    vec_scale_to_length(out,g_hero.gravity_dir,-drop);
                    FastVecAdd(out,v19,out);
                    FastVecAdd(out,out+0x10,out);
                    *(float *)((u8 *)out + 0x24)=fast_arc_tan(*(float *)((u8 *)v12 + 0),*(float *)((u8 *)v12 + 4));
                    *(int *)((u8 *)out + 0x28)=1;
                }
                return 1;
            }
            qcopy(v18,g_collision_result.point.f);
            FastVecAdd(v14,v18,v15);
            FastVecAdd(v13,v18,v16);
        }
    }
    return 0;
}
