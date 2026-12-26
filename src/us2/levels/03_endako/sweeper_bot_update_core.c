#include "names.h"
/* func_US2_L03_0041E138, the USA v2.00 copy of func_L03_0041CA78: the same C, where rename func_002B0A18 becomes func_US2_002B1880; rename func_002A6C58 becomes func_US2_002A7AA8. */
/* func_US2_L03_0041E138 is a unit of its own: it reads level data through $gp (-G8) and its
   0x00000000FFFFFFFF sentinel needs the SN constant seed (addiu -1; dsrl32 0) selected by
   -Wa,--r5900-unsigned32-mask=sn (config/cflags.txt). The initialization stores are written
   in the order sched1 needs: stores whose value is reused later in the block come first. */
#include "common.h"
#include "pvars/endako_respawning_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"
extern void moby_set_state(void *,int,int);
extern int PlayMobySound(int,int,void *);
extern void DeleteMoby(void *);
extern void matrix_mul_vec3(void *,void *,void *);
extern float g_sweeper_bot_speed_fast __attribute__((sda));
extern float g_sweeper_bot_speed_slow __attribute__((sda));
extern float g_sweeper_bot_rate_a __attribute__((sda));
extern float g_sweeper_bot_rate_b __attribute__((sda));
extern float g_sweeper_bot_slow_rate __attribute__((sda));
extern float g_sweeper_bot_fast_rate __attribute__((sda));
extern float g_sweeper_bot_local_offset[4] SDATA(D_L03_001B1BB0) __attribute__((sda));
extern u8 g_camera_pose_buffer[];
extern u8 g_effect_descriptor_default[] MACRO_ADDR;
extern int g_bot_hit_count, g_bot_unused_word, g_bot_hit_flag;
extern u8 g_item_enabled_flags[] MACRO_ADDR;
extern int FloatToInt(float);
extern void anim_start_blended(void *,int,int,int);
extern int moby_apply_damage_to_object(void *,void *,int);
extern void FastVecAdd(void *,void *,void *);
extern void part_spawn_explosion_with_sparks(void *,void *,int,float,float);
extern void FastVecSub(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void part_spawn_masked_debris(void *,int,void *,float,float,float,float,u8);
extern int snd_play_from_global_bank(int,unsigned int,void *);
extern void value_set_entry_by_index_us2(int,int);
extern void sweeper_bot_mark_stream(void *);
extern void SetDeathBits_us2(void *,int,int);
extern float fast_vec_dist(void *,void *);
extern void moby_update_ground_check(void *);
extern int weapon_select_aim_target(void *,int,void *,int,float,float);

/* Sets up the sweeper bot on its first frame and handles its death when it is hit. */
void sweeper_bot_update_core_us2(Moby *moby) {
    EndakoRespawningEnemyVars *vars=moby->pvars;
    float scale;
    Vec4 position,push_dir;
    if(moby->state==0) {
        if(vars->unk_29C) {
            scale=g_sweeper_bot_speed_fast;
            vars->info.health=1;
            vars->info.max_health=1;
        } else scale=g_sweeper_bot_speed_slow;
        moby->scale=moby->pclass->scale*scale;
        vars->info.look_range=FloatToInt(20);
        vars->info.look_height=FloatToInt(6);
        if(vars->path==-1) {
            DeleteMoby(moby);
            return;
        }
        { s32 initialMode = 3;
        vars->unk_2AC=0; vars->reaction.behavior=initialMode;
        vars->reaction.height=vars->reaction.radius=0.5f;
        vars->reaction.bounce=0.4f; vars->move.turn_accel=0.20943955f; vars->move.max_step_up=0.4f;
        vars->reaction.state=7; vars->info.weight=initialMode;
        vars->move.turn_braking=0.20943955f;
        vars->move.arrive_distance=scale*0.05f;
        vars->move.clearance=scale*0.25f;
        vars->move.radius=scale*0.5f;
        vars->move.max_step_down=0.4f;
        vars->move.max_slope=0.78539824f;
        vars->move.walk_angle=0.52359885f;
        vars->move.area_path=vars->path;
        qcopy(vars->unk_2B0,moby->position); }
        if(*(u64 *)&vars->unk_2A0!=0xffffffffULL) {
            moby_set_state(moby,8,4);
            moby->collision=0;
            moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;
        } else {
            moby_set_state(moby,1,0);
            if(moby->next_seq) anim_start_blended(moby,0,0,0);
        }
        {
            float v0 = scale*0.00027777778f;
            float v1 = scale*0.016666668f;
            float v2 = g_sweeper_bot_rate_a*v0;
            float v3 = g_sweeper_bot_rate_b*v1;
            float v4 = g_sweeper_bot_slow_rate*0.000004848137343f;
            float v5 = g_sweeper_bot_fast_rate*0.00029088825f;
            vars->move.accel=v2;
            vars->move.braking=v2;
            vars->move.max_speed=v3;
            vars->move.turn_accel=v4;
            vars->move.max_turn_speed=v5;
            vars->move.turn_braking=v4;
        }
    }
    if(moby_apply_damage_to_object(moby,&vars->reaction.fade.timer,0) && vars->info.health<=0) {
        matrix_mul_vec3(&position,g_sweeper_bot_local_offset,moby->rot_rows);
        FastVecAdd(&position,&position,moby->position);
        PlayMobySound(2,0,moby);
        part_spawn_explosion_with_sparks(moby,&position,-1,0.333f,0);
        FastVecSub(&push_dir,moby->position,g_hero.motion.pos);
        push_dir.f[2]=0;
        vec_scale_to_length(&push_dir,&push_dir,0.10000001f);
        part_spawn_masked_debris(moby,31,g_effect_descriptor_default,3,6,3,6,255);
        if(g_hero.state.current==HERO_STATE_RIDE) {
            g_bot_hit_count++;
            if(g_bot_hit_count>=10 && !g_item_enabled_flags[ITEM_PLASMA_COIL]) {
                g_item_enabled_flags[ITEM_PLASMA_COIL]=1;
                snd_play_from_global_bank(1,0,0);
                value_set_entry_by_index_us2(0x1233,-1);
                g_bot_hit_flag=1;
            }
        }
        PlayMobySound(2,0,moby);
        sweeper_bot_mark_stream(moby);
        SetDeathBits_us2(moby,0,3);
        DeleteMoby(moby);
        return;
    }
    if(moby->in_view && fast_vec_dist(moby->position,g_camera_pose_buffer)<24) {
        moby_update_ground_check(moby);
        moby->shadow_range=22;
    }
    if(moby->behavior<3) weapon_select_aim_target(moby,vars->unk_294,0,0,16,0);
}
