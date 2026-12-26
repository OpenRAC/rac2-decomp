#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* func_PAL_L00_0038822C, the PAL copy of func_L00_00385370: the same C, with the timers scaled to 50 Hz
   and three callees taking their PAL names. */
extern float math_random_float_range(float,float);
extern int fast_dec_word_timer(int *);
extern void surface_grid_build_control(void *);
extern void surface_grid_update_wave_tables_pal(void *);
extern void surface_grid_update_heights(void *);
extern void surface_grid_update_pal(void *);
extern void surface_grid_spawn_effect_pal(void *);
extern void surface_grid_draw(void *);
extern void gfx_add_draw_callback_second(void (*)(void *),void *);
extern void moby_set_state(unsigned char *,unsigned char,int);
extern int flag_set_first_pending(unsigned char *);
extern float math_step_value_toward_target(float *,float *,float,float,float,float);
typedef struct { float x,y,a,b; float pad[4]; } Spark;
extern Spark g_rise_fall_sparks[];
/* Runs the five-step cycle that makes the object rise, hold, fall and rest, then redraws it (PAL: 50 Hz timings). */
void rise_l00_fall_moby_update_pal(Moby *object)
{
    char *work=(object->pvars);
    int i,ticks;
    switch(object->state) {
    case 0:
        if((*(int *)((char *)(work)+0x1C))<=0)(*(int *)((char *)(work)+0x1C))=20;
        ticks=((*(int *)((char *)(work)+0x1C))*5+2)/6;
        (*(int *)((char *)(work)+4))=0;
        (*(int *)((char *)(work)+0x1C))=ticks;
        (*(float *)((char *)(work)+0x14))=((*(float *)((char *)(work)+0x18))+(*(float *)((char *)(work)+0x18)))/(float)ticks;
        (*(float *)((char *)(work)+0))=(*(float *)((char *)(work)+0x18))*4/(float)(ticks*ticks);
        surface_grid_build_control(object);
        (*(int *)((char *)(work)+0x8C))=((*(int *)((char *)(work)+0x84))*5+2)/6;
        (*(float *)((char *)(work)+0x30))=1/(*(float *)((char *)(work)+0x30));
        (*(int *)((char *)(work)+0x98))=-1;
        if(!(*(int *)((char *)(work)+0x40))) {
            {
                int alpha=255;
                object->update_dist=alpha;
            }
            for(i=0;i<64;++i) {
                g_rise_fall_sparks[i].a=math_random_float_range(0.5f,2);
                g_rise_fall_sparks[i].b=math_random_float_range(0.002f,0.006f);
            }
        }
        moby_set_state(object,1,-1);return;
    case 1:
        if(flag_set_first_pending(object)){(*(int *)((char *)(work)+8))=0;(*(int *)((char *)(work)+0x20))=(*(int *)((char *)(work)+0x1C));}
        if(fast_dec_word_timer((int *)(work+0x20)))moby_set_state(object,2,-1);
        math_step_value_toward_target((float *)(work+4),(float *)(work+8),(*(float *)((char *)(work)+0x18)),(*(float *)((char *)(work)+0)),(*(float *)((char *)(work)+0)),(*(float *)((char *)(work)+0x14)));
        break;
    case 2:
        if(flag_set_first_pending(object)){(*(int *)((char *)(work)+0x20))=((*(int *)((char *)(work)+12))*5+2)/6;(*(float *)((char *)(work)+4))=(*(float *)((char *)(work)+0x18));}
        if(fast_dec_word_timer((int *)(work+0x20)))moby_set_state(object,3,-1);
        break;
    case 3:
        if(flag_set_first_pending(object)){(*(int *)((char *)(work)+8))=0;(*(int *)((char *)(work)+0x20))=(*(int *)((char *)(work)+0x1C));}
        if(fast_dec_word_timer((int *)(work+0x20)))moby_set_state(object,4,-1);
        math_step_value_toward_target((float *)(work+4),(float *)(work+8),0,(*(float *)((char *)(work)+0)),(*(float *)((char *)(work)+0)),(*(float *)((char *)(work)+0x14)));
        break;
    case 4:
        if(flag_set_first_pending(object)){(*(int *)((char *)(work)+0x20))=((*(int *)((char *)(work)+16))*5+2)/6;(*(int *)((char *)(work)+4))=0;}
        if(fast_dec_word_timer((int *)(work+0x20)))moby_set_state(object,1,-1);
        break;
    case 5:break;
    default:break;
    }
    if(!(*(int *)((char *)(work)+0x40)))surface_grid_update_wave_tables_pal(object);
    surface_grid_update_heights(object);surface_grid_update_pal(object);surface_grid_spawn_effect_pal(object);
    gfx_add_draw_callback_second(surface_grid_draw,object);
}
