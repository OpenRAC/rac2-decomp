#include "common.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/ui.h"
#include "globals/rise_fall_sparks.h"
#include "pvars/rise_fall_moby.h"

/* rise_fall_moby_update_l00_pal, the PAL copy of rise_fall_moby_update: the same C, with the timers scaled to 50 Hz
   and three callees taking their PAL names. */
extern void surface_grid_update_wave_tables_pal(void *);
extern void surface_grid_update_pal(void *);
extern void surface_grid_spawn_effect_pal(void *);
extern RiseFallSparks g_surface_grid_noise_table_l00[];
/* Runs the five-step cycle that makes the object rise, hold, fall and rest, then redraws it (PAL: 50 Hz timings). */
void rise_fall_moby_update_l00_pal(Moby *object)
{
    RiseFallMobyVars *work=object->pvars;
    int i,ticks;
    switch(object->state) {
    case 0:
        if((work->ticks)<=0)(work->ticks)=20;
        ticks=PAL_FRAMES(work->ticks);
        (*(int *)&work->speed)=0;
        (work->ticks)=ticks;
        (work->max_speed)=((work->distance)+(work->distance))/(float)ticks;
        (work->acceleration)=(work->distance)*4/(float)(ticks*ticks);
        surface_grid_build_control(object);
        (work->timer)=PAL_FRAMES(work->start_ticks);
        (work->grid_scale)=1/(work->grid_scale);
        (work->press_frames)=-1;
        if(!(work->surface)) {
            {
                int alpha=255;
                object->update_dist=alpha;
            }
            for(i=0;i<64;++i) {
                g_surface_grid_noise_table_l00[i].unk_008=math_random_float_range(0.5f,2);
                g_surface_grid_noise_table_l00[i].unk_00C=math_random_float_range(0.002f,0.006f);
            }
        }
        moby_set_state(object,1,-1);return;
    case 1:
        if(moby_enters_state(object)){(work->speed_change)=0;(work->frames_left)=(work->ticks);}
        if(fast_dec_word_timer((int *)(&work->frames_left)))moby_set_state(object,2,-1);
        math_step_value_toward_target((float *)(&work->speed),(float *)(&work->speed_change),(work->distance),(work->acceleration),(work->acceleration),(work->max_speed));
        break;
    case 2:
        if(moby_enters_state(object)){(work->frames_left)=PAL_FRAMES(work->second_ticks);(work->speed)=(work->distance);}
        if(fast_dec_word_timer((int *)(&work->frames_left)))moby_set_state(object,3,-1);
        break;
    case 3:
        if(moby_enters_state(object)){(work->speed_change)=0;(work->frames_left)=(work->ticks);}
        if(fast_dec_word_timer((int *)(&work->frames_left)))moby_set_state(object,4,-1);
        math_step_value_toward_target((float *)(&work->speed),(float *)(&work->speed_change),0,(work->acceleration),(work->acceleration),(work->max_speed));
        break;
    case 4:
        if(moby_enters_state(object)){(work->frames_left)=PAL_FRAMES(work->first_ticks);(*(int *)&work->speed)=0;}
        if(fast_dec_word_timer((int *)(&work->frames_left)))moby_set_state(object,1,-1);
        break;
    case 5:break;
    default:break;
    }
    if(!(work->surface))surface_grid_update_wave_tables_pal(object);
    surface_grid_update_heights(object);surface_grid_update_pal(object);surface_grid_spawn_effect_pal(object);
    gfx_add_draw_callback_second(surface_grid_draw,object);
}
