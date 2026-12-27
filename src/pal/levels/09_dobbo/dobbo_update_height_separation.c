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
void dobbo_update_height_separation_pal(Moby *moby)
{
    DobboPathEnemyVars *state = moby->pvars;
    f32 probe_pos[4] __attribute__((aligned(16)));
    f32 push[4] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    Moby *target_moby;
    u16 *track_ids;
    Moby *other;
    f32 goal_height, cur_height, len, weight;
    f32 height;

    state->start_z = moby->position[2];
    if (moby->state != 9 && moby->state != 4) {
        height = state->height - PAL_SPEED(PER_SEC(2));
        state->height = height;
        qcopy(probe_pos, moby->position);
        probe_pos[2] = height + (g_dobbo_height_top_offset - g_dobbo_height_base_offset);
        target_moby = (void *)state->move.ground_moby;
        if (target_moby == 0 || (target_moby != g_hero.moby && target_moby->oclass != MOBY_CLASS_DOBBO_PATH_ENEMY &&
                       target_moby->pclass->type >= 11)) {
            goal_height = state->start_z + g_dobbo_height_base_offset;
            cur_height = state->height;
            if (cur_height < goal_height)
                state->height = cur_height + (goal_height - cur_height) * g_dobbo_height_blend_up;
        }
        goal_height = state->height_limit + g_dobbo_height_base_offset;
        cur_height = state->height;
        if (cur_height < goal_height)
            state->height = cur_height + (goal_height - cur_height) * g_dobbo_height_blend_up;
        if (moby->state >= 6 && moby->state <= 8) {
            goal_height = state->aim.moby->position[2] + g_dobbo_height_limit_offset;
            cur_height = state->height;
            if (cur_height < goal_height)
                state->height = cur_height + (goal_height - cur_height) * g_dobbo_height_blend_down;
        }
        moby->position[2] = state->height;
        qzero_nc(push);
        track_ids = g_moby_group_lists_l09[moby->group];
        for (;
             moby->group != MOBY_NO_GROUP && moby->group <= g_moby_group_count_l09 && track_ids != 0 &&
             ((track_ids != 0 && (s16)track_ids[-1] >= 0) || track_ids == g_moby_group_lists_l09[moby->group]);
             track_ids++) {
            other = &g_moby_pool_start_l09[*track_ids & 0x7FFF];
            if (other == 0)
                break;
            FastVecSub(delta, moby->position, other->position);
            len = FastVecLength(delta);
            if (len > g_dobbo_separation_range)
                len = g_dobbo_separation_range;
            else if (len < 0.0f)
                len = 0.0f;
            weight = 1.0f - len / g_dobbo_separation_range;
            math_square(weight);
            vec_scale_to_length(delta, delta, len * weight);
            FastVecAdd(push, push, delta);
        }
        FastVecAdd(moby->position, moby->position, push);
        moby_bob(moby, &state->bob_phase, &state->bob_offset, 0.1f, PAL_SPEED(DEG(5)), moby->position[2]);
        moby_wobble(moby, &state->wobble_phase, &state->wobble_turn, DEG(8), PAL_SPEED(PER_SEC(DEG(90))), PAL_SPEED(PER_SEC(DEG(90))));
    } else {
        state->height = moby->position[2];
    }
}
