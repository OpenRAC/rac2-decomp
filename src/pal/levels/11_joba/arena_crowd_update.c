#include "common.h"
#include "units.h"
#include "pvars/arena_crowd.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/moby.h"

extern Moby *g_moby_pool_start_l11;
extern int g_hollow_world_l11;
extern int g_level_frame_count_l11;
extern int g_arena_crowd_slot_count __attribute__((sda));
extern float g_arena_crowd_level_low __attribute__((sda));
extern float g_arena_crowd_level_mid __attribute__((sda));
extern float g_arena_crowd_level_high __attribute__((sda));
extern float g_arena_crowd_facing_tolerance __attribute__((sda));
extern void moby_start_idle_anim_variant_pal(u8 *);
extern void anim_start_blended_pal(u8 *, int, int, int);
extern u8 *arena_get_center_point(u8 *);

/* Updates an arena crowd member (moby class 4718): it switches between idle, cheering and clapping as the crowd excitement rises and falls (PAL version). */
void arena_crowd_update_pal(Moby *object) {
    float bounds[4];
    float center[4];
    ArenaCrowdVars *vars = object->pvars;
    Moby *target;
    float level, angle, heading, delta;
    int animation;
    if (!moby_is_state_at_least_2(&g_moby_pool_start_l11[vars->watched_moby])) return;
    *(VecQuad *)center = 0;
    center[0] = object->position[0];
    center[1] = object->position[1];
    center[2] = object->position[2];
    center[3] = 5.0f;
    vec_copy(bounds, center);
    if (fast_bsphere_check(bounds, 255.0f) <= 0 || g_hollow_world_l11) {
        object->draw_dist = 0;
        return;
    }
    object->draw_dist = 255;
    moby_start_idle_anim_variant_pal(object);
    target = (u8 *)(vars->watched_moby * 0x100 + (int)g_moby_pool_start_l11);
    level = *(float *)(target->pvars + 0x14C);
    switch (object->state) {
    case 1:
        if (flag_set_first_pending(object) && object->next_seq != math_random_int_below(2)) {
            animation = math_random_int_below(2);
            anim_start_blended_pal(object, animation, 0, 8);
        }
        if (level > g_arena_crowd_level_high && !math_random_int_below(60)) {
            moby_set_state(object, 2, -1);
        } else if (level < g_arena_crowd_level_low && !math_random_int_below(60)) {
            moby_set_state(object, 3, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(object)) {
            if (object->next_seq != math_random_int_below(2) + 2) {
                animation = math_random_int_below(2);
                anim_start_blended_pal(object, animation + 2, 0, 8);
            }
            return;
        }
        if (level < g_arena_crowd_level_mid && !math_random_int_below(60)) moby_set_state(object, 1, -1);
        break;
    case 3:
        angle = ((float)(g_level_frame_count_l11 % g_arena_crowd_slot_count) * -(2 * PI)) / (float)g_arena_crowd_slot_count + PI;
        delta = object->position[0] - *(float *)arena_get_center_point(target);
        target = arena_get_center_point(&g_moby_pool_start_l11[vars->watched_moby]);
        heading = fast_arc_tan(delta, object->position[1] - target->bsphere[1]);
        if (FastDiffRots(heading, angle) < g_arena_crowd_facing_tolerance ||
            FastDiffRots(heading, FastAddRotations(angle, PI)) < g_arena_crowd_facing_tolerance) {
            if (object->next_seq != 4) anim_start_blended_pal(object, 4, 0, 8);
        } else if ((object->anim_flags & MOBY_ANIM_ENDED) && object->next_seq != math_random_int_below(2)) {
            animation = math_random_int_below(2);
            anim_start_blended_pal(object, animation, 0, 8);
        }
        if (level > g_arena_crowd_level_mid && !math_random_int_below(60)) moby_set_state(object, 1, -1);
        break;
    }
}
