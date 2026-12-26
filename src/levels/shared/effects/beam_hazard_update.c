#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BeamHazardVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0x1C];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 timer_32;
    /* 0x34 */ s16 timer_34;
    /* 0x36 */ s16 sound;
} BeamHazardVars;

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
extern int g_beam_hazard_initial_timer __attribute__((sda)), g_beam_hazard_timer_base __attribute__((sda)), g_beam_hazard_timer_extra __attribute__((sda)), g_beam_hazard_second_timer __attribute__((sda)), g_beam_hazard_reset_timer __attribute__((sda));
extern float g_beam_hazard_height_offset __attribute__((sda)), g_beam_hazard_sweep_radius_start __attribute__((sda)), g_beam_hazard_sweep_radius_end __attribute__((sda));
extern char g_sound_state[];
extern void euler_rotation_basis(void *,void *), moby_set_state(void *,int,int), gfx_add_draw_callback_third(void *,void *), moby_place_by_state(void *), part_spawn_twin_puffs(void *), FastVecSub(void *,void *,void *), snd_stop_voice(int);
extern int FastDecTimer(void *);
extern f32 coll_project_point_on_segment(void *,void *,void *,void *);
extern int coll_sweep_from_object(void *,void *,int,int,int,int,float,float,float);
extern int fast_bsphere_check(void *,float),snd_is_voice_playing_for_owner(void *,int),snd_start_in_slot(int,int,void *);
extern float vec_distance_squared_xy(void *,void *),FastVecLength(void *);
/* Runs a timed hazard that waits, warns, then fires a harmful beam at the player when close, with sound and sparks. */
void beam_hazard_update(Moby *moby) {
    BeamHazardVars *vars; Vec center,beam_start,beam_end,closest_point,from_closest,beam_vector; float fraction; unsigned short initial_timer;
    euler_rotation_basis(moby->rot_rows,moby->rot);
    vars=moby->pvars;
    switch (moby->state) {
    case 0:
        ((char *)vars)[9]=0; ((char *)vars)[8]=3; vars->unk_10=0; moby->in_view=0; initial_timer=g_beam_hazard_initial_timer;
        moby->flags=(moby->flags&~MOBY_IS_TARGET)|MOBY_HIDDEN;
        vars->unk_30=0; vars->timer_32=initial_timer; vars->sound=-1;
        moby_set_state(moby,1,-1); break;
    case 1:
        if (vars->timer_32==0) {
            if (vars->unk_30!=0) {
                vars->timer_32=g_beam_hazard_timer_base+g_beam_hazard_timer_extra;
                vars->timer_34=g_beam_hazard_second_timer;
                moby_set_state(moby,2,-1);
            }
        } else if (vars->unk_30!=0) FastDecTimer(&vars->timer_32);
        break;
    case 2:
        if (vars->timer_34==0) {
            vars->timer_32=g_beam_hazard_reset_timer;
            moby_set_state(moby,3,-1);
        } else if (vars->timer_32>g_beam_hazard_timer_extra) gfx_add_draw_callback_third(moby_place_by_state,moby);
        else if (vars->timer_32==0) {
            vars->timer_32=g_beam_hazard_timer_base+g_beam_hazard_timer_extra;
            FastDecTimer(&vars->timer_34);
        }
        FastDecTimer(&vars->timer_32); break;
    case 3:
        if (vars->timer_32!=0) {
            beam_start.q=0;
            beam_start.f[0]=moby->position[0]; beam_start.f[1]=moby->position[1]; beam_start.f[2]=moby->position[2]; beam_start.f[3]=1;
            center.q=beam_start.q;
            if(fast_bsphere_check(&center,128.0f)>0) {
                if(vec_distance_squared_xy(moby->position,g_hero.motion.pos)<4.0f) {
                    qcopy(&beam_start,moby->position); qcopy(&beam_end,moby->position); beam_end.f[2]+=g_beam_hazard_height_offset;
                    coll_project_point_on_segment(&closest_point,&beam_start,&beam_end,&g_hero.motion);
                    FastVecSub(&from_closest,&beam_start,&closest_point); FastVecSub(&beam_vector,&beam_start,&beam_end);
                    fraction=FastVecLength(&from_closest); fraction/=FastVecLength(&beam_vector);
                    if(fraction<0)fraction=0; if(fraction>1)fraction=1;
                    coll_sweep_from_object(moby,&closest_point,0x10001,0,1,0,g_beam_hazard_sweep_radius_start+(g_beam_hazard_sweep_radius_end-g_beam_hazard_sweep_radius_start)*fraction,(unsigned char)((char *)vars)[0x14],1);
                } else coll_sweep_from_object(moby,moby->position,0x10001,0,1,0,g_beam_hazard_sweep_radius_start,(unsigned char)((char *)vars)[0x14],1);
                part_spawn_twin_puffs(moby); gfx_add_draw_callback_third(moby_place_by_state,moby);
            }
            FastDecTimer(&vars->timer_32);
            if(!snd_is_voice_playing_for_owner(moby,vars->sound)) vars->sound=snd_start_in_slot(17,4,moby);
        } else {
            vars->timer_32=g_beam_hazard_initial_timer;
            if(vars->sound!=-1) {
                unsigned char *sound_slot=(unsigned char *)g_sound_state+vars->sound*0x70;
                if(*(char **)(sound_slot+0x88)==moby && (unsigned char)sound_slot[0x74])snd_stop_voice(vars->sound);
            }
            vars->sound=-1;moby_set_state(moby,1,-1);
        } break;
    }
}
