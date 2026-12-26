#include "names.h"
/* func_US2_L01_00398790, the USA v2.00 copy of func_L01_003973A0: the same C, where rename func_002B0A18 becomes func_US2_002B1880. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PlatinumBoltVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ u8 pad_0E[0x2];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ u8 pad_20[0x58];
    /* 0x78 */ s32 unk_78;
} PlatinumBoltVars;

extern int g_current_map_index MACRO_ADDR;
extern unsigned char g_level_progress_flags[];
extern int g_platinum_bolt_flag;
extern float g_collectible_height_scale __attribute__((sda));
extern float g_bob_base_height __attribute__((sda));
extern float g_bob_l01_amplitude __attribute__((sda));
extern float g_bolt_spin_speed_a __attribute__((sda));
extern float g_bolt_bob_spin_speed __attribute__((sda));
extern float g_bolt_spin_speed_b __attribute__((sda));
extern float g_bolt_spin_speed_c __attribute__((sda));
extern int g_sparkle_chance __attribute__((sda));
extern int g_platinum_bolt_counter __attribute__((sda));
extern int g_platinum_bolt_timer __attribute__((sda));
extern int g_camera_lock_flag __attribute__((sda));
extern float math_random_angle(void);
extern float FastSin(float);
extern float FastAddRotations(float,float);
extern float vec_distance_xy(void*,void*);
extern float math_fabs(float);
extern int math_random_int_below(int);
extern void moby_init_randomized_vars(void*),part_draw_bolt_glow_rings(void*),part_spawn_sparkle_trail_above_ground(void*),teleporter_start_arrival(void*),cam_blend_moby_update(void*),bobbing_l01_moby_update(void*);
extern void value_set_entry_by_index_us2(int,int), DeleteMoby(void*), moby_set_state(void*,int,int), anim_start_blended(void*,int,int,int);
extern int PlayMobySound(int,int,void*);
extern int MemcardSave(int,int);
extern void set_hero_animation(int,int,float),hero_reset_position_and_direction(void*,void*,int,int),cam_set_mode_state(int);
extern int fast_dec_word_timer(void*);

/* Runs a platinum bolt: it bobs and spins until Ratchet grabs it, then records the pickup and saves (USA v2.00). */
void platinum_bolt_update_us2(Moby *moby)
{
    PlatinumBoltVars *vars = moby->pvars;
    int i;
    switch ((unsigned char)moby->state) {
    case 0:
        if (*(int *)vars == -1 || g_level_progress_flags[*(int *)(char *)vars + (g_current_map_index << 2)]) goto remove;
        {
            qcopy_nc(vars->unk_10,moby->position);
            vars->unk_10[3]=moby->rot[2];
            moby->rot[0]=math_random_angle();
            moby->rot[1]=math_random_angle();
            moby->rot[2]=math_random_angle();
            ((float *)moby)[0xFC/4]=math_random_angle();
            ((float *)vars)[0x68/4]=g_bolt_spin_speed_a*0.0002908882452175021f;
            ((float *)vars)[0x64/4]=g_bolt_spin_speed_b*0.0002908882452175021f;
            ((float *)vars)[0x60/4]=g_bolt_spin_speed_c*0.0002908882452175021f;
            if (moby->draw_dist<64) moby->draw_dist=64;
            moby->state=1;
            moby_init_randomized_vars(moby);
        }
        break;
    case 1: {
        char *player;
        moby->scale=moby->pclass->scale*g_collectible_height_scale;
        {
            float phase = FastSin(moby->rot[3]);
            float height = vars->unk_10[2]+g_bob_base_height+g_bob_l01_amplitude*phase;
            float step = g_bolt_spin_speed_a*0.0002908882452175021f;
            float angle;
            moby->position[2]=height;
            angle=FastAddRotations(moby->rot[0],step);
            step=g_bolt_spin_speed_b*0.0002908882452175021f;
            moby->rot[0]=angle;
            angle=FastAddRotations(moby->rot[1],step);
            step=g_bolt_spin_speed_c*0.0002908882452175021f;
            moby->rot[1]=angle;
            angle=FastAddRotations(moby->rot[2],step);
            step=g_bolt_bob_spin_speed*0.0002908882452175021f;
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
            if (!vars->unk_0C && *(int *)(player+0x2294)!=0x31) goto inactive;
            g_platinum_bolt_timer=180;
            value_set_entry_by_index_us2(0x124B,-1);
            g_level_progress_flags[*(int *)(char *)vars+(g_current_map_index<<2)]=1;
            g_platinum_bolt_counter++;
            MemcardSave(0,-1);
            PlayMobySound(1,0,moby);
        remove:
            DeleteMoby(moby);
        }
        break;
    }
    inactive:
        if (vars->unk_78) {
            moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            moby_set_state(moby,3,-1);
            break;
        }
        goto initialize;
    case 3:
        if (g_hero.air_frames) break;
    initialize:
        teleporter_start_arrival(moby);
        break;
    case 2: {
        {
            char *player = &g_hero;
            g_platinum_bolt_flag=1;
            *(short *)(player+0x1DC)=3;
            cam_blend_moby_update(moby);
            qcopy_nc(moby->position,player+0x80);
            player += 0x90;
            qcopy_nc(moby->rot,player);
        }
        if ((unsigned char)moby->seq==1) {
            bobbing_l01_moby_update(moby);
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
        if (player->anim_flags&2) set_hero_animation(0,0,30.0f);
        if (!moby->seq && fast_dec_word_timer((char *)vars+0x6C)) {
            g_platinum_bolt_timer=180;
            value_set_entry_by_index_us2(0x124B,-1);
            g_level_progress_flags[*(int *)(char *)vars+(g_current_map_index<<2)]=1;
            g_platinum_bolt_counter++;
            g_camera_lock_flag=0;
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
