#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "vector_math.h"

#include "pvars/swamp_monster_eye.h"
#include "structs/moby.h"
extern void swamp_monster_apply_damage_pal(u8 *);
extern void swamp_monster_release_timers(u8 *);
extern void anim_start_blended_pal(void *,int,int,int);
extern u8 *g_moby_pool_start_l01[] __attribute__((sda));
extern void swamp_monster_init_linked_body_part(u8 *);
extern void swamp_monster_spawn_splash_pal(u8 *, int, int, int);
extern LevelPath *g_paths_l01[];
extern float MobySpringTurn(void *,void *,float,float,float,float);
extern void SetDeathBits_pal(void *,int,int);

/* Steps the owner state, moving along its path and releasing expired objects.
 * Separate unit for the jump table and small-data entity-base access. */
void swamp_monster_eye_update_pal(Moby *moby)
{
    SwampMonsterEyeVars *vars = moby->pvars;
    float offset[4] __attribute__((aligned(16)));
    float pull[4] __attribute__((aligned(16)));
    float angle;
    swamp_monster_apply_damage_pal(moby);
    switch (moby->behavior) {
    case 0:
        swamp_monster_init_linked_body_part(moby);
        break;
    case 1:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->seq != 2 && !math_random_int_below(15)) {
                if (moby->next_seq != 2) anim_start_blended_pal(moby,2,0,10);
            } else if (moby->next_seq != 1) anim_start_blended_pal(moby,1,0,10);
        }
        if (vars->has_goal) {
            script_queue_keyed_request(vars->request_key_D0,vars->request_D8);
            if (moby->next_seq!=1) anim_start_blended_pal(moby,1,0,10);
            moby_set_state(moby,0,5);
        }
        break;
    case 2:
        if (!math_random_int_below(5)) swamp_monster_spawn_splash_pal(moby,3,10,1);
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby->flags &= ~MOBY_IS_TARGET;
            if (moby->next_seq) anim_start_blended_pal(moby,0,0,10);
            moby->anim_speed=0.0f;
            moby_set_state(moby,0,4);
        }
        break;
    case 3:
        if (!math_random_int_below(5)) swamp_monster_spawn_splash_pal(moby,3,10,1);
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby->flags |= MOBY_IS_TARGET;
            if (moby->next_seq!=1) anim_start_blended_pal(moby,1,0,10);
            moby_set_state(moby,0,5);
        }
        break;
    case 4:
        if (vars->has_goal>0) {
            moby->anim_speed=1.0f;
            if (moby->next_seq) anim_start_blended_pal(moby,0,0,10);
            moby_set_state(moby,0,3);
        }
        break;
    case 5:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->seq != 2 && !math_random_int_below(15)) {
                if (moby->next_seq != 2) anim_start_blended_pal(moby,2,0,10);
            } else if (moby->next_seq != 1) anim_start_blended_pal(moby,1,0,10);
        }
        {
            if (!vars->has_goal) qcopy(vars->goal,vars->start_position);
            FastVecSub(offset,vars->goal,moby->position);
            clamp_vector_length(offset,offset,0.060000002f);
            FastVecAdd(moby->position,moby->position,offset);
            angle=fast_arc_tan(vars->target_position[0]-moby->position[0],vars->target_position[1]-moby->position[1]);
            MobySpringTurn(moby,&vars->turn_velocity,angle,PAL_ACCEL(DEG_PER_SEC(4)),0.1f,PAL_SPEED(PER_SEC(DEG(360))));
            if (!vars->has_goal) {
                script_queue_keyed_request(vars->request_key_D4,vars->request_DC);
                moby->flags &= ~MOBY_IS_TARGET;
                if (moby->next_seq != 3) anim_start_blended_pal(moby,3,0,20);
                moby_set_state(moby,0,2);
            }
        }
        break;
    case 6:
        FastVecAdd(offset,moby->position,vars->push);
        if (point_in_path_xy(offset,(unsigned char *)g_paths_l01[vars->area_path]->points,g_paths_l01[vars->area_path]->count))
            qcopy(moby->position,offset);
        else {
            math_closest_point_on_polygon_edge(moby->position,offset,(unsigned char *)g_paths_l01[vars->area_path]->points,g_paths_l01[vars->area_path]->count);
            FastVecSub(pull,vars->start_position,moby->position);
            vec_scale_to_length(pull,pull,PAL_SPEED(PER_SEC(2)));
            FastVecAdd(moby->position,moby->position,pull);
        }
        angle=FastVecLength(vars->push)-0.0044f;
        if (angle<0.0f) angle=0.0f;
        vec_scale_to_length(vars->push,vars->push,angle);
        if (vars->info.health<=0.0f && !math_random_int_below(4)) swamp_monster_spawn_splash_pal(moby,3,10,1);
        if (moby->anim_flags&MOBY_ANIM_ENDED) {
            if (vars->info.health<=0.0f) {
                moby->flags &= ~MOBY_IS_TARGET;
                moby_set_state(moby,0,7);
            } else {
                moby->flags |= MOBY_IS_TARGET;
                if (moby->next_seq!=1) anim_start_blended_pal(moby,1,0,10);
                moby_set_state(moby,0,5);
            }
        }
        break;
    case 7:
        script_queue_keyed_request(vars->request_key_D4,vars->request_DC);
        if (vars->group!=-1) moby_set_byte_on_group(vars->group,1);
        SetDeathBits_pal(moby,0x200,3);
        if (vars->linked_index!=-1) DeleteMoby(g_moby_pool_start_l01[0]+(vars->linked_index<<8));
        vars->linked_index=-1;
        DeleteMoby(moby);
        return;
    }
    swamp_monster_release_timers(moby);
}
