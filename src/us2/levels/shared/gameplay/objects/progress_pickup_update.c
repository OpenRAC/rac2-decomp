#include "include_asm.h"

#include "common.h"
#include "structs/music.h"
#include "structs/hero.h"
#include "structs/moby.h"
typedef struct { char pad[0x464]; unsigned char flags[0]; } L02E1A40Progress;
extern L02E1A40Progress g_cell_flags;
extern unsigned char g_moby_nibble_table[];
extern int g_current_map_index[] __attribute__((sda));
extern int currentLevel_gp SDATA(D_001A79F0);
typedef Moby L02E1A40Object;
extern Moby *g_moby_l02_pool[] __attribute__((sda));
extern Moby *entityPool_gp SDATA(D_L02_001B359C);
extern MusicStreamState g_music_state;
extern float g_pickup_spin_speed SDATA(D_L02_001B0760);
extern float g_pickup_second_spin_speed SDATA(D_L02_001B0764);
extern float g_pickup_sparkle_size_range SDATA(D_L02_001B0768);
extern float D_L02_001B0768_abs[] __asm__("D_L02_001B0768") __attribute__((sda));
extern int g_pickup_sparkle_color_pair SDATA(D_L02_001B0770);
extern int D_L02_001B0770_abs[] __asm__("D_L02_001B0770") __attribute__((sda));
extern int g_pickup_init_done SDATA(D_L02_001B0778);
extern int g_pickup_color_a SDATA(D_L02_001B0780);
extern int D_L02_001B0780_abs[] __asm__("D_L02_001B0780") __attribute__((sda));
extern int g_pickup_color_b SDATA(D_L02_001B0788);
extern int D_L02_001B0788_abs[] __asm__("D_L02_001B0788") __attribute__((sda));
extern int g_frame_l02_counter[] __attribute__((sda));
extern void moby_set_flag_bit(void *,int);
extern void DeleteMoby(void *);
extern void moby_set_state(void *,int,int);
extern float FastAddRotations(float,float);
extern void gfx_add_draw_callback_first(void *,void *);
extern void DrawPulsingRingEffect(void *);
extern float ApproachValue(void *,float,float);
extern int math_random_int_below(int);
extern float math_random_angle(void);
extern float FastCos(float),FastSin(float);
extern void FastVecAdd(void *,void *,void *);
extern float math_random_float_range(float,float);
extern int FastTweenColor(int,int,float);
extern int math_random_int_range(int,int);
extern void vec_clear_128(void *);
extern float IntToFloat(int);
extern void *part_spawn_hero_relative(void *,void *,int,float,int,int,int);
extern void hero_start_target_state(void *,int,float);
extern float vec_distance_xy(void *,void *),math_fabs(float);
extern int flag_set_first_pending(void *);
extern int PlayMobySound(int,int,char *);
extern void value_set_entry_by_index_us2(int,int);
extern s32 snd_resume_music_stream(void);
typedef struct {
    int other, first, second; char pad0[8]; int auxiliary;
    float angle, angle2, fade; char pad1[4]; int color0, color1, alpha;
    char pad2[4]; int f38, f3c, count, message0, message1;
} L02E1A40Data;

/* Runs a collectible that glows, reacts when the player reaches it, shows a message and saves its progress when it is done (USA v2.00). */
void progress_pickup_update_us2(Moby *moby)
{
    float pos[4], vel[4];
    L02E1A40Data *vars=moby->pvars;
    Moby *other;
    unsigned short index;
    unsigned short completed_index;
    int color, duration;
    int packed_state, message0, message1;
    unsigned int ticks, saved_byte;
    unsigned int frame;
    float angle, size, speed;
    unsigned char *save;
    switch(moby->state) {
    case 0:
        vars->f38=0; vars->f3c=0; vars->count=0;
        index=(unsigned short)moby->uid;
        if(g_cell_flags.flags[(short)index] ||
           ((packed_state=g_moby_nibble_table[((short)index>>1)+(g_current_map_index[0]<<10)]),
            (index&1) ? ((packed_state>>4)&7) : (packed_state&7))) {
            moby_set_flag_bit((g_moby_l02_pool[0]+vars->first),1);
            moby_set_flag_bit((g_moby_l02_pool[0]+vars->second),1);
            if(vars->auxiliary!=-1) DeleteMoby(entityPool_gp+vars->auxiliary);
            moby_set_state(moby,5,-1);
        } else moby_set_state(moby,1,-1);
        break;
    case 1:
        vars->angle=FastAddRotations(vars->angle,g_pickup_spin_speed*0.0002908882452175021f);
        gfx_add_draw_callback_first(DrawPulsingRingEffect,moby);
        if(vars->fade!=0.0f) ApproachValue(&vars->fade,0.0f,0.033333335f);
        if(moby->in_view && !math_random_int_below(5)) {
            angle=math_random_angle();
            pos[0]=FastCos(angle)*1.15f;
            pos[1]=FastSin(angle)*1.15f;
            pos[2]=0;
            FastVecAdd(pos,pos,moby->position);
            pos[2]+=0.1f;
            size=math_random_float_range(g_pickup_sparkle_size_range,D_L02_001B0768_abs[1]);
            color=FastTweenColor(g_pickup_sparkle_color_pair,D_L02_001B0770_abs[1],math_random_float_range(0,1));
            speed=math_random_float_range(1,2);
            duration=math_random_int_range(60,180);
            vec_clear_128(vel);
            vel[2]=speed/IntToFloat(duration);
            part_spawn_hero_relative(pos,vel,color,size,(unsigned char)duration,(unsigned char)math_random_int_below(255),0);
        }
        if(g_hero.ground_moby==(char *)moby) {
            moby_set_state(moby,2,-1);
            if(!g_pickup_init_done) {
                g_pickup_init_done=1;
                hero_start_target_state(moby->position,1,moby->rot[2]);
            }
        } else {
            other=(g_moby_l02_pool[0]+vars->other);
            if(vec_distance_xy(moby->position,other->position)<1.5f && math_fabs(moby->position[2]-other->position[2])<0.5f)
                moby_set_state(moby,3,-1);
        }
        break;
    case 2:
        if(flag_set_first_pending(moby)) {
            PlayMobySound(1,0,(char *)moby);
            vars->color0=g_pickup_color_a;
            vars->color1=D_L02_001B0780_abs[1];
            vars->fade=0;vars->alpha=0;
            value_set_entry_by_index_us2(0x131D,180);
            if(!(int)g_music_state.secondary.handle && g_music_state.queued_secondary_track==-1) {
                message0=vars->message0;
                g_music_state.queued_volume=0;
                g_music_state.queued_secondary_track=(message0&0x3fff)+2000;
            }
        }
        if(g_hero.ground_moby!=(char *)moby) moby_set_state(moby,1,-1);
        vars->angle=FastAddRotations(vars->angle,g_pickup_spin_speed*0.0002908882452175021f);
        angle=FastAddRotations(vars->angle2,g_pickup_second_spin_speed*0.0002908882452175021f);
        frame=g_frame_l02_counter[0];
        vars->angle2=angle;
        if((frame&1) && vars->alpha<255) vars->alpha++;
        gfx_add_draw_callback_first(DrawPulsingRingEffect,moby);
        ApproachValue(&vars->fade,1,0.033333335f);
        break;
    case 3:
        if(flag_set_first_pending(moby)) {
            (*(int *)((u8 *)vars + 0x40))++;
            vars->color0=g_pickup_color_b;
            vars->color1=D_L02_001B0788_abs[1];
            vars->fade=0;vars->alpha=0;
            value_set_entry_by_index_us2(0x131E,180);
            message1=vars->message1;
            g_music_state.queued_volume=0;
            g_music_state.queued_secondary_track=(message1&0x3fff)+2000;
        }
        ticks = moby->state_time;
        moby->state_time = ticks + 1;
        if(ticks>180) moby_set_state(moby,4,-1);
        else if(moby->state_time>60) {
{ Moby *candidate; int i=vars->other; candidate=g_moby_l02_pool[0]+i; if(g_hero.lock_moby==candidate) g_hero.lock_moby=0; }
            moby_set_flag_bit((g_moby_l02_pool[0]+vars->first),1);
            moby_set_flag_bit((g_moby_l02_pool[0]+vars->second),1);
        }
        vars->angle=FastAddRotations(vars->angle,g_pickup_spin_speed*0.0002908882452175021f);
        angle=FastAddRotations(vars->angle2,g_pickup_second_spin_speed*0.0002908882452175021f);
        frame=g_frame_l02_counter[0];
        vars->angle2=angle;
        if((frame&1) && vars->alpha<255) vars->alpha++;
        gfx_add_draw_callback_first(DrawPulsingRingEffect,moby);
        ApproachValue(&vars->fade,1,0.033333335f);
        break;
    case 4:
        gfx_add_draw_callback_first(DrawPulsingRingEffect,moby);
        ApproachValue(&vars->fade,0,0.033333335f);
        if(vars->fade<=0) {
            completed_index=(unsigned short)moby->uid;
            if(completed_index&1) {
                save=&g_moby_nibble_table[((short)completed_index>>1)+(currentLevel_gp<<10)];
                saved_byte=*save;
                if(((saved_byte>>4)&7)!=7) *save=saved_byte+16;
            } else {
                save=&g_moby_nibble_table[((short)completed_index>>1)+(currentLevel_gp<<10)];
                saved_byte=*save;
                if((saved_byte&7)!=7) *save=saved_byte+1;
            }
            moby_set_state(moby,5,-1);
        }
        break;
    }
    if(g_music_state.secondary.state==STREAM_READY && g_music_state.secondary.track<6000) snd_resume_music_stream();
}
