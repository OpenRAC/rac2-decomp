#include "common.h"
#include "structs/path.h"
#include "structs/point_light.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/render.h"
#include "globals/sound_effect_entry.h"
/* path_guide_update_pal, the PAL copy of path_guide_update: the same C, where rename anim_start_blended becomes anim_start_blended_pal; rename part_spawn_death_sparks becomes part_spawn_death_sparks_pal; wrap math_random_float_range(1200.0f,2400.0f) (({e}) * 5.0f + 2.0f) * ; wrap math_random_float_range(1200.0f,2400.0f) (({e}) * 5.0f + 2.0f) * ; wrap math_random_float_range(180.0f,300.0f) (({e}) * 5.0f + 2.0f) * 0.. */
#include "pvars/dobbo_path_guide.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

typedef struct DobboAnimation {
    char pad[0x43];
    unsigned char animation;
} DobboAnimation;

typedef struct DobboPath {
    int count;
    char pad[12];
    float points[0][4];
} DobboPath;

extern void part_spawn_death_sparks_pal(char *);

extern LevelPath *g_paths_l09[];
extern PointLight g_point_lights_l09[];
extern void anim_start_blended_pal(void *, int, int, int);
/* Per-frame update of a guide creature (moby class 3610): it rides along a path once the hero gets on a glider, looks at the hero and watches where he aims (PAL: 50 Hz timings). */
void path_guide_update_pal(Moby *obj)
{
    DobboPathGuideVars *vars = obj->pvars;
    Moby *glider;
    float distance, angle, inverse;
    VecQuad target;
    switch (obj->state) {
    case 0: {
        DobboPath *path;
        path = (DobboPath *)g_paths_l09[vars->guide_path];
        vars->distance=0;
        vars->path=path;
        distance = fast_vec_dist(path->points[0],path->points[1]);
        inverse = 1.0f / distance;
        vars->smooth_speed=(inverse*PAL_SPEED(PER_SEC(1)))*vars->speed;
        vars->light=part_alloc_effect_slot_2_l00(obj->position,vars->radius,vars->light_radius,vars->red,vars->green,vars->blue);
        moby_set_state(obj,2,-1);
        break;
    }
    case 2:
        if (g_hero.state.current==HERO_STATE_RIDE) {
            glider=g_hero.ship_moby;
            if(glider && glider->oclass==MOBY_CLASS_GLIDER && glider->state!=0xfe && glider->state!=0xfd) {
                obj->update_dist=0xff; obj->draw_dist=0x3ff; vars->distance=0;
                if(obj->next_seq!=4) anim_start_blended_pal(obj,4,0,10);
                moby_set_state(obj,1,-1);
            }
        }
    case 3:
        if(obj->next_seq==0 && fast_dec_word_timer(&vars->timer_298)) {
                vars->timer_298=FloatToInt(((math_random_float_range(1200.0f,2400.0f)) * 5.0f + 2.0f) * 0.16666667f);
                { int state=(rand()&1)+1;
                  if(obj->next_seq!=state) anim_start_blended_pal(obj,state,0,8); }
        } else if(obj->anim_flags&MOBY_ANIM_ENDED) {
            if(obj->next_seq!=0) anim_start_blended_pal(obj,0,0,8);
        }
        angle=fast_arc_tan(g_hero.motion.pos[0]-obj->position[0],g_hero.motion.pos[1]-obj->position[1]);
        obj->rot[2]=FastAddRotations(obj->rot[2],fast_subtract_rotations(angle,obj->rot[2])*0.01f);
        break;
    case 1: {
        DobboPath *path;
        SoundEffectEntry *effect;
        if(obj->next_seq==4 && fast_dec_word_timer(&vars->timer_298)) {
                vars->timer_298=FloatToInt(((math_random_float_range(1200.0f,2400.0f)) * 5.0f + 2.0f) * 0.16666667f);
                if(obj->next_seq!=2) anim_start_blended_pal(obj,2,0,8);
        } else if(obj->anim_flags&MOBY_ANIM_ENDED) {
            if(obj->next_seq!=4) anim_start_blended_pal(obj,4,0,10);
        }
        path=vars->path;
        path_sample_position(path,1,obj->position,obj->rot,0,vars->distance);
        distance=fast_vec_dist(obj->position,g_hero.motion.pos);
        if(distance<10.0f) vars->smooth_speed*=1.01f;
        else if(distance>30.0f) vars->smooth_speed*=0.99f;
        else {
            path=vars->path;
            distance = fast_vec_dist(path->points[0],path->points[1]);
            inverse = 1.0f / distance;
            vars->smooth_speed+=((inverse*PAL_SPEED(PER_SEC(1)))*vars->speed-vars->smooth_speed)*0.05f;
        }
        vars->distance+=vars->smooth_speed;
        effect=(SoundEffectEntry *)&g_point_lights_l09[vars->light];
        qcopy(effect->position,obj->position);
        effect->position[3]=vars->radius;
        effect->dimensions[0]=vars->red;
        effect->dimensions[1]=vars->green;
        effect->dimensions[2]=vars->blue;
        effect->flags=0;
        if(FloatToInt(vars->distance)+2>=(((DobboPath *)vars->path))->count) obj->command=1;
        break;
    }
    }
    if(((DobboAnimation *)obj)->animation==0) {
        if(vec_distance_xy(obj->position,g_hero.motion.pos)<8.0f &&
           FastDiffRots(obj->rot[2],fast_arc_tan(g_hero.motion.body_center[0]-obj->position[0],g_hero.motion.body_center[1]-obj->position[1]))<DEG(90)) {
            if(FastVecLength(g_hero.motion.displacement)>0.01f) vars->timer_290=100;
            else fast_dec_word_timer(&vars->timer_290);
        } else if(vars->timer_290) { vars->timer_290=0; qcopy(vars->look_target,g_hero.motion.body_center); }
        if(fast_dec_word_timer(&vars->timer_294)) {
            vars->timer_294=FloatToInt(((math_random_float_range(180.0f,300.0f)) * 5.0f + 2.0f) * 0.16666667f);
            angle=FastAddRotations(obj->rot[2],math_random_float_range(-90.0f,90.0f)*DEG(1));
            distance=math_random_float_range(0.0f,30.0f)*DEG(1);
            vec_build_spherical_offset(vars->look_target,6.0f,angle,distance);
            FastVecAdd(vars->look_target,vars->look_target,obj->position);
        }
        if (vars->timer_290)
            qcopy(&target,g_hero.motion.body_center);
        else
            qcopy(&target,vars->look_target);
    }
    if(obj->command) { gfx_free_point_light(vars->light); DeleteMoby(obj); }
    else part_spawn_death_sparks_pal(obj);
}
