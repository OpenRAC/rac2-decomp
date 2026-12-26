#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BeamL02HazardUpdateVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0x1C];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 timer_32;
    /* 0x34 */ s16 timer_34;
    /* 0x36 */ s16 sound;
} BeamL02HazardUpdateVars;

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
extern int g_beam_hazard_initial_timer __attribute__((sda)), g_beam_hazard_timer_base __attribute__((sda)), g_beam_hazard_timer_extra __attribute__((sda)), g_beam_hazard_second_timer __attribute__((sda)), g_beam_hazard_reset_timer __attribute__((sda));
extern float g_beam_hazard_height_offset __attribute__((sda)), g_beam_hazard_sweep_radius_start __attribute__((sda)), g_beam_hazard_sweep_radius_end __attribute__((sda));
extern char g_sound_state[];
extern void euler_rotation_basis(void *,void *), moby_set_state(void *,int,int), gfx_add_draw_callback_third(void *,void *), moby_place_by_state(void *), part_spawn_twin_puffs_pal(void *), FastVecSub(void *,void *,void *), snd_stop_voice(int);
extern int FastDecTimer(void *);
extern f32 coll_project_point_on_segment(void *,void *,void *,void *);
extern int coll_sweep_from_object(void *,void *,int,int,int,int,float,float,float);
extern int fast_bsphere_check(void *,float),snd_is_voice_playing_for_owner(void *,int),snd_start_in_slot(int,int,void *);
extern float vec_distance_squared_xy(void *,void *),FastVecLength(void *);
/* func_PAL_L02_00406888, the PAL copy of func_L02_00401ED8: the same C, where the five timer32
   values are scaled to 50 Hz and func_L02_00402300 is func_PAL_L02_00406D40. initial_timer is read
   ahead of the stores and is a full int here: PAL loads it with lw and scales it at its store. */
void beam_l02_hazard_update_pal(Moby *moby) {
    BeamL02HazardUpdateVars *vars; Vec point,a,b,c,d,e; float fraction; s32 initial_timer;
    euler_rotation_basis(moby->rot_rows,moby->rot);
    vars=moby->pvars;
    switch (moby->state) {
    case 0:
        ((char *)vars)[9]=0; ((char *)vars)[8]=3; vars->unk_10=0; moby->in_view=0; initial_timer=g_beam_hazard_initial_timer;
        moby->flags=(moby->flags&~MOBY_IS_TARGET)|MOBY_HIDDEN;
        vars->unk_30=0; vars->timer_32=((s32)initial_timer*5+2)/6; vars->sound=-1;
        moby_set_state(moby,1,-1); break;
    case 1:
        if (vars->timer_32==0) {
            if (vars->unk_30!=0) {
                vars->timer_32=((s32)(g_beam_hazard_timer_base+g_beam_hazard_timer_extra)*5+2)/6;
                vars->timer_34=g_beam_hazard_second_timer;
                moby_set_state(moby,2,-1);
            }
        } else if (vars->unk_30!=0) FastDecTimer(&vars->timer_32);
        break;
    case 2:
        if (vars->timer_34==0) {
            vars->timer_32=((s32)g_beam_hazard_reset_timer*5+2)/6;
            moby_set_state(moby,3,-1);
        } else if (vars->timer_32>g_beam_hazard_timer_extra) gfx_add_draw_callback_third(moby_place_by_state,moby);
        else if (vars->timer_32==0) {
            vars->timer_32=((s32)(g_beam_hazard_timer_base+g_beam_hazard_timer_extra)*5+2)/6;
            FastDecTimer(&vars->timer_34);
        }
        FastDecTimer(&vars->timer_32); break;
    case 3:
        if (vars->timer_32!=0) {
            a.q=0;
            a.f[0]=moby->position[0]; a.f[1]=moby->position[1]; a.f[2]=moby->position[2]; a.f[3]=1;
            point.q=a.q;
            if(fast_bsphere_check(&point,128.0f)>0) {
                if(vec_distance_squared_xy(moby->position,g_hero.motion.pos)<4.0f) {
                    qcopy(&a,moby->position); qcopy(&b,moby->position); b.f[2]+=g_beam_hazard_height_offset;
                    coll_project_point_on_segment(&c,&a,&b,&g_hero.motion);
                    FastVecSub(&d,&a,&c); FastVecSub(&e,&a,&b);
                    fraction=FastVecLength(&d); fraction/=FastVecLength(&e);
                    if(fraction<0)fraction=0; if(fraction>1)fraction=1;
                    coll_sweep_from_object(moby,&c,0x10001,0,1,0,g_beam_hazard_sweep_radius_start+(g_beam_hazard_sweep_radius_end-g_beam_hazard_sweep_radius_start)*fraction,(unsigned char)((char *)vars)[0x14],1);
                } else coll_sweep_from_object(moby,moby->position,0x10001,0,1,0,g_beam_hazard_sweep_radius_start,(unsigned char)((char *)vars)[0x14],1);
                part_spawn_twin_puffs_pal(moby); gfx_add_draw_callback_third(moby_place_by_state,moby);
            }
            FastDecTimer(&vars->timer_32);
            if(!snd_is_voice_playing_for_owner(moby,vars->sound)) vars->sound=snd_start_in_slot(17,4,moby);
        } else {
            vars->timer_32=((s32)g_beam_hazard_initial_timer*5+2)/6;
            if(vars->sound!=-1) {
                unsigned char *voice=(unsigned char *)g_sound_state+vars->sound*0x70;
                if(*(char **)(voice+0x88)==moby && (unsigned char)voice[0x74])snd_stop_voice(vars->sound);
            }
            vars->sound=-1;moby_set_state(moby,1,-1);
        } break;
    }
}
