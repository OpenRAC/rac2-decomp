#include "common.h"
#include "enums/text_id_jp.h"
#include "structs/camera.h"
#include "units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/animation.h"
#include "game/particles.h"
/* sweeper_bot_update_core_jp is a unit of its own: it reads level data through $gp (-G8) and its
   0x00000000FFFFFFFF sentinel needs the SN constant seed (addiu -1; dsrl32 0) selected by
   -Wa,--r5900-unsigned32-mask=sn (config/cflags.txt). The initialization stores are written
   in the order sched1 needs: stores whose value is reused later in the block come first. */
#include "pvars/endako_respawning_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/skill_point.h"

extern void msg_box_show_short_text_id_jp(int first, int second);
extern void SetDeathBits_jp(struct Moby *moby, int flags, int);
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
extern void part_spawn_masked_debris(void *,int,void *,float,float,float,float,u8);
extern void sweeper_bot_mark_stream(void *);
extern int weapon_select_aim_target(void *, int, float, float, void *, int);

/* Sets up the sweeper bot on its first frame and handles its death when it is hit. */
void sweeper_bot_update_core_jp(Moby *moby) {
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
        vars->reaction.bounce=0.4f; vars->move.turn_accel=PER_SEC(DEG(720)); vars->move.max_step_up=0.4f;
        vars->reaction.state=7; vars->info.weight=initial_mode;
        vars->move.turn_braking=PER_SEC(DEG(720));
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
            if(moby->next_seq) anim_start_blended(moby,0,0,0);
        }
        {
            float accel_unit = scale*PER_SEC_SQ(1);
            float speed_unit = scale*PER_SEC(1);
            float acceleration = g_sweeper_bot_rate_a*accel_unit;
            float max_speed = g_sweeper_bot_rate_b*speed_unit;
            float turn_acceleration = g_sweeper_bot_slow_rate*DEG_PER_SEC_SQ(1);
            float max_turn_speed = g_sweeper_bot_fast_rate*DEG_PER_SEC(1);
            vars->move.accel=acceleration;
            vars->move.braking=acceleration;
            vars->move.max_speed=max_speed;
            vars->move.turn_accel=turn_acceleration;
            vars->move.max_turn_speed=max_turn_speed;
            vars->move.turn_braking=turn_acceleration;
        }
    }
    if(moby_apply_damage_to_object(moby,&vars->reaction.fade.timer,0) && vars->info.health<=0) {
        matrix_mul_vec3(&hit_point,g_sweeper_bot_local_offset,moby->rot_rows);
        FastVecAdd(&hit_point,&hit_point,moby->position);
        PlayMobySound(2,0,moby);
        part_spawn_explosion_with_sparks(moby,&hit_point,-1,0.333f,0);
        FastVecSub(&push_direction,moby->position,g_hero.motion.pos);
        push_direction.f[2]=0;
        vec_scale_to_length(&push_direction,&push_direction,PER_SEC(6));
        part_spawn_masked_debris(moby,31,&g_zero_vector_l03,3,6,3,6,255);
        if(g_hero.state.current==HERO_STATE_RIDE) {
            g_bot_hit_count++;
            if(g_bot_hit_count>=10 && !g_skill_points[SKILL_POINT_OPERATE_HEAVY_MACHINERY]) {
                g_skill_points[SKILL_POINT_OPERATE_HEAVY_MACHINERY]=1;
                snd_play_from_global_bank(1,0,0);
                msg_box_show_short_text_id_jp(TEXT_YOU_GOT_A_SKILL_POINT,-1);
                g_scene_trigger_flag_l03=1;
            }
        }
        PlayMobySound(2,0,moby);
        sweeper_bot_mark_stream(moby);
        SetDeathBits_jp(moby,0,3);
        DeleteMoby(moby);
        return;
    }
    if(moby->in_view && fast_vec_dist(moby->position,(unsigned char *)g_camera_l03.pos)<24) {
        moby_update_ground_check(moby);
        moby->shadow_range=22;
    }
    if(moby->behavior<ENDAKO_BOT_WAS_HIT) weapon_select_aim_target(moby, vars->aim_target, 16, 0, 0, 0);
}
