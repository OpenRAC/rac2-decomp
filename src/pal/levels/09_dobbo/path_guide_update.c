#include "names.h"
/* func_PAL_L09_0040E300, the PAL copy of func_L09_00409308: the same C, where rename func_002A7470 becomes func_PAL_002A7E68; rename func_L09_004091C8 becomes func_PAL_L09_0040E1C0; wrap func_002A7878(1200.0f,2400.0f) (({e}) * 5.0f + 2.0f) * ; wrap func_002A7878(1200.0f,2400.0f) (({e}) * 5.0f + 2.0f) * ; wrap func_002A7878(180.0f,300.0f) (({e}) * 5.0f + 2.0f) * 0.. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern float math_random_float_range(float, float);
extern void moby_set_state(char *, int, int);
extern int fast_dec_word_timer(void *);
extern void part_spawn_death_sparks_pal(char *);

typedef struct DobboPath {
    int count;
    char pad[12];
    float points[0][4];
} DobboPath;
extern DobboPath *g_path_l09_table[];
typedef struct DobboPathEffect {
    float dimensions[3];
    int flags;
    float position[4];
} DobboPathEffect;
extern DobboPathEffect g_sound_effect_table[];
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern float FastAddRotations(float, float);
extern float FastDiffRots(float, float);
extern float FastVecLength(void *);
extern int FloatToInt(float);
extern int func_001163B0(void);
extern int part_l00_alloc_effect_slot_2(void *, float, float, float, float, float);
extern void anim_start_blended_pal(void *, int, int, int);
extern void path_sample_position(void *, int, void *, void *, int, float);
extern void vec_build_spherical_offset(void *, float, float, float);
extern void FastVecAdd(void *, void *, void *);
extern void gfx_free_point_light(int);
extern void DeleteMoby(void *);
/* Per-frame update of a guide creature (moby class 3610): it rides along a path once the hero gets on a glider, looks at the hero and watches where he aims (PAL: 50 Hz timings). */
void path_guide_update_pal(Moby *obj)
{
    char *vars = obj->pvars;
    char *hero_target;
    float distance, angle, inverse;
    VecQuad target;
    switch (obj->state) {
    case 0: {
        DobboPath *path;
        path = g_path_l09_table[*(int *)(vars + 0x260)];
        *(int *)(vars + 0x268)=0;
        *(DobboPath **)(vars+0x26c)=path;
        distance = fast_vec_dist(path->points[0],path->points[1]);
        inverse = 1.0f / distance;
        *(float *)(vars + 0x29c)=(inverse*0.020000001f)**(float *)(vars + 0x264);
        *(int *)(vars + 0x274)=part_l00_alloc_effect_slot_2(obj->position,*(float *)(vars + 0x278),*(float *)(vars + 0x288),*(float *)(vars + 0x27c),*(float *)(vars + 0x280),*(float *)(vars + 0x284));
        moby_set_state(obj,2,-1);
        break;
    }
    case 2:
        if (g_hero.state.current==HERO_STATE_RIDE) {
            hero_target=g_hero.ship_moby;
            if(hero_target && *(short *)(hero_target+0xaa)==MOBY_CLASS_GLIDER && *(unsigned char *)(hero_target + 0x20)!=0xfe && *(unsigned char *)(hero_target + 0x20)!=0xfd) {
                obj->update_dist=0xff; obj->draw_dist=0x3ff; *(int *)(vars + 0x268)=0;
                if(obj->next_seq!=4) anim_start_blended_pal(obj,4,0,10);
                moby_set_state(obj,1,-1);
            }
        }
    case 3:
        if(obj->next_seq==0 && fast_dec_word_timer(vars+0x298)) {
                *(int *)(vars + 0x298)=FloatToInt(((math_random_float_range(1200.0f,2400.0f)) * 5.0f + 2.0f) * 0.16666667f);
                { int state=(func_001163B0()&1)+1;
                  if(obj->next_seq!=state) anim_start_blended_pal(obj,state,0,8); }
        } else if(obj->anim_flags&2) {
            if(obj->next_seq!=0) anim_start_blended_pal(obj,0,0,8);
        }
        angle=fast_arc_tan(g_hero.motion.pos[0]-obj->position[0],g_hero.motion.pos[1]-obj->position[1]);
        obj->rot[2]=FastAddRotations(obj->rot[2],fast_subtract_rotations(angle,obj->rot[2])*0.01f);
        break;
    case 1: {
        DobboPath *path;
        DobboPathEffect *effect;
        if(obj->next_seq==4 && fast_dec_word_timer(vars+0x298)) {
                *(int *)(vars + 0x298)=FloatToInt(((math_random_float_range(1200.0f,2400.0f)) * 5.0f + 2.0f) * 0.16666667f);
                if(obj->next_seq!=2) anim_start_blended_pal(obj,2,0,8);
        } else if(obj->anim_flags&2) {
            if(obj->next_seq!=4) anim_start_blended_pal(obj,4,0,10);
        }
        path=*(DobboPath **)(vars+0x26c);
        path_sample_position(path,1,obj->position,obj->rot,0,*(float *)(vars + 0x268));
        distance=fast_vec_dist(obj->position,(&g_hero.motion));
        if(distance<10.0f) *(float *)(vars + 0x29c)*=1.01f;
        else if(distance>30.0f) *(float *)(vars + 0x29c)*=0.99f;
        else {
            path=*(DobboPath **)(vars+0x26c);
            distance = fast_vec_dist(path->points[0],path->points[1]);
            inverse = 1.0f / distance;
            *(float *)(vars + 0x29c)+=((inverse*0.020000001f)**(float *)(vars + 0x264)-*(float *)(vars + 0x29c))*0.05f;
        }
        *(float *)(vars + 0x268)+=*(float *)(vars + 0x29c);
        effect=&g_sound_effect_table[*(int *)(vars + 0x274)];
        qcopy(effect->position,obj->position);
        effect->position[3]=*(float *)(vars + 0x278);
        effect->dimensions[0]=*(float *)(vars + 0x27c);
        effect->dimensions[1]=*(float *)(vars + 0x280);
        effect->dimensions[2]=*(float *)(vars + 0x284);
        effect->flags=0;
        if(FloatToInt(*(float *)(vars + 0x268))+2>=(*(DobboPath **)(vars+0x26c))->count) obj->unk_BC=1;
        break;
    }
    }
    if(obj->next_seq==0) {
        if(vec_distance_xy(obj->position,(&g_hero.motion))<8.0f &&
           FastDiffRots(obj->rot[2],fast_arc_tan(g_hero.motion.body_center[0]-obj->position[0],g_hero.motion.body_center[1]-obj->position[1]))<1.5707965f) {
            if(FastVecLength((g_hero.motion.displacement))>0.01f) *(int *)(vars + 0x290)=100;
            else fast_dec_word_timer(vars+0x290);
        } else if(*(int *)(vars + 0x290)) { *(int *)(vars + 0x290)=0; qcopy(vars+0x250,(g_hero.motion.body_center)); }
        if(fast_dec_word_timer(vars+0x294)) {
            *(int *)(vars + 0x294)=FloatToInt(((math_random_float_range(180.0f,300.0f)) * 5.0f + 2.0f) * 0.16666667f);
            angle=FastAddRotations(obj->rot[2],math_random_float_range(-90.0f,90.0f)*0.017453294f);
            distance=math_random_float_range(0.0f,30.0f)*0.017453294f;
            vec_build_spherical_offset(vars+0x250,6.0f,angle,distance);
            FastVecAdd(vars+0x250,vars+0x250,obj->position);
        }
        if (*(int *)(vars + 0x290))
            qcopy(&target,(g_hero.motion.body_center));
        else
            qcopy(&target,vars+0x250);
    }
    if(obj->unk_BC) { gfx_free_point_light(*(int *)(vars + 0x274)); DeleteMoby(obj); }
    else part_spawn_death_sparks_pal(obj);
}
