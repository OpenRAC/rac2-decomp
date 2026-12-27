#include "common.h"
#include "enums/text_id_us2.h"
#include "units.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/save.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/camera.h"
#include "game/hero.h"
#include "game/particles.h"
/* platinum_bolt_update_us2, the USA v2.00 copy of platinum_bolt_update: the same C, where rename msg_box_show_short_text_id becomes msg_box_show_short_text_id_us2. */
#include "pvars/platinum_bolt.h"
#include "structs/moby.h"
#include "enums/hero_anim.h"
#include "structs/hero.h"
#include "game/gameplay.h"

extern int g_current_map_index MACRO_ADDR;
extern unsigned char g_platinum_bolts[];
extern int g_cinematic_phase_flag_l01;
extern float g_collectible_height_scale __attribute__((sda));
extern float g_bob_base_height __attribute__((sda));
extern float g_bob_amplitude __attribute__((sda));
extern float g_bolt_spin_speed_a __attribute__((sda));
extern float g_bolt_bob_spin_speed __attribute__((sda));
extern float g_bolt_spin_speed_b __attribute__((sda));
extern float g_bolt_spin_speed_c __attribute__((sda));
extern int g_sparkle_chance __attribute__((sda));
extern int g_platinum_bolt_counter __attribute__((sda));
extern int g_platinum_bolt_timer __attribute__((sda));
extern int g_cutscene_active_flag_l01 __attribute__((sda));
extern void msg_box_show_short_text_id_us2(int,int);

/* Runs a platinum bolt: it bobs and spins until Ratchet grabs it, then records the pickup and saves (USA v2.00). */
void platinum_bolt_update_us2(Moby *moby)
{
    PlatinumBoltVars *vars = moby->pvars;
    int i;
    switch ((unsigned char)moby->state) {
    case 0:
        if (vars->bolt_index == -1 || g_platinum_bolts[vars->bolt_index + (g_current_map_index << 2)]) goto remove;
        {
            qcopy_nc(vars->base_position,moby->position);
            vars->base_position[3]=moby->rot[2];
            moby->rot[0]=math_random_angle();
            moby->rot[1]=math_random_angle();
            moby->rot[2]=math_random_angle();
            ((float *)moby)[0xFC/4]=math_random_angle();
            vars->spin_z=g_bolt_spin_speed_a*DEG_PER_SEC(1);
            vars->spin_y=g_bolt_spin_speed_b*DEG_PER_SEC(1);
            vars->spin_x=g_bolt_spin_speed_c*DEG_PER_SEC(1);
            if (moby->draw_dist<64) moby->draw_dist=64;
            moby->state=PLATINUM_BOLT_WAITS;
            moby_init_randomized_vars(moby);
        }
        break;
    case PLATINUM_BOLT_WAITS: {
        char *player;
        moby->scale=moby->pclass->scale*g_collectible_height_scale;
        {
            float phase = FastSin(moby->rot[3]);
            float height = vars->base_position[2]+g_bob_base_height+g_bob_amplitude*phase;
            float step = g_bolt_spin_speed_a*DEG_PER_SEC(1);
            float angle;
            moby->position[2]=height;
            angle=FastAddRotations(moby->rot[0],step);
            step=g_bolt_spin_speed_b*DEG_PER_SEC(1);
            moby->rot[0]=angle;
            angle=FastAddRotations(moby->rot[1],step);
            step=g_bolt_spin_speed_c*DEG_PER_SEC(1);
            moby->rot[1]=angle;
            angle=FastAddRotations(moby->rot[2],step);
            step=g_bolt_bob_spin_speed*DEG_PER_SEC(1);
            moby->rot[2]=angle;
            moby->rot[3]=FastAddRotations(moby->rot[3],step);
        }
        part_draw_bolt_glow_rings(moby);
        if (!math_random_int_below(g_sparkle_chance)) part_spawn_sparkle_trail_above_ground(moby);
        player=&g_hero.motion;
        if (!(vec_distance_xy(moby->position,player)<3.0f)) break;
        player -= 0x80;
        if (math_fabs(moby->position[2]-*(float *)(player+0x88))<2.0f &&
            *(int *)(player+0x24CC) &&
            ((unsigned char)player[0x22B4]==3 || !player[0x22B4])) {
            if (!vars->is_visible && *(int *)(player+0x2294)!=0x31) goto inactive;
            g_platinum_bolt_timer=180;
            msg_box_show_short_text_id_us2(TEXT_YOU_GOT_A_PLATINUM_BOLT,-1);
            g_platinum_bolts[vars->bolt_index+(g_current_map_index<<2)]=1;
            g_platinum_bolt_counter++;
            MemcardSave(0,-1);
            PlayMobySound(1,0,moby);
        remove:
            DeleteMoby(moby);
        }
        break;
    }
    inactive:
        if (vars->is_taken) {
            moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            moby_set_state(moby,PLATINUM_BOLT_WAITS_FOR_LANDING,-1);
            break;
        }
        goto initialize;
    case PLATINUM_BOLT_WAITS_FOR_LANDING:
        if (g_hero.air_frames) break;
    initialize:
        teleporter_start_arrival(moby);
        break;
    case PLATINUM_BOLT_IS_SHOWN: {
        {
            char *player = &g_hero;
            g_cinematic_phase_flag_l01=1;
            *(short *)(player+0x1DC)=3;
            cam_blend_moby_update(moby);
            qcopy_nc(moby->position,player+0x80);
            player += 0x90;
            qcopy_nc(moby->rot,player);
        }
        if ((unsigned char)moby->seq==1) {
            bobbing_moby_update_l01(moby);
            if (!math_random_int_below(10)) part_spawn_sparkle_trail_above_ground(moby);
            if (moby->anim_flags&MOBY_ANIM_ENDED) {
                if (moby->next_seq) anim_start_blended(moby,0,0,0);
                moby->flags|=MOBY_HIDDEN;
                moby->in_view=0;
                for (i=3;i>=0;i--) part_spawn_sparkle_trail_above_ground(moby);
            }
        }
        {
        Hero *player = &g_hero;
        if (player->anim_flags&2) set_hero_animation(HERO_ANIM_IDLE,0,30.0f);
        if (!moby->seq && fast_dec_word_timer(&vars->glint_delay)) {
            g_platinum_bolt_timer=180;
            msg_box_show_short_text_id_us2(TEXT_YOU_GOT_A_PLATINUM_BOLT,-1);
            g_platinum_bolts[vars->bolt_index+(g_current_map_index<<2)]=1;
            g_platinum_bolt_counter++;
            g_cutscene_active_flag_l01=0;
            hero_reset_position_and_direction(player->motion.pos,player->motion.rot,0,0);
            cam_set_mode_state(0);
            MemcardSave(0,-1);
            DeleteMoby(moby);
        }
        }
        break;
    }
    }
}
