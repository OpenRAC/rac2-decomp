#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/render.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "structs/checkpoint.h"
/* progress_pickup_update_pal, the PAL copy of progress_pickup_update: the same C at 50 Hz (timers, rates and fades rescaled, the particle life
   scaled by 5/6), with text ids 4893 and 4894. Built with -g: retail pads the division after the call with the line-label nop pair.
   Multi-stage switch: hero target clear keeps the candidate pointer a named local, read after its index. */
#include "structs/music.h"
#include "structs/hero.h"
#include "structs/moby.h"
extern CheckpointState g_level_l02_checkpoint;
extern unsigned char g_moby_nibble_table[];
extern int g_current_map_index[] __attribute__((sda));
extern int currentLevel_gp SDATA(D_001A79F0);
extern Moby *g_moby_pool_start_l02[] __attribute__((sda));
extern Moby *entityPool_gp SDATA(D_L02_001B359C);

extern float g_pickup_spin_speed SDATA(D_L02_001B0760);
extern float g_pickup_second_spin_speed SDATA(D_L02_001B0764);
extern float g_pickup_sparkle_size_range SDATA(D_L02_001B0768);
extern float g_pickup_sparkle_size_range_abs[] __asm__("D_L02_001B0768") __attribute__((sda));
extern int g_pickup_sparkle_color_pair SDATA(D_L02_001B0770);
extern int g_pickup_sparkle_color_pair_abs[] __asm__("D_L02_001B0770") __attribute__((sda));
extern int g_pickup_init_done SDATA(D_L02_001B0778);
extern int g_pickup_color_a SDATA(D_L02_001B0780);
extern int g_pickup_color_a_abs[] __asm__("D_L02_001B0780") __attribute__((sda));
extern int g_pickup_color_b SDATA(D_L02_001B0788);
extern int g_pickup_color_b_abs[] __asm__("D_L02_001B0788") __attribute__((sda));
extern int g_level_frame_count_l02[] __attribute__((sda));
extern void DrawPulsingRingEffect(void *);
extern void *part_spawn_hero_relative(void *,void *,int,float,int,int,int);
typedef struct {
    int other, first, second; char pad0[8]; int auxiliary;
    float angle, angle2, fade; char pad1[4]; int color0, color1, alpha;
    char pad2[4]; int unk_38, unk_3c, count, message0, message1;
} L02E1A40Data;
/* Updates a progress pickup ring: waits, spins and sparkles, shows its message when the hero targets
   it, then saves its progress nibble when it fades out (PAL: 50 Hz timings). */
void progress_pickup_update_pal(Moby *obj)
{
    float pos[4], vel[4];
    L02E1A40Data *vars=obj->pvars;
    Moby *other;
    unsigned short index;
    unsigned short completedIndex;
    int color, duration;
    int initialPacked, message0, message1;
    unsigned int ticks, savedByte;
    unsigned int frame;
    float angle, size, speed;
    unsigned char *save;
    switch(obj->state) {
    case 0:
        vars->unk_38=0; vars->unk_3c=0; vars->count=0;
        index=(unsigned short)obj->uid;
        if(g_level_l02_checkpoint.mobys.gone[(short)index] ||
           ((initialPacked=g_moby_nibble_table[((short)index>>1)+(g_current_map_index[0]<<10)]),
            (index&1) ? ((initialPacked>>4)&7) : (initialPacked&7))) {
            moby_set_flag_bit((g_moby_pool_start_l02[0]+vars->first),1);
            moby_set_flag_bit((g_moby_pool_start_l02[0]+vars->second),1);
            if(vars->auxiliary!=-1) DeleteMoby(entityPool_gp+vars->auxiliary);
            moby_set_state(obj,5,-1);
        } else moby_set_state(obj,1,-1);
        break;
    case 1:
        vars->angle=FastAddRotations(vars->angle,g_pickup_spin_speed*PAL_SPEED(DEG_PER_SEC(1)));
        gfx_add_draw_callback_first(DrawPulsingRingEffect,obj);
        if(vars->fade!=0.0f) ApproachValue(&vars->fade,0.0f,PAL_SPEED(PER_SEC(2)));
        if(obj->in_view && !math_random_int_below(5)) {
            angle=math_random_angle();
            pos[0]=FastCos(angle)*1.15f;
            pos[1]=FastSin(angle)*1.15f;
            pos[2]=0;
            FastVecAdd(pos,pos,obj->position);
            pos[2]+=0.1f;
            size=math_random_float_range(g_pickup_sparkle_size_range,g_pickup_sparkle_size_range_abs[1]);
            color=FastTweenColor(g_pickup_sparkle_color_pair,g_pickup_sparkle_color_pair_abs[1],math_random_float_range(0,1));
            speed=math_random_float_range(1,2);
            duration=math_random_int_range(60,180);
            duration=PAL_FRAMES(duration);
            vec_clear_128(vel);
            vel[2]=speed/IntToFloat(duration);
            part_spawn_hero_relative(pos,vel,color,size,(unsigned char)duration,(unsigned char)math_random_int_below(255),0);
        }
        if(g_hero.ground_moby==obj) {
            moby_set_state(obj,2,-1);
            if(!g_pickup_init_done) {
                g_pickup_init_done=1;
                hero_start_target_state(obj->position,1,obj->rot[2]);
            }
        } else {
            other=(g_moby_pool_start_l02[0]+vars->other);
            if(vec_distance_xy(obj->position,other->position)<1.5f && math_fabs(obj->position[2]-other->position[2])<0.5f)
                moby_set_state(obj,3,-1);
        }
        break;
    case 2:
        if(flag_set_first_pending(obj)) {
            PlayMobySound(1,0,obj);
            vars->color0=g_pickup_color_a;
            vars->color1=g_pickup_color_a_abs[1];
            vars->fade=0;vars->alpha=0;
            msg_box_show_short_text_id(4893,180);
            if(!(int)g_music_state.secondary.handle && g_music_state.queued_secondary_track==-1) {
                message0=vars->message0;
                g_music_state.queued_volume=0;
                g_music_state.queued_secondary_track=(message0&0x3fff)+2000;
            }
        }
        if(g_hero.ground_moby!=obj) moby_set_state(obj,1,-1);
        vars->angle=FastAddRotations(vars->angle,g_pickup_spin_speed*PAL_SPEED(DEG_PER_SEC(1)));
        angle=FastAddRotations(vars->angle2,g_pickup_second_spin_speed*PAL_SPEED(DEG_PER_SEC(1)));
        frame=g_level_frame_count_l02[0];
        vars->angle2=angle;
        if((frame&1) && vars->alpha<255) vars->alpha++;
        gfx_add_draw_callback_first(DrawPulsingRingEffect,obj);
        ApproachValue(&vars->fade,1,PAL_SPEED(PER_SEC(2)));
        break;
    case 3:
        if(flag_set_first_pending(obj)) {
            (*(int *)((u8 *)vars + 0x40))++;
            vars->color0=g_pickup_color_b;
            vars->color1=g_pickup_color_b_abs[1];
            vars->fade=0;vars->alpha=0;
            msg_box_show_short_text_id(4894,180);
            message1=vars->message1;
            g_music_state.queued_volume=0;
            g_music_state.queued_secondary_track=(message1&0x3fff)+2000;
        }
        ticks = obj->state_time;
        obj->state_time = ticks + 1;
        if(ticks>150) moby_set_state(obj,4,-1);
        else if(obj->state_time>50) {
{ Moby *candidate; int i=vars->other; candidate=g_moby_pool_start_l02[0]+i; if(g_hero.lock_moby==candidate) g_hero.lock_moby=0; }
            moby_set_flag_bit((g_moby_pool_start_l02[0]+vars->first),1);
            moby_set_flag_bit((g_moby_pool_start_l02[0]+vars->second),1);
        }
        vars->angle=FastAddRotations(vars->angle,g_pickup_spin_speed*PAL_SPEED(DEG_PER_SEC(1)));
        angle=FastAddRotations(vars->angle2,g_pickup_second_spin_speed*PAL_SPEED(DEG_PER_SEC(1)));
        frame=g_level_frame_count_l02[0];
        vars->angle2=angle;
        if((frame&1) && vars->alpha<255) vars->alpha++;
        gfx_add_draw_callback_first(DrawPulsingRingEffect,obj);
        ApproachValue(&vars->fade,1,PAL_SPEED(PER_SEC(2)));
        break;
    case 4:
        gfx_add_draw_callback_first(DrawPulsingRingEffect,obj);
        ApproachValue(&vars->fade,0,PAL_SPEED(PER_SEC(2)));
        if(vars->fade<=0) {
            completedIndex=(unsigned short)obj->uid;
            if(completedIndex&1) {
                save=&g_moby_nibble_table[((short)completedIndex>>1)+(currentLevel_gp<<10)];
                savedByte=*save;
                if(((savedByte>>4)&7)!=7) *save=savedByte+16;
            } else {
                save=&g_moby_nibble_table[((short)completedIndex>>1)+(currentLevel_gp<<10)];
                savedByte=*save;
                if((savedByte&7)!=7) *save=savedByte+1;
            }
            moby_set_state(obj,5,-1);
        }
        break;
    }
    if(g_music_state.secondary.state==STREAM_READY && g_music_state.secondary.track<6000) snd_resume_music_stream();
}
