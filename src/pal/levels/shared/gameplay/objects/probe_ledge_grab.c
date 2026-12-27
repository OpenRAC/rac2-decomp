/* ProbeLedgeGrab_pal, the PAL copy of ProbeLedgeGrab: the same C, where 0.058333337f
   becomes 0.07000001f. */
#include "common.h"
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
/* The ledge probe of hero_find_ledge_grab without its vehicle == 1 branch. */
int ProbeLedgeGrab_pal(void *position, void *unused, char *out)
{
    float v0[4], v1[4], v2[4], v3[4], v4[4], v5[4], v6[4], v7[4], v8[4], v9[4], v10[4], v11[4], v12[4], v13[4], v14[4], v15[4], v16[4], v17[4], v18[4], v19[4];
    TargetInfo *a;
    MobyRide *b;
    void *object;
    int go, found, i, kind, ok;
    int edge, j;
    float height;
    float step, max;
    float down, top, drop, d, length;
    Hero *hero;
    if (out) *(int *)((u8 *)out + 0x28)=0;
    if (g_hero.ledge_probe_cooldown) return 0;
    go=0;
    if (g_hero.vehicle_mode==0) {
        if ((g_hero.state.control_mode==4 && (g_hero.past_jump_apex || cam_get_view_space_height((char *)&g_hero+0xf0)<PAL_SPEED(PER_SEC(3.5f)))) || g_hero.state.control_mode==2 || g_hero.state.current==8 || g_hero.state.current==25 || g_hero.state.current==26) go=1;
        if (g_hero.state.current==14 && g_hero.anim_frame<37.0f) go=0;
    }
    if (out != (char *)&g_hero+0x550) go=1;
    if (!go) return 0;
    hero=&g_hero;
    down=-0.7f; top=1.15f; drop=-1.43f;
    found=0;
    qcopy(v0,position);
    vec_scale_to_length(v4,hero,hero->capsule_radius);
    FastVecAdd(v0,v0,v4);
    vec_scale_to_length(v4,(char *)&g_hero+0x20,1.65f);
    FastVecAdd(v1,v0,v4);
    vec_scale_to_length(v4,(char *)&g_hero+0x20,-top);
    FastVecAdd(v2,v0,v4);
    vec_scale_to_length(v3,hero,0.075f);
    for(i=0; i<4; i++) {
        FastVecAdd(v1,v1,v3);
        FastVecAdd(v2,v2,v3);
        if(CollLine(v1,v2,4,g_hero.moby,0)) {
            kind=GetCollHitMaterial();
            if(kind!=9 && kind!=12 && kind!=0 && cam_get_view_space_angle(g_collision_hit_l01.normal.f)<DEG(20)) found=1;
        }
        if(found) break;
    }
    object=0;
    if (found) {
        if(g_collision_hit_l01.moby) {
            ok=0;
            a=moby_get_target_info((void *)g_collision_hit_l01.moby);
            b=moby_get_ride((void *)g_collision_hit_l01.moby);
            if(a && ((unsigned short)a->unk_1E&1)) ok=1;
            else if(b) ok=b->flags&1;
            if(!ok) return 0;
            object=(void *)g_collision_hit_l01.moby;
        }
        if(out) *(void **)(out+0x38)=(void *)g_collision_hit_l01.moby;
        qcopy(v6,g_collision_hit_l01.point.f);
        FastVecSub(v5,v6,position);
        if(1.5f<cam_get_view_space_height(v5)) return 0;
        vec_scale_to_length(v7,(char *)&g_hero+0x20,0.005f);
        FastVecAdd(v7,v7,v6);
        vec_scale_to_length(v8,&g_hero,-1.0f);
        FastVecAdd(v8,v8,v7);
        if(CollLine(v8,v7,2,g_hero.moby,0)) {
            if(!(void *)g_collision_hit_l01.moby || (void *)g_collision_hit_l01.moby!=object) return 0;
        }
        if(out) {
            vec_scale_to_length(v9,(char *)&g_hero+0x20,0.6f);
            FastVecAdd(v9,v9,v6);
            if(coll_test_point(v9,4,g_hero.moby,0.45f)) *(int *)((u8 *)out + 0x34)|=1;
            else *(int *)((u8 *)out + 0x34)&=~1;
        }
        height=cam_get_view_space_height(v5);
        if(height+g_hero.ground_distance<1.8f || height<0.5f) return 0;
        *(VecQuad *)v11=0; *(float *)(v11)=1.0f; *(float *)((u8 *)v11 + 8)=down;
        matrix_mul_vec3(v11,v11,&g_hero);
        edge=0;
        FastVecAdd(v11,v11,v6);
        FastVecSub(v9,position,v11);
        cam_set_view_space_height(v9,v9,0.0f);
        FastVecAdd(v9,v9,v11);
        vec_scale_to_length(v10,(char *)&g_hero+0x20,-down*0.2f);
        for(j=0;j<5;j++) {
            if(CollLine(v9,v11,2,0,0)) {
                vec_scale_to_length(v12,g_collision_hit_l01.normal.f,1.0f);
                edge=1;
                cam_set_view_space_height(v12,v12,0.0f);
                break;
            }
            FastVecAdd(v9,v9,v10);
            FastVecAdd(v11,v11,v10);
        }
        if(!edge) return 0;
        length=FastVecDot((char *)&g_hero,v12);
        if(!(length<FastCos(DEG(65)))) return 0;
        step=0.03f;
        max=2.4f;
        qcopy(v18,v6);
        vec_scale_to_length(v17,(char *)&g_hero+0x2c0,-0.05f);
        vec_scale_to_length(v16,v12,step);
        FastVecAdd(v15,v16,v17);
        FastVecSub(v16,v16,v17);
        FastVecAdd(v13,v18,v16);
        FastVecAdd(v14,v18,v15);
        for(d=0.0f;d<max;d+=step) {
            if(!CollLine(v14,v13,4,g_hero.moby,0)) {
                if(out) {
                    qcopy(out+0x10,v18);
                    vec_scale_to_length(v19,v12,0.5f);
                    vec_scale_to_length(out,(char *)&g_hero+0x2c0,-drop);
                    FastVecAdd(out,v19,out);
                    FastVecAdd(out,out+0x10,out);
                    *(float *)((u8 *)out + 0x24)=fast_arc_tan(*(float *)(v12),*(float *)((u8 *)v12 + 4));
                    *(int *)((u8 *)out + 0x28)=1;
                }
                return 1;
            }
            qcopy(v18,g_collision_hit_l01.point.f);
            FastVecAdd(v14,v18,v15);
            FastVecAdd(v13,v18,v16);
        }
    }
    return 0;
}
