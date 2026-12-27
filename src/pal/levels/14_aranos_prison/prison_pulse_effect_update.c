#include "common.h"
#include "pal_frames.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/prison_spark.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/math.h"
extern void prison_animated_quads_draw_pal(char *);
extern int g_level_frame_count_l14;
extern int D_L14_001B20C8_1 __attribute__((sda));
extern float g_spark_quad_angles[32], g_spark_quad_progress[32];
/* prison_pulse_effect_update_pal, the PAL copy of UpdatePrisonPulseEffect: the same C, with pulse_frames rescaled
 * to 50 Hz on init and prison_animated_quads_draw_pal as the draw callback. */
/* Initializes the pulse effect, maintains its sound and draw callback, and fades its scale. */
void prison_pulse_effect_update_pal(Moby *moby)
{
    PrisonSparkVars *vars = moby->pvars;
    int i;
    switch ((unsigned char)(s8)moby->state) {
    case 0:
        vars->pulse_frames=PAL_FRAMES(vars->pulse_frames);
        vars->glow_angle=0;
        vars->glow_texture=69; vars->glow_scale=1.2f; vars->glow_color=0x50000080;
        vars->ring_rate[0]=2.0f; vars->ring_rate[1]=4.2f; vars->ring_rate[2]=3.1f; vars->ring_rate[3]=3.7f;
        vars->ring_start_color[0]=0x80000080; vars->ring_start_color[1]=0x80000080;
        vars->ring_start_color[2]=0x80200060; vars->ring_start_color[3]=0x80808080; vars->ring_end_color[0]=0x80200060;
        vars->ring_end_color[1]=0x80300050; vars->ring_end_color[2]=0x80202880; vars->ring_end_color[3]=0x80606020;
        for (i=1;i>=0;i--) vars->ring_timer[i]=i*50;
        vars->ring_frames=300;
        vars->ring_turns[0]=-0.125f; vars->ring_turns[1]=0.133f;
        vars->ring_turns[2]=0.241f; vars->ring_turns[3]=-0.221f;
        vars->ring_scale=1.2f; vars->unk_70[0]=0.6f;
        vars->unk_70[1]=0.5f; vars->unk_70[2]=0.4f;
        vars->unk_70[3]=0.7f;
        vars->ring_texture=54;
        vars->spark_start_color=0x28280080; vars->spark_end_color=0x0a800000;
        vars->spark_end_scale=0.9f; vars->spark_start_scale=0.1f;
        vars->spark_frames=20; vars->spark_peak=vars->ring_peak=0.8f;
        vars->spark_texture=70; vars->spark_distance=vars->unk_9C=2.0f;
        for(i=0;i<32;i++) {
            g_spark_quad_angles[i]=math_random_float_range(-3.1415927f,3.1415927f);
            g_spark_quad_progress[i]=(float)i*0.03125f;
        }
        vars->core_texture=71; vars->core_scale=1.0f;
        vars->core_color=0x80800000;
        moby->in_view=0; moby->flags|=MOBY_HIDDEN;
        vars->sound=-1;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if ((void *)g_sound_state.voices[vars->sound].moby!=moby ||
            !g_sound_state.voices[vars->sound].state)
            vars->sound=PlayMobySound(0,4,moby);
        gfx_add_draw_callback_third(prison_animated_quads_draw_pal,moby);
        if(flag_is_third_pending_set(moby)) {
            if(D_L14_001B20C8_1<50) vars->base_size=0;
            moby_set_state(moby,2,-1);
        }
        break;
    case 2: {
        int sound=vars->sound;
        if(sound!=-1 && (void *)g_sound_state.voices[sound].moby==moby &&
            g_sound_state.voices[sound].state) snd_stop_voice(sound);
        vars->sound=-1;
        if(flag_set_first_pending(moby)) moby->collision=0;
        if(vars->base_size>0.5f) {
            gfx_add_draw_callback_third(prison_animated_quads_draw_pal,moby);
            vars->base_size-=0.05f;
        }
        break;
    }
    }
    vars->size=vars->base_size+vars->pulse_size*
        FastSin(math_wrap_angle_full_turn((float)g_level_frame_count_l14*6.2831855f/(float)vars->pulse_frames));
}
