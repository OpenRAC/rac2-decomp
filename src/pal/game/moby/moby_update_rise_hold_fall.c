#include "common.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
/* moby_update_rise_hold_fall_pal, the PAL copy of moby_update_rise_hold_fall: the same C, with the timers scaled to 50 Hz and
 * three callees taking their PAL names, as in src/pal/levels/shared/moby/rise_fall_moby_update.c. */
#include "structs/moby.h"
#include "pvars/rise_fall_moby.h"

extern void surface_grid_build_control(void *);
extern void surface_grid_update_wave_tables_pal(void *);
extern void surface_grid_update_heights(void *);
extern void surface_grid_update_pal(void *);
extern void surface_grid_spawn_effect_pal(void *);
extern void surface_grid_draw(void *);
extern void gfx_register_early_draw_callback(void (*)(void *),void *);
typedef struct { float x,y,a,b; float pad[4]; } Spark;
extern Spark g_surface_grid_noise_table[];
void moby_update_rise_hold_fall_pal(Moby *object)
{
    RiseFallMobyVars *work=(object->pvars);
    int i,ticks;
    switch(object->state) {
    case 0:
        if((work->ticks)<=0)(work->ticks)=20;
        ticks=((work->ticks)*5+2)/6;
        (*(int *)((char *)(work)+4))=0;
        (work->ticks)=ticks;
        (work->max_speed)=((work->distance)+(work->distance))/(float)ticks;
        (work->acceleration)=(work->distance)*4/(float)(ticks*ticks);
        surface_grid_build_control(object);
        (work->timer)=((work->start_ticks)*5+2)/6;
        (work->grid_scale)=1/(work->grid_scale);
        (work->press_frames)=-1;
        if(!(work->surface)) {
            {
                int alpha=255;
                object->update_dist=alpha;
            }
            for(i=0;i<64;++i) {
                g_surface_grid_noise_table[i].a=math_random_float_range(0.5f,2);
                g_surface_grid_noise_table[i].b=math_random_float_range(0.002f,0.006f);
            }
        }
        moby_set_state(object,1,-1);return;
    case 1:
        if(flag_set_first_pending(object)){(work->speed_change)=0;(work->frames_left)=(work->ticks);}
        if(fast_dec_word_timer((int *)(&work->frames_left)))moby_set_state(object,2,-1);
        math_step_value_toward_target((float *)(&work->speed),(float *)(&work->speed_change),(work->distance),(work->acceleration),(work->acceleration),(work->max_speed));
        break;
    case 2:
        if(flag_set_first_pending(object)){(work->frames_left)=((work->second_ticks)*5+2)/6;(work->speed)=(work->distance);}
        if(fast_dec_word_timer((int *)(&work->frames_left)))moby_set_state(object,3,-1);
        break;
    case 3:
        if(flag_set_first_pending(object)){(work->speed_change)=0;(work->frames_left)=(work->ticks);}
        if(fast_dec_word_timer((int *)(&work->frames_left)))moby_set_state(object,4,-1);
        math_step_value_toward_target((float *)(&work->speed),(float *)(&work->speed_change),0,(work->acceleration),(work->acceleration),(work->max_speed));
        break;
    case 4:
        if(flag_set_first_pending(object)){(work->frames_left)=((work->first_ticks)*5+2)/6;(*(int *)((char *)(work)+4))=0;}
        if(fast_dec_word_timer((int *)(&work->frames_left)))moby_set_state(object,1,-1);
        break;
    case 5:break;
    default:break;
    }
    if(!(work->surface))surface_grid_update_wave_tables_pal(object);
    surface_grid_update_heights(object);surface_grid_update_pal(object);surface_grid_spawn_effect_pal(object);
    gfx_register_early_draw_callback(surface_grid_draw,object);
}
