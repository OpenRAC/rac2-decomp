#include "common.h"
typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
extern int g_beam_hazard_initial_timer __attribute__((sda)), g_beam_hazard_timer_base __attribute__((sda)), g_beam_hazard_timer_extra __attribute__((sda)), g_beam_hazard_second_timer __attribute__((sda)), g_beam_hazard_reset_timer __attribute__((sda));
extern float g_beam_hazard_height_offset __attribute__((sda)), g_beam_hazard_sweep_radius_start __attribute__((sda)), g_beam_hazard_sweep_radius_end __attribute__((sda));
extern char g_hero_position[], g_sound_state[];
extern void euler_rotation_basis(void *,void *), moby_set_state(void *,int,int), gfx_add_draw_callback_third(void *,void *), moby_place_by_state(void *), part_spawn_twin_puffs(void *), FastVecSub(void *,void *,void *), snd_stop_voice(int);
extern int FastDecTimer(void *);
extern f32 coll_project_point_on_segment(void *,void *,void *,void *);
extern int coll_sweep_from_object(void *,void *,int,int,int,int,float,float,float);
extern int fast_bsphere_check(void *,float),snd_is_voice_playing_for_owner(void *,int),snd_start_in_slot(int,int,void *);
extern float vec_distance_squared_xy(void *,void *),FastVecLength(void *);
struct State { char pad[0x30]; short timer30, timer32, timer34, sound; };
/* Runs a timed hazard that waits, warns, then fires a harmful beam at the player when close, with sound and sparks. */
void beam_hazard_update(char *moby) {
    char *vars; Vec center,beam_start,beam_end,closest_point,from_closest,beam_vector; float fraction; unsigned short initial_timer;
    euler_rotation_basis(moby+0xC0,moby+0xF0);
    vars=*(char **)(moby+0x68);
    switch (*(unsigned char *)(moby+0x20)) {
    case 0:
        vars[9]=0; vars[8]=3; *(int *)(vars+0x10)=0; moby[0x31]=0; initial_timer=g_beam_hazard_initial_timer;
        *(unsigned short *)(moby+0x34)=(*(unsigned short *)(moby+0x34)&0xEFFF)|1;
        ((struct State *)vars)->timer30=0; ((struct State *)vars)->timer32=initial_timer; ((struct State *)vars)->sound=-1;
        moby_set_state(moby,1,-1); break;
    case 1:
        if (((struct State *)vars)->timer32==0) {
            if (((struct State *)vars)->timer30!=0) {
                ((struct State *)vars)->timer32=g_beam_hazard_timer_base+g_beam_hazard_timer_extra;
                ((struct State *)vars)->timer34=g_beam_hazard_second_timer;
                moby_set_state(moby,2,-1);
            }
        } else if (((struct State *)vars)->timer30!=0) FastDecTimer(vars+0x32);
        break;
    case 2:
        if (((struct State *)vars)->timer34==0) {
            ((struct State *)vars)->timer32=g_beam_hazard_reset_timer;
            moby_set_state(moby,3,-1);
        } else if (((struct State *)vars)->timer32>g_beam_hazard_timer_extra) gfx_add_draw_callback_third(moby_place_by_state,moby);
        else if (((struct State *)vars)->timer32==0) {
            ((struct State *)vars)->timer32=g_beam_hazard_timer_base+g_beam_hazard_timer_extra;
            FastDecTimer(vars+0x34);
        }
        FastDecTimer(vars+0x32); break;
    case 3:
        if (((struct State *)vars)->timer32!=0) {
            beam_start.q=0;
            beam_start.f[0]=*(float *)(moby+0x10); beam_start.f[1]=*(float *)(moby+0x14); beam_start.f[2]=*(float *)(moby+0x18); beam_start.f[3]=1;
            center.q=beam_start.q;
            if(fast_bsphere_check(&center,128.0f)>0) {
                if(vec_distance_squared_xy(moby+0x10,g_hero_position)<4.0f) {
                    qcopy(&beam_start,moby+0x10); qcopy(&beam_end,moby+0x10); beam_end.f[2]+=g_beam_hazard_height_offset;
                    coll_project_point_on_segment(&closest_point,&beam_start,&beam_end,g_hero_position);
                    FastVecSub(&from_closest,&beam_start,&closest_point); FastVecSub(&beam_vector,&beam_start,&beam_end);
                    fraction=FastVecLength(&from_closest); fraction/=FastVecLength(&beam_vector);
                    if(fraction<0)fraction=0; if(fraction>1)fraction=1;
                    coll_sweep_from_object(moby,&closest_point,0x10001,0,1,0,g_beam_hazard_sweep_radius_start+(g_beam_hazard_sweep_radius_end-g_beam_hazard_sweep_radius_start)*fraction,(unsigned char)vars[0x14],1);
                } else coll_sweep_from_object(moby,moby+0x10,0x10001,0,1,0,g_beam_hazard_sweep_radius_start,(unsigned char)vars[0x14],1);
                part_spawn_twin_puffs(moby); gfx_add_draw_callback_third(moby_place_by_state,moby);
            }
            FastDecTimer(vars+0x32);
            if(!snd_is_voice_playing_for_owner(moby,((struct State *)vars)->sound)) ((struct State *)vars)->sound=snd_start_in_slot(17,4,moby);
        } else {
            ((struct State *)vars)->timer32=g_beam_hazard_initial_timer;
            if(((struct State *)vars)->sound!=-1) {
                unsigned char *sound_slot=(unsigned char *)g_sound_state+((struct State *)vars)->sound*0x70;
                if(*(char **)(sound_slot+0x88)==moby && (unsigned char)sound_slot[0x74])snd_stop_voice(((struct State *)vars)->sound);
            }
            ((struct State *)vars)->sound=-1;moby_set_state(moby,1,-1);
        } break;
    }
}
