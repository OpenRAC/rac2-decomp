#include "common.h"
#include "structs/path.h"
#include "units.h"
#include "pvars/swamp_monster_eye.h"
#include "structs/moby.h"
#include "pvars/swamp_monster.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/gameplay.h"

extern void SetDeathBits_kr(struct Moby *moby, int flags, int);
extern void swamp_monster_apply_damage_kr(u8 *);
extern void swamp_monster_release_timers(u8 *);
extern u8 *g_moby_pool_start_l01[] __attribute__((sda));
extern void swamp_monster_init_linked_body_part(u8 *);
extern void swamp_monster_spawn_splash(u8 *, int, int, int);
extern LevelPath *g_paths_l01[];
extern float MobySpringTurn(void *, float, void *, float, float, float);

/* Steps the owner state, moving along its path and releasing expired objects.
 * Separate unit for the jump table and small-data entity-base access. */
/* Updates the Swamp Monster I eye. It moves, plays its animations and is removed when it is finished. */
void swamp_monster_eye_update_kr(Moby *moby)
{
    SwampMonsterEyeVars *state = moby->pvars;
    float offset[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    float value;
    swamp_monster_apply_damage_kr(moby);
    switch (moby->behavior) {
    case SWAMP_EYE_STARTS:
        swamp_monster_init_linked_body_part(moby);
        break;
    case SWAMP_EYE_WAITS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->seq != 2 && !math_random_int_below(15)) {
                if (moby->next_seq != 2) anim_start_blended(moby,2,0,10);
            } else if (moby->next_seq != 1) anim_start_blended(moby,1,0,10);
        }
        if (state->has_goal) {
            script_queue_keyed_request(state->request_key_D0,state->request_D8);
            if (moby->next_seq!=1) anim_start_blended(moby,1,0,10);
            moby_set_state(moby,0,SWAMP_EYE_WATCHES);
        }
        break;
    case SWAMP_EYE_GOES_DOWN:
        if (!math_random_int_below(5)) swamp_monster_spawn_splash(moby,3,10,1);
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby->flags &= ~MOBY_IS_TARGET;
            if (moby->next_seq) anim_start_blended(moby,0,0,10);
            moby->anim_speed=0.0f;
            moby_set_state(moby,0,SWAMP_EYE_IS_UNDER_WATER);
        }
        break;
    case SWAMP_EYE_COMES_UP:
        if (!math_random_int_below(5)) swamp_monster_spawn_splash(moby,3,10,1);
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby->flags |= MOBY_IS_TARGET;
            if (moby->next_seq!=1) anim_start_blended(moby,1,0,10);
            moby_set_state(moby,0,SWAMP_EYE_WATCHES);
        }
        break;
    case SWAMP_EYE_IS_UNDER_WATER:
        if (state->has_goal>0) {
            moby->anim_speed=1.0f;
            if (moby->next_seq) anim_start_blended(moby,0,0,10);
            moby_set_state(moby,0,SWAMP_EYE_COMES_UP);
        }
        break;
    case SWAMP_EYE_WATCHES:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->seq != 2 && !math_random_int_below(15)) {
                if (moby->next_seq != 2) anim_start_blended(moby,2,0,10);
            } else if (moby->next_seq != 1) anim_start_blended(moby,1,0,10);
        }
        {
            if (!state->has_goal) qcopy(state->goal,state->start_position);
            FastVecSub(offset,state->goal,moby->position);
            clamp_vector_length(offset,offset,PER_SEC(3));
            FastVecAdd(moby->position,moby->position,offset);
            value=fast_arc_tan(state->target_position[0]-moby->position[0],state->target_position[1]-moby->position[1]);
            MobySpringTurn(moby, value, &state->turn_velocity, DEG_PER_SEC(4), 0.1f, PER_SEC(DEG(360)));
            if (!state->has_goal) {
                script_queue_keyed_request(state->request_key_D4,state->request_DC);
                moby->flags &= ~MOBY_IS_TARGET;
                if (moby->next_seq != 3) anim_start_blended(moby,3,0,20);
                moby_set_state(moby,0,SWAMP_EYE_GOES_DOWN);
            }
        }
        break;
    case SWAMP_EYE_IS_HIT:
        FastVecAdd(offset,moby->position,state->push);
        if (point_in_path_xy(offset,(unsigned char *)g_paths_l01[state->area_path]->points,g_paths_l01[state->area_path]->count))
            qcopy(moby->position,offset);
        else {
            math_closest_point_on_polygon_edge(moby->position,offset,(unsigned char *)g_paths_l01[state->area_path]->points,g_paths_l01[state->area_path]->count);
            FastVecSub(step,state->start_position,moby->position);
            vec_scale_to_length(step,step,PER_SEC(2));
            FastVecAdd(moby->position,moby->position,step);
        }
        value=FastVecLength(state->push)-PER_SEC_SQ(11);
        if (value<0.0f) value=0.0f;
        vec_scale_to_length(state->push,state->push,value);
        if (state->info.health<=0.0f && !math_random_int_below(4)) swamp_monster_spawn_splash(moby,3,10,1);
        if (moby->anim_flags&MOBY_ANIM_ENDED) {
            if (state->info.health<=0.0f) {
                moby->flags &= ~MOBY_IS_TARGET;
                moby_set_state(moby,0,SWAMP_EYE_DIES);
            } else {
                moby->flags |= MOBY_IS_TARGET;
                if (moby->next_seq!=1) anim_start_blended(moby,1,0,10);
                moby_set_state(moby,0,SWAMP_EYE_WATCHES);
            }
        }
        break;
    case SWAMP_EYE_DIES:
        script_queue_keyed_request(state->request_key_D4,state->request_DC);
        if (state->group!=-1) moby_set_group_command(state->group,1);
        SetDeathBits_kr(moby,0x200,3);
        if (state->linked_index!=-1) DeleteMoby(g_moby_pool_start_l01[0]+(state->linked_index<<8));
        state->linked_index=-1;
        DeleteMoby(moby);
        return;
    }
    swamp_monster_release_timers(moby);
}
