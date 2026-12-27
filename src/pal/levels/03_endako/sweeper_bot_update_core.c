#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
/* sweeper_bot_update_core_pal, the PAL copy of sweeper_bot_update_core: the same C, where 0.20943955f becomes
   0.25132746f; anim_start_blended becomes anim_start_blended_pal; 0.00027777778f becomes 0.00040000002f;
   0.016666668f becomes 0.020000001f; 4.8481375e-6f becomes 6.981318e - 06f; 0.00029088825f
   becomes 0.0003490659f; moby_apply_damage_to_object becomes moby_apply_damage_to_object_pal; part_spawn_explosion_with_sparks becomes
   part_spawn_explosion_with_sparks_pal; 0.10000001f becomes 0.120000005f; part_spawn_masked_debris becomes part_spawn_masked_debris_pal;
   msg_box_show_short_text_id becomes msg_box_show_short_text_id_pal; SetDeathBits becomes SetDeathBits_pal. */
#include "pvars/endako_respawning_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/skill_point.h"
extern float g_sweeper_bot_speed_fast __attribute__((sda));
extern float g_sweeper_bot_speed_slow __attribute__((sda));
extern float g_sweeper_bot_rate_a __attribute__((sda));
extern float g_sweeper_bot_rate_b __attribute__((sda));
extern float g_sweeper_bot_slow_rate __attribute__((sda));
extern float g_sweeper_bot_fast_rate __attribute__((sda));
extern float g_sweeper_bot_local_offset[4] SDATA(D_L03_001B1BB0) __attribute__((sda));
extern CameraSystem g_camera_l03;
extern Vec4 g_zero_vector_l03 MACRO_ADDR;
extern int g_bot_hit_count, g_bot_unused_word, g_scene_trigger_flag_l03;
extern u8 g_skill_points[] MACRO_ADDR;
extern void anim_start_blended_pal(void *,int,int,int);
extern int moby_apply_damage_to_object_pal(void *,void *,int);
extern void part_spawn_explosion_with_sparks_pal(void *,void *,int,float,float);
extern void part_spawn_masked_debris_pal(void *,int,void *,float,float,float,float,u8);
extern void msg_box_show_short_text_id_pal(int,int);
extern void sweeper_bot_mark_stream(void *);
extern void SetDeathBits_pal(void *,int,int);
extern int weapon_select_aim_target(void *,int,void *,int,float,float);

/* Sweeper bot core update: sets the bot up on its first frame, then explodes it when hit (sparks, hit counter, skill point after ten hits) (PAL). */
void sweeper_bot_update_core_pal(Moby *moby) {
    EndakoRespawningEnemyVars *vars=moby->pvars;
    float scale;
    Vec4 hit_point,push_direction;
    if(moby->state==0) {
        if(vars->is_fast) {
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
        { s32 initial_mode = 3;
        vars->has_noticed=0; vars->reaction.behavior=initial_mode;
        vars->reaction.height=vars->reaction.radius=0.5f;
        vars->reaction.bounce=0.4f; vars->move.turn_accel=PAL_SPEED(PER_SEC(DEG(720))); vars->move.max_step_up=0.4f;
        vars->reaction.state=7; vars->info.weight=initial_mode;
        vars->move.turn_braking=PAL_SPEED(PER_SEC(DEG(720)));
        vars->move.arrive_distance=scale*0.05f;
        vars->move.clearance=scale*0.25f;
        vars->move.radius=scale*0.5f;
        vars->move.max_step_down=0.4f;
        vars->move.max_slope=DEG(45);
        vars->move.walk_angle=DEG(30);
        vars->move.area_path=vars->path;
        qcopy(vars->home,moby->position); }
        if(*(u64 *)&vars->home_cuboid!=0xffffffffULL) {
            moby_set_state(moby,ENDAKO_BOT_LANDS,ENDAKO_BOT_IS_BROKEN);
            moby->collision=0;
            moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;
        } else {
            moby_set_state(moby,ENDAKO_BOT_WALKS,ENDAKO_BOT_IS_CALM);
            if(moby->next_seq) anim_start_blended_pal(moby,0,0,0);
        }
        {
            float base_rate_small = scale*PAL_ACCEL(PER_SEC_SQ(1));
            float base_rate_large = scale*PAL_SPEED(PER_SEC(1));
            float acceleration = g_sweeper_bot_rate_a*base_rate_small;
            float rate_b = g_sweeper_bot_rate_b*base_rate_large;
            float turn_acceleration = g_sweeper_bot_slow_rate*PAL_ACCEL(DEG_PER_SEC_SQ(1));
            float fast_turn = g_sweeper_bot_fast_rate*PAL_SPEED(DEG_PER_SEC(1));
            vars->move.accel=acceleration;
            vars->move.braking=acceleration;
            vars->move.max_speed=rate_b;
            vars->move.turn_accel=turn_acceleration;
            vars->move.max_turn_speed=fast_turn;
            vars->move.turn_braking=turn_acceleration;
        }
    }
    if(moby_apply_damage_to_object_pal(moby,&vars->reaction.fade.timer,0) && vars->info.health<=0) {
        matrix_mul_vec3(&hit_point,g_sweeper_bot_local_offset,moby->rot_rows);
        FastVecAdd(&hit_point,&hit_point,moby->position);
        PlayMobySound(2,0,moby);
        part_spawn_explosion_with_sparks_pal(moby,&hit_point,-1,0.333f,0);
        FastVecSub(&push_direction,moby->position,g_hero.motion.pos);
        push_direction.f[2]=0;
        vec_scale_to_length(&push_direction,&push_direction,0.120000005f);
        part_spawn_masked_debris_pal(moby,31,&g_zero_vector_l03,3,6,3,6,255);
        if(g_hero.state.current==HERO_STATE_RIDE) {
            g_bot_hit_count++;
            if(g_bot_hit_count>=10 && !g_skill_points[SKILL_POINT_OPERATE_HEAVY_MACHINERY]) {
                g_skill_points[SKILL_POINT_OPERATE_HEAVY_MACHINERY]=1;
                snd_play_from_global_bank(1,0,0);
                msg_box_show_short_text_id_pal(TEXT_YOU_GOT_A_SKILL_POINT,-1);
                g_scene_trigger_flag_l03=1;
            }
        }
        PlayMobySound(2,0,moby);
        sweeper_bot_mark_stream(moby);
        SetDeathBits_pal(moby,0,3);
        DeleteMoby(moby);
        return;
    }
    if(moby->in_view && fast_vec_dist(moby->position,(unsigned char *)g_camera_l03.pos)<24) {
        moby_update_ground_check(moby);
        moby->shadow_range=22;
    }
    if(moby->behavior<ENDAKO_BOT_WAS_HIT) weapon_select_aim_target(moby,vars->aim_target,0,0,16,0);
}
