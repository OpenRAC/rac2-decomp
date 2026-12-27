#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
/* dobbo_update_height_separation_pal, the PAL copy of dobbo_update_height_separation: the same delta, where 0.033333335f becomes
   0.040000003f; 0.087266475f becomes 0.10471977f; 0.026179943f becomes 0.031415932f. */
#include "moby_classes.h"
#include "pvars/dobbo_path_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern s32 g_moby_group_count_l09 __attribute__((sda));
extern Moby *g_moby_pool_start_l09 MACRO_ADDR;
extern u16 *g_moby_group_lists_l09[];

extern f32 g_dobbo_height_limit_offset __attribute__((sda));
extern f32 g_dobbo_height_base_offset __attribute__((sda));
extern f32 g_dobbo_height_top_offset __attribute__((sda));
extern f32 g_dobbo_height_blend_up __attribute__((sda));
extern f32 g_dobbo_height_blend_down __attribute__((sda));
extern f32 g_dobbo_separation_range __attribute__((sda));


/* Keeps the object at a smooth height above the ground and pushes it away from others in its group (PAL: 50 Hz rates). */
void dobbo_update_height_separation_pal(Moby *obj)
{
    DobboPathEnemyVars *state = obj->pvars;
    f32 origin[4] __attribute__((aligned(16)));
    f32 push_sum[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    Moby *ground;
    u16 *group_list;
    Moby *neighbor;
    f32 limit, current, len, weight;
    f32 height;

    state->start_z = obj->position[2];
    if (obj->state != DOBBO_PATH_ENEMY_IS_HIT && obj->state != DOBBO_PATH_ENEMY_NOTICES) {
        height = state->height - PAL_SPEED(PER_SEC(2));
        state->height = height;
        qcopy(origin, obj->position);
        origin[2] = height + (g_dobbo_height_top_offset - g_dobbo_height_base_offset);
        ground = (void *)state->move.ground_moby;
        if (ground == 0 || (ground != g_hero.moby && ground->oclass != MOBY_CLASS_DOBBO_PATH_ENEMY &&
                       ground->pclass->type >= 11)) {
            limit = state->start_z + g_dobbo_height_base_offset;
            current = state->height;
            if (current < limit)
                state->height = current + (limit - current) * g_dobbo_height_blend_up;
        }
        limit = state->height_limit + g_dobbo_height_base_offset;
        current = state->height;
        if (current < limit)
            state->height = current + (limit - current) * g_dobbo_height_blend_up;
        if (obj->state >= DOBBO_PATH_ENEMY_STARTS_FLIGHT && obj->state <= DOBBO_PATH_ENEMY_ENDS_FLIGHT) {
            limit = state->aim.moby->position[2] + g_dobbo_height_limit_offset;
            current = state->height;
            if (current < limit)
                state->height = current + (limit - current) * g_dobbo_height_blend_down;
        }
        obj->position[2] = state->height;
        qzero_nc(push_sum);
        group_list = g_moby_group_lists_l09[obj->group];
        for (;
             obj->group != MOBY_NO_GROUP && obj->group <= g_moby_group_count_l09 && group_list != 0 &&
             ((group_list != 0 && (s16)group_list[-1] >= 0) || group_list == g_moby_group_lists_l09[obj->group]);
             group_list++) {
            neighbor = &g_moby_pool_start_l09[*group_list & 0x7FFF];
            if (neighbor == 0)
                break;
            FastVecSub(offset, obj->position, neighbor->position);
            len = FastVecLength(offset);
            if (len > g_dobbo_separation_range)
                len = g_dobbo_separation_range;
            else if (len < 0.0f)
                len = 0.0f;
            weight = 1.0f - len / g_dobbo_separation_range;
            math_square(weight);
            vec_scale_to_length(offset, offset, len * weight);
            FastVecAdd(push_sum, push_sum, offset);
        }
        FastVecAdd(obj->position, obj->position, push_sum);
        moby_bob(obj, &state->bob_phase, &state->bob_offset, 0.1f, PAL_SPEED(DEG(5)), obj->position[2]);
        moby_wobble(obj, &state->wobble_phase, &state->wobble_turn, DEG(8), PAL_SPEED(PER_SEC(DEG(90))), PAL_SPEED(PER_SEC(DEG(90))));
    } else {
        state->height = obj->position[2];
    }
}
