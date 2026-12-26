#include "names.h"
/* func_PAL_L11_003FDC7C, the PAL copy of func_L02_00401ED8: the same C, with its timers scaled to 50 Hz
   (the initial timer read as an int) and func_L02_00402300 becoming func_PAL_L02_00406D40. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BeamL11HazardUpdateVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0x1C];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 timer_32;
    /* 0x34 */ s16 timer_34;
    /* 0x36 */ s16 sound;
} BeamL11HazardUpdateVars;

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
void beam_l11_hazard_update_pal(Moby *moby) {
    BeamL11HazardUpdateVars *vars; Vec point,seg_start,seg_end,closest,to_closest,to_end; float fraction; int initialTimer;
    euler_rotation_basis(moby->rot_rows,moby->rot);
    vars=moby->pvars;
    switch (moby->state) {
    case 0:
        ((char *)vars)[9]=0; ((char *)vars)[8]=3; vars->unk_10=0; moby->in_view=0; initialTimer=g_beam_hazard_initial_timer;
        moby->flags=(moby->flags&~MOBY_IS_TARGET)|MOBY_HIDDEN;
        vars->unk_30=0; vars->timer_32=((s32)(initialTimer) * 5 + 2) / 6; vars->sound=-1;
        moby_set_state(moby,1,-1); break;
    case 1:
        if (vars->timer_32==0) {
            if (vars->unk_30!=0) {
                vars->timer_32=((s32)(g_beam_hazard_timer_base+g_beam_hazard_timer_extra) * 5 + 2) / 6;
                vars->timer_34=g_beam_hazard_second_timer;
                moby_set_state(moby,2,-1);
            }
        } else if (vars->unk_30!=0) FastDecTimer(&vars->timer_32);
        break;
    case 2:
        if (vars->timer_34==0) {
            vars->timer_32=((s32)(g_beam_hazard_reset_timer) * 5 + 2) / 6;
            moby_set_state(moby,3,-1);
        } else if (vars->timer_32>g_beam_hazard_timer_extra) gfx_add_draw_callback_third(moby_place_by_state,moby);
        else if (vars->timer_32==0) {
            vars->timer_32=((s32)(g_beam_hazard_timer_base+g_beam_hazard_timer_extra) * 5 + 2) / 6;
            FastDecTimer(&vars->timer_34);
        }
        FastDecTimer(&vars->timer_32); break;
    case 3:
        if (vars->timer_32!=0) {
            seg_start.q=0;
            seg_start.f[0]=moby->position[0]; seg_start.f[1]=moby->position[1]; seg_start.f[2]=moby->position[2]; seg_start.f[3]=1;
            point.q=seg_start.q;
            if(fast_bsphere_check(&point,128.0f)>0) {
                if(vec_distance_squared_xy(moby->position,g_hero.motion.pos)<4.0f) {
                    qcopy(&seg_start,moby->position); qcopy(&seg_end,moby->position); seg_end.f[2]+=g_beam_hazard_height_offset;
                    coll_project_point_on_segment(&closest,&seg_start,&seg_end,&g_hero.motion);
                    FastVecSub(&to_closest,&seg_start,&closest); FastVecSub(&to_end,&seg_start,&seg_end);
                    fraction=FastVecLength(&to_closest); fraction/=FastVecLength(&to_end);
                    if(fraction<0)fraction=0; if(fraction>1)fraction=1;
                    coll_sweep_from_object(moby,&closest,0x10001,0,1,0,g_beam_hazard_sweep_radius_start+(g_beam_hazard_sweep_radius_end-g_beam_hazard_sweep_radius_start)*fraction,(unsigned char)((char *)vars)[0x14],1);
                } else coll_sweep_from_object(moby,moby->position,0x10001,0,1,0,g_beam_hazard_sweep_radius_start,(unsigned char)((char *)vars)[0x14],1);
                part_spawn_twin_puffs_pal(moby); gfx_add_draw_callback_third(moby_place_by_state,moby);
            }
            FastDecTimer(&vars->timer_32);
            if(!snd_is_voice_playing_for_owner(moby,vars->sound)) vars->sound=snd_start_in_slot(17,4,moby);
        } else {
            vars->timer_32=((s32)(g_beam_hazard_initial_timer) * 5 + 2) / 6;
            if(vars->sound!=-1) {
                unsigned char *sound_slot=(unsigned char *)g_sound_state+vars->sound*0x70;
                if(*(char **)(sound_slot+0x88)==moby && (unsigned char)sound_slot[0x74])snd_stop_voice(vars->sound);
            }
            vars->sound=-1;moby_set_state(moby,1,-1);
        } break;
    }
}
