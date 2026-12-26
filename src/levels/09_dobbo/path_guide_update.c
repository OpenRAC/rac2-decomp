#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DobboPathGuideVars {
    /* 0x00 */ u8 pad_00[0x250];
    /* 0x250 */ f32 unk_250[4];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ f32 unk_264;
    /* 0x268 */ f32 unk_268;
    /* 0x26C */ void *path;
    /* 0x270 */ u8 pad_270[0x4];
    /* 0x274 */ s32 unk_274;
    /* 0x278 */ f32 radius;
    /* 0x27C */ f32 red;
    /* 0x280 */ f32 green;
    /* 0x284 */ f32 blue;
    /* 0x288 */ f32 unk_288;
    /* 0x28C */ u8 pad_28C[0x4];
    /* 0x290 */ s32 timer_290;
    /* 0x294 */ s32 timer_294;
    /* 0x298 */ s32 timer_298;
    /* 0x29C */ f32 unk_29C;
} DobboPathGuideVars;

typedef int Quad_Dobbo __attribute__((mode(TI)));
typedef struct DobboAnimation {
    char pad[0x43];
    unsigned char animation;
} DobboAnimation;
extern float math_random_float_range(float, float);
extern void moby_set_state(char *, int, int);
extern int fast_dec_word_timer(void *);
extern void part_spawn_death_sparks(char *);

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
extern void anim_start_blended(void *, int, int, int);
extern void path_sample_position(void *, int, void *, void *, int, float);
extern void vec_build_spherical_offset(void *, float, float, float);
extern void FastVecAdd(void *, void *, void *);
extern void gfx_free_point_light(int);
extern void DeleteMoby(void *);
/* Per-frame update of a guide creature (moby class 3610): it rides along a path once the hero gets on a glider, looks at the hero and watches where he aims. */
void path_guide_update(Moby *obj)
{
    DobboPathGuideVars *vars = obj->pvars;
    char *glider;
    float distance, angle, inverse;
    Quad_Dobbo target;
    switch (obj->state) {
    case 0: {
        DobboPath *path;
        path = g_path_l09_table[vars->unk_260];
        vars->unk_268=0;
        vars->path=path;
        distance = fast_vec_dist(path->points[0],path->points[1]);
        inverse = 1.0f / distance;
        vars->unk_29C=(inverse*0.0166666675f)*vars->unk_264;
        vars->unk_274=part_l00_alloc_effect_slot_2(obj->position,vars->radius,vars->unk_288,vars->red,vars->green,vars->blue);
        moby_set_state(obj,2,-1);
        break;
    }
    case 2:
        if (g_hero.state.current==HERO_STATE_RIDE) {
            glider=g_hero.ship_moby;
            if(glider && *(short *)(glider+0xaa)==MOBY_CLASS_GLIDER && *(unsigned char *)(glider + 0x20)!=0xfe && *(unsigned char *)(glider + 0x20)!=0xfd) {
                obj->update_dist=0xff; obj->draw_dist=0x3ff; vars->unk_268=0;
                if(((DobboAnimation *)obj)->animation!=4) anim_start_blended(obj,4,0,10);
                moby_set_state(obj,1,-1);
            }
        }
    case 3:
        if(((DobboAnimation *)obj)->animation==0 && fast_dec_word_timer(&vars->timer_298)) {
                vars->timer_298=FloatToInt(math_random_float_range(1200.0f,2400.0f));
                { int state=(func_001163B0()&1)+1;
                  if(((DobboAnimation *)obj)->animation!=state) anim_start_blended(obj,state,0,10); }
        } else if(obj->anim_flags&MOBY_ANIM_ENDED) {
            if(((DobboAnimation *)obj)->animation!=0) anim_start_blended(obj,0,0,10);
        }
        angle=fast_arc_tan(g_hero.motion.pos[0]-obj->position[0],g_hero.motion.pos[1]-obj->position[1]);
        obj->rot[2]=FastAddRotations(obj->rot[2],fast_subtract_rotations(angle,obj->rot[2])*0.01f);
        break;
    case 1: {
        DobboPath *path;
        DobboPathEffect *effect;
        if(((DobboAnimation *)obj)->animation==4 && fast_dec_word_timer(&vars->timer_298)) {
                vars->timer_298=FloatToInt(math_random_float_range(1200.0f,2400.0f));
                if(((DobboAnimation *)obj)->animation!=2) anim_start_blended(obj,2,0,10);
        } else if(obj->anim_flags&MOBY_ANIM_ENDED) {
            if(((DobboAnimation *)obj)->animation!=4) anim_start_blended(obj,4,0,10);
        }
        path=vars->path;
        path_sample_position(path,1,obj->position,obj->rot,0,vars->unk_268);
        distance=fast_vec_dist(obj->position,g_hero.motion.pos);
        if(distance<10.0f) vars->unk_29C*=1.01f;
        else if(distance>30.0f) vars->unk_29C*=0.99f;
        else {
            path=vars->path;
            distance = fast_vec_dist(path->points[0],path->points[1]);
            inverse = 1.0f / distance;
            vars->unk_29C+=((inverse*0.0166666675f)*vars->unk_264-vars->unk_29C)*0.05f;
        }
        vars->unk_268+=vars->unk_29C;
        effect=&g_sound_effect_table[vars->unk_274];
        qcopy(effect->position,obj->position);
        effect->position[3]=vars->radius;
        effect->dimensions[0]=vars->red;
        effect->dimensions[1]=vars->green;
        effect->dimensions[2]=vars->blue;
        effect->flags=0;
        if(FloatToInt(vars->unk_268)+2>=(((DobboPath *)vars->path))->count) obj->unk_BC=1;
        break;
    }
    }
    if(((DobboAnimation *)obj)->animation==0) {
        if(vec_distance_xy(obj->position,g_hero.motion.pos)<8.0f &&
           FastDiffRots(obj->rot[2],fast_arc_tan(g_hero.motion.body_center[0]-obj->position[0],g_hero.motion.body_center[1]-obj->position[1]))<1.5707965f) {
            if(FastVecLength(g_hero.motion.displacement)>0.01f) vars->timer_290=120;
            else fast_dec_word_timer(&vars->timer_290);
        } else if(vars->timer_290) { vars->timer_290=0; qcopy(vars->unk_250,g_hero.motion.body_center); }
        if(fast_dec_word_timer(&vars->timer_294)) {
            vars->timer_294=FloatToInt(math_random_float_range(180.0f,300.0f));
            angle=FastAddRotations(obj->rot[2],math_random_float_range(-90.0f,90.0f)*0.017453294f);
            distance=math_random_float_range(0.0f,30.0f)*0.017453294f;
            vec_build_spherical_offset(vars->unk_250,6.0f,angle,distance);
            FastVecAdd(vars->unk_250,vars->unk_250,obj->position);
        }
        if (vars->timer_290)
            qcopy(&target,g_hero.motion.body_center);
        else
            qcopy(&target,vars->unk_250);
    }
    if(obj->unk_BC) { gfx_free_point_light(vars->unk_274); DeleteMoby(obj); }
    else part_spawn_death_sparks(obj);
}
