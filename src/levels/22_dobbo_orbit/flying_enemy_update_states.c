#include "common.h"
#include "units.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "pvars/flying_enemy.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/vehicles.h"
extern char *g_space_ship_owner_moby;
extern short g_space_ship_mode;
extern int g_flying_enemy_spawn_count, g_flying_enemy_spawn_blocked;
extern char g_flying_enemy_target_point[], g_flying_enemy_home_point[];
extern float g_enemy_random_scale;
extern int g_flyer_default_state __attribute__((sda));
extern char *g_collision_hit_l22 __attribute__((section(".data")));
/* State machine of a flying enemy. It sets up its stats at the start, then picks where to spawn or respawn near the hero and starts its animations. */
void flying_enemy_update_states(Moby *obj) {
    Vec4 offset;
    int state = obj->state;
    FlyingEnemyVars *ctx = obj->pvars;
    if (state == 0) {
        obj->draw_dist=80; obj->update_dist=255; obj->flags|=MOBY_OWN_MATRIX;
        ctx->reaction.state=FLYING_ENEMY_IS_HIT; ctx->reaction.behavior=3;
        ctx->reaction.bounce=0.15f; ctx->reaction.radius=0.5f; ctx->reaction.height=0.5f;
        if (ctx->info.max_health==0) { ctx->info.max_health=1; ctx->info.health=1.0f; }
        ctx->move.flags|=5;
        ctx->move.arrive_distance=0.5f; ctx->move.clearance=-7.0f; ctx->move.radius=7.0f;
        ctx->move.max_step_up=0.4f; ctx->move.max_step_down=0.4f;
        ctx->move.max_slope=DEG(90);
        ctx->move.walk_angle=DEG(89);
        moby_set_controller_speed_limits(obj,0.006666667f,PER_SEC(12),DEG_PER_SEC(6),PER_SEC(DEG(720)));
        ctx->ship_mode=0; ctx->has_crashed=1; obj->collision=0;
        obj->flags=(obj->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;
        moby_set_state(obj,FLYING_ENEMY_STARTS,4);
    } else if (state == 1) {
        if (g_space_ship_owner_moby) {
            moby_set_state(obj,FLYING_ENEMY_IS_OFF,4);
            if (math_random_int_below(2)) {
                ctx->reaction.flags=0;
                obj->flags=(obj->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
                obj->collision=obj->pclass->collision;
                lane_pick_random_point_away_from_ship(obj->position,1,7.2f);
                if (coll_test_point(obj->position,1,0,3.0f) && *(short *)((u8 *)g_collision_hit_l22 + 0xaa)==MOBY_CLASS_FLYING_ENEMY_3 && *(unsigned char *)((u8 *)g_collision_hit_l22 + 0x20)!=6) {
                    char *axis=(char *)obj+0xc0+16*math_random_int_below(2);
                    float scale;
                    if (math_random_int_below(2)) scale=g_enemy_random_scale;
                    else scale=-g_enemy_random_scale;
                    FastVecScale(&offset,axis,scale);
                    FastVecAdd(obj->position,obj->position,&offset);
                    arena_push_point_out(obj->position,7.2f);
                }
                qcopy(ctx->target,obj->position);
                ctx->mode=0;
                moby_set_state(obj,FLYING_ENEMY_PATROLS,FLYING_ENEMY_IS_CALM);
                if (obj->next_seq!=1) anim_start_blended(obj,1,0,0);
            } else ctx->mode=state;
        }
    } else if (g_space_ship_mode==2) {
        if ((((Moby *)g_space_ship_owner_moby)->flags^1)&1) {
            float distance;
            if (state == 6) goto respawn;
            {
                distance=fast_vec_dist(g_flying_enemy_target_point,obj->position);
                if (obj->state!=FLYING_ENEMY_IS_OFF && distance<55.0f) ctx->ship_mode=g_space_ship_mode;
            }
            if (obj->state==FLYING_ENEMY_IS_OFF || distance>55.0f) {
respawn:
                if (g_flying_enemy_spawn_count<16 && !g_flying_enemy_spawn_blocked) {
                    g_flying_enemy_spawn_count++;
                    ctx->reaction.flags=0;
                    obj->flags=(obj->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
                    obj->collision=obj->pclass->collision;
                    qcopy(obj->position,g_flying_enemy_home_point);
                    moby_set_state(obj,FLYING_ENEMY_APPEARS,5);
                    g_flying_enemy_spawn_blocked=g_flyer_default_state;
                    ctx->ship_mode=g_space_ship_mode;
                }
            }
        }
    }
    if (obj->state!=FLYING_ENEMY_IS_OFF) {
        obj->scale=obj->pclass->scale*0.4f;
        moby_apply_damage_to_object(obj,&ctx->reaction.fade.timer,0);
        gravity_get_up_direction(obj->position,ctx->up,0);
        vec_negate_and_forward(obj->rot_rows,ctx->up,0);
    }
}
