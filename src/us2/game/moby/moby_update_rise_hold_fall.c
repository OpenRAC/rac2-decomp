#include "common.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"

#include "structs/moby.h"
#include "pvars/rise_fall_moby.h"
extern void surface_grid_build_control(void *);
extern void surface_grid_update_wave_tables(void *);
extern void surface_grid_update_heights(void *);
extern void surface_grid_update_us2(void *);
extern void surface_grid_spawn_effect(void *);
extern void surface_grid_draw(void *);
extern void gfx_register_early_draw_callback(void (*)(void *), void *);
extern float g_surface_grid_noise_table[];

/* Runs the surface grid object's state machine: ramps the wave height up, holds it, lets it fall, then updates and draws the grid (v2.00 copy). */
void moby_update_rise_hold_fall_us2(Moby *object)
{
    RiseFallMobyVars *work=(object->pvars);
    int i,ticks;
    switch(object->state) {
    case 0:
        if((work->ticks)<=0)(work->ticks)=20;
        ticks=(work->ticks);
        (*(int *)((char *)(work)+4))=0;
        (work->max_speed)=((work->distance)+(work->distance))/(float)ticks;
        (work->acceleration)=(work->distance)*4/(float)(ticks*ticks);
        surface_grid_build_control(object);
        (work->grid_scale)=1/(work->grid_scale);
        (work->timer)=(work->start_ticks);(work->press_frames)=-1;
        if(!(work->surface)) {
            object->update_dist=255;
            for(i=0;i<64;++i) {
                g_surface_grid_noise_table[i * 8 + 2]=math_random_float_range(0.5f,2);
                g_surface_grid_noise_table[i * 8 + 3]=math_random_float_range(0.002f,0.006f);
            }
        }
        moby_set_state(object,1,-1);return;
    case 1:
        if(flag_set_first_pending(object)){(work->speed_change)=0;(work->frames_left)=(work->ticks);}
        if(fast_dec_word_timer((int *)(&work->frames_left)))moby_set_state(object,2,-1);
        math_step_value_toward_target((float *)(&work->speed),(float *)(&work->speed_change),(work->distance),(work->acceleration),(work->acceleration),(work->max_speed));
        break;
    case 2:
        if(flag_set_first_pending(object)){(work->frames_left)=(work->second_ticks);(work->speed)=(work->distance);}
        if(fast_dec_word_timer((int *)(&work->frames_left)))moby_set_state(object,3,-1);
        break;
    case 3:
        if(flag_set_first_pending(object)){(work->speed_change)=0;(work->frames_left)=(work->ticks);}
        if(fast_dec_word_timer((int *)(&work->frames_left)))moby_set_state(object,4,-1);
        math_step_value_toward_target((float *)(&work->speed),(float *)(&work->speed_change),0,(work->acceleration),(work->acceleration),(work->max_speed));
        break;
    case 4:
        if(flag_set_first_pending(object)){(*(int *)((char *)(work)+4))=0;(work->frames_left)=(work->first_ticks);}
        if(fast_dec_word_timer((int *)(&work->frames_left)))moby_set_state(object,1,-1);
        break;
    case 5:break;
    default:break;
    }
    if(!(work->surface))surface_grid_update_wave_tables(object);
    surface_grid_update_heights(object);surface_grid_update_us2(object);surface_grid_spawn_effect(object);
    gfx_register_early_draw_callback(surface_grid_draw,object);
}
