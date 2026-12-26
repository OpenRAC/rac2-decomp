#include "common.h"
#include "pvars/arena_crowd.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern u8 *g_moby_l11_table;
extern int g_hero_l11_input_blocked;
extern int g_arena_progress_level;
extern int g_arena_crowd_slot_count __attribute__((sda));
extern float g_arena_crowd_level_low __attribute__((sda));
extern float g_arena_crowd_level_mid __attribute__((sda));
extern float g_arena_crowd_level_high __attribute__((sda));
extern float g_arena_crowd_facing_tolerance __attribute__((sda));
extern int moby_is_state_at_least_2(u8 *);
extern int fast_bsphere_check(float *, float);
extern void moby_start_idle_anim_variant(u8 *);
extern int flag_set_first_pending(u8 *);
extern int math_random_int_below(int);
extern void anim_start_blended(u8 *, int, int, int);
extern void moby_set_state(u8 *, int, int);
extern u8 *arena_get_center_point(u8 *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern float FastAddRotations(float, float);

/* Updates an arena crowd member (moby class 4718): it switches between idle, cheering and clapping as the crowd excitement rises and falls. */
void arena_crowd_update(Moby *object) {
    float bounds[4];
    float center[4];
    ArenaCrowdVars *state = object->pvars;
    Moby *target;
    float level, angle, heading, delta;
    int animation;
    if (!moby_is_state_at_least_2(g_moby_l11_table + state->watched_moby * 0x100)) return;
    *(VecQuad *)center = 0;
    center[0] = object->position[0];
    center[1] = object->position[1];
    center[2] = object->position[2];
    center[3] = 5.0f;
    *(VecQuad *)bounds = *(VecQuad *)center;
    if (fast_bsphere_check(bounds, 255.0f) <= 0 || g_hero_l11_input_blocked) {
        object->draw_dist = 0;
        return;
    }
    object->draw_dist = 255;
    moby_start_idle_anim_variant(object);
    target = (u8 *)(state->watched_moby * 0x100 + (int)g_moby_l11_table);
    level = *(float *)(target->pvars + 0x14C);
    switch (object->state) {
    case 1:
        if (flag_set_first_pending(object) && object->next_seq != math_random_int_below(2)) {
            animation = math_random_int_below(2);
            anim_start_blended(object, animation, 0, 10);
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
                anim_start_blended(object, animation + 2, 0, 10);
            }
            return;
        }
        if (level < g_arena_crowd_level_mid && !math_random_int_below(60)) moby_set_state(object, 1, -1);
        break;
    case 3:
        angle = ((float)(g_arena_progress_level % g_arena_crowd_slot_count) * -6.2831855f) / (float)g_arena_crowd_slot_count + 3.1415927f;
        delta = object->position[0] - *(float *)arena_get_center_point(target);
        target = arena_get_center_point(g_moby_l11_table + state->watched_moby * 0x100);
        heading = fast_arc_tan(delta, object->position[1] - target->bsphere[1]);
        if (FastDiffRots(heading, angle) < g_arena_crowd_facing_tolerance ||
            FastDiffRots(heading, FastAddRotations(angle, 3.1415927f)) < g_arena_crowd_facing_tolerance) {
            if (object->next_seq != 4) anim_start_blended(object, 4, 0, 10);
        } else if ((object->anim_flags & MOBY_ANIM_ENDED) && object->next_seq != math_random_int_below(2)) {
            animation = math_random_int_below(2);
            anim_start_blended(object, animation, 0, 10);
        }
        if (level > g_arena_crowd_level_mid && !math_random_int_below(60)) moby_set_state(object, 1, -1);
        break;
    }
}
