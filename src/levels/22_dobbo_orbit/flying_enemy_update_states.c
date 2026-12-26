#include "common.h"
#include "structs/moby.h"
#include "pvars/flying_enemy.h"
typedef union { unsigned int q __attribute__((mode(TI))); float f[4]; } Vec;
extern void FastVecScale(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern int math_random_int_below(int);
extern void gravity_get_up_direction(void *,void *,int);
extern void moby_set_controller_speed_limits(void *,float,float,float,float);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended(void *,int,int,int);
extern int coll_test_point(void *,int,int,float);
extern int lane_pick_random_point_away_from_ship(void *,int,float);
extern void arena_push_point_out(void *,float);
extern float fast_vec_dist(void *,void *);
extern int moby_apply_damage_to_object(void *,void *,int);
extern void vec_negate_and_forward(void *,void *,int);
extern char *g_space_ship_owner_moby;
extern short g_space_ship_mode;
extern int g_flying_enemy_spawn_count, g_flying_enemy_spawn_blocked;
extern char g_flying_enemy_target_point[], g_flying_enemy_home_point[];
extern float g_enemy_random_scale;
extern int g_flyer_default_state __attribute__((sda));
extern char *g_collision_l22_hit __attribute__((section(".data")));
/* State machine of a flying enemy. It sets up its stats at the start, then picks where to spawn or respawn near the hero and starts its animations. */
void flying_enemy_update_states(Moby *obj) {
    Vec offset;
    int state = obj->state;
    FlyingEnemyVars *ctx = obj->pvars;
    if (state == 0) {
        obj->draw_dist=80; obj->update_dist=255; obj->flags|=MOBY_OWN_MATRIX;
        ctx->reaction.state=5; ctx->reaction.behavior=3;
        ctx->reaction.bounce=0.15f; ctx->reaction.radius=0.5f; ctx->reaction.height=0.5f;
        if (ctx->info.max_health==0) { ctx->info.max_health=1; ctx->info.health=1.0f; }
        ctx->move.flags|=5;
        ctx->move.arrive_distance=0.5f; ctx->move.clearance=-7.0f; ctx->move.radius=7.0f;
        ctx->move.max_step_up=0.4f; ctx->move.max_step_down=0.4f;
        ctx->move.max_slope=1.5707964897155762f;
        ctx->move.walk_angle=1.5533431768417358f;
        moby_set_controller_speed_limits(obj,0.006666666828095913f,0.20000001788139343f,0.0017453294713050127f,0.20943954586982727f);
        ctx->unk_288=0; ctx->unk_28C=1; obj->collision=0;
        obj->flags=(obj->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;
        moby_set_state(obj,1,4);
    } else if (state == 1) {
        if (!g_space_ship_owner_moby) goto finish;
        moby_set_state(obj,6,4);
        if (math_random_int_below(2)) {
            ctx->reaction.flags=0;
            obj->flags=(obj->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
            obj->collision=*(int *)((u8 *)((char *)obj->pclass) + 0x10);
            lane_pick_random_point_away_from_ship(obj->position,1,7.2f);
            if (coll_test_point(obj->position,1,0,3.0f) && *(short *)((u8 *)g_collision_l22_hit + 0xaa)==0xedd /* moby class 3805 */ && *(unsigned char *)((u8 *)g_collision_l22_hit + 0x20)!=6) {
                char *axis=(char *)obj+0xc0+16*math_random_int_below(2);
                float scale;
                if (math_random_int_below(2)) scale=g_enemy_random_scale;
                else scale=-g_enemy_random_scale;
                FastVecScale(&offset,axis,scale);
                FastVecAdd(obj->position,obj->position,&offset);
                arena_push_point_out(obj->position,7.2f);
            }
            qcopy(ctx->target,obj->position);
            ctx->unk_284=0;
            moby_set_state(obj,2,0);
            if (obj->next_seq!=1) anim_start_blended(obj,1,0,0);
        } else ctx->unk_284=state;
    } else if (g_space_ship_mode==2) {
        if ((*(unsigned short *)((u8 *)g_space_ship_owner_moby + 0x34)^1)&1) {
            float distance;
            if (state == 6) goto respawn;
            {
                distance=fast_vec_dist(g_flying_enemy_target_point,obj->position);
                if (obj->state!=6 && distance<55.0f) ctx->unk_288=g_space_ship_mode;
            }
            if (obj->state==6 || distance>55.0f) {
respawn:
                if (g_flying_enemy_spawn_count<16 && !g_flying_enemy_spawn_blocked) {
                    g_flying_enemy_spawn_count++;
                    ctx->reaction.flags=0;
                    obj->flags=(obj->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
                    obj->collision=*(int *)((u8 *)((char *)obj->pclass) + 0x10);
                    qcopy(obj->position,g_flying_enemy_home_point);
                    moby_set_state(obj,8,5);
                    g_flying_enemy_spawn_blocked=g_flyer_default_state;
                    ctx->unk_288=g_space_ship_mode;
                }
            }
        }
    }
finish:
    if (obj->state!=6) {
        obj->scale=*(float *)((u8 *)((char *)obj->pclass) + 0x24)*0.4f;
        moby_apply_damage_to_object(obj,&ctx->reaction.fade.timer,0);
        gravity_get_up_direction(obj->position,ctx->unk_290,0);
        vec_negate_and_forward(obj->rot_rows,ctx->unk_290,0);
    }
}
