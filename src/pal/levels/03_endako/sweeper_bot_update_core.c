#include "common.h"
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
   msg_box_show_short_text_id becomes value_set_entry_by_index_pal; SetDeathBits becomes SetDeathBits_pal. */
#include "pvars/endako_respawning_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"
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
extern u8 g_item_enabled_flags[] MACRO_ADDR;
extern void anim_start_blended_pal(void *,int,int,int);
extern int moby_apply_damage_to_object_pal(void *,void *,int);
extern void part_spawn_explosion_with_sparks_pal(void *,void *,int,float,float);
extern void part_spawn_masked_debris_pal(void *,int,void *,float,float,float,float,u8);
extern void value_set_entry_by_index_pal(int,int);
extern void sweeper_bot_mark_stream(void *);
extern void SetDeathBits_pal(void *,int,int);
extern int weapon_select_aim_target(void *,int,void *,int,float,float);

/* Sweeper bot core update: sets the bot up on its first frame, then explodes it when hit (sparks, hit counter, skill point after ten hits) (PAL). */
void sweeper_bot_update_core_pal(Moby *moby) {
    EndakoRespawningEnemyVars *state=moby->pvars;
    float scale;
    Vec4 vec_a,vec_b;
    if(moby->state==0) {
        if(state->is_fast) {
            scale=g_sweeper_bot_speed_fast;
            state->info.health=1;
            state->info.max_health=1;
        } else scale=g_sweeper_bot_speed_slow;
        moby->scale=moby->pclass->scale*scale;
        state->info.look_range=FloatToInt(20);
        state->info.look_height=FloatToInt(6);
        if(state->path==-1) {
            DeleteMoby(moby);
            return;
        }
        { s32 initial_mode = 3;
        state->has_noticed=0; state->reaction.behavior=initial_mode;
        state->reaction.height=state->reaction.radius=0.5f;
        state->reaction.bounce=0.4f; state->move.turn_accel=PAL_SPEED(PER_SEC(DEG(720))); state->move.max_step_up=0.4f;
        state->reaction.state=7; state->info.weight=initial_mode;
        state->move.turn_braking=PAL_SPEED(PER_SEC(DEG(720)));
        state->move.arrive_distance=scale*0.05f;
        state->move.clearance=scale*0.25f;
        state->move.radius=scale*0.5f;
        state->move.max_step_down=0.4f;
        state->move.max_slope=DEG(45);
        state->move.walk_angle=DEG(30);
        state->move.area_path=state->path;
        qcopy(state->home,moby->position); }
        if(*(u64 *)&state->home_cuboid!=0xffffffffULL) {
            moby_set_state(moby,8,4);
            moby->collision=0;
            moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;
        } else {
            moby_set_state(moby,1,0);
            if(moby->next_seq) anim_start_blended_pal(moby,0,0,0);
        }
        {
            float base_rate_small = scale*PAL_ACCEL(PER_SEC_SQ(1));
            float base_rate_large = scale*PAL_SPEED(PER_SEC(1));
            float rate_a = g_sweeper_bot_rate_a*base_rate_small;
            float rate_b = g_sweeper_bot_rate_b*base_rate_large;
            float slow_turn = g_sweeper_bot_slow_rate*PAL_ACCEL(DEG_PER_SEC_SQ(1));
            float fast_turn = g_sweeper_bot_fast_rate*PAL_SPEED(DEG_PER_SEC(1));
            state->move.accel=rate_a;
            state->move.braking=rate_a;
            state->move.max_speed=rate_b;
            state->move.turn_accel=slow_turn;
            state->move.max_turn_speed=fast_turn;
            state->move.turn_braking=slow_turn;
        }
    }
    if(moby_apply_damage_to_object_pal(moby,&state->reaction.fade.timer,0) && state->info.health<=0) {
        matrix_mul_vec3(&vec_a,g_sweeper_bot_local_offset,moby->rot_rows);
        FastVecAdd(&vec_a,&vec_a,moby->position);
        PlayMobySound(2,0,moby);
        part_spawn_explosion_with_sparks_pal(moby,&vec_a,-1,0.333f,0);
        FastVecSub(&vec_b,moby->position,g_hero.motion.pos);
        vec_b.f[2]=0;
        vec_scale_to_length(&vec_b,&vec_b,0.120000005f);
        part_spawn_masked_debris_pal(moby,31,&g_zero_vector_l03,3,6,3,6,255);
        if(g_hero.state.current==HERO_STATE_RIDE) {
            g_bot_hit_count++;
            if(g_bot_hit_count>=10 && !g_item_enabled_flags[ITEM_PLASMA_COIL]) {
                g_item_enabled_flags[ITEM_PLASMA_COIL]=1;
                snd_play_from_global_bank(1,0,0);
                value_set_entry_by_index_pal(0x1233,-1);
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
    if(moby->behavior<3) weapon_select_aim_target(moby,state->aim_target,0,0,16,0);
}
