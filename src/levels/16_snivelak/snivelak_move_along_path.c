#include "common.h"
#include "structs/path.h"
#include "units.h"
#include "pvars/snivelak.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"

extern LevelPath *g_paths_l16[];
extern float g_snivelak_path_move_speed __attribute__((sda));
/* The callee explicitly returns the updated rate (or angular difference) in f0. */
extern float math_approach_target_with_direction_mode(float *, float, float *, float, float, float, int);
/* EE EABI uses independent GPR/FP argument banks. This interleaving preserves
 * object, bone, mode, first, second, third in a0-a3/t0-t1 and x, y, z in f12-f14.
 * Native ports must reconcile this declaration with the canonical callee API. */
extern int coll_test_hit_at_bone(void *, float, int, int, float, float, int, int, int);
extern void snivelak_pick_next_path_segment(u8 *);

/* Walks the boss toward its next path point at a smooth speed, turns it to face the way it walks and updates the path points when it arrives. */
void snivelak_move_along_path(Moby *moby, float dt)
{
    float point[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    SnivelakVars *state = moby->pvars;
    LevelPath *path = g_paths_l16[state->path];
    int finalPoint = 1;
    float distance, heading;
    float *orientation;
    moby->anim_speed = state->path_speed * 3.0f;
    *(float *)((state->body) + 0x48) = moby->anim_speed;
    if (state->previous_220 == state->next_target && state->previous_224 == state->neighbor_1F8) {
        qcopy(point, state->point);
    } else {
        int previous = state->previous_22C;
        if (previous == state->previous_220 || previous == state->previous_224 ||
            state->neighbor_228 != state->previous_220 || state->neighbor_228 != state->previous_224) snivelak_pick_next_path_segment(moby);
        qcopy(point, ((unsigned char *)&path->points[state->neighbor_228]));
        finalPoint = 0;
    }
    orientation = &moby->rot[2];
    FastVecSub(delta, point, moby->position);
    delta[2] = 0.0f;
    distance = FastVecLength(delta);
    math_approach_target_with_braking(&state->path_speed, distance, g_snivelak_path_move_speed * PER_SEC_SQ(1), g_snivelak_path_move_speed * PER_SEC_SQ(1), dt);
    heading = fast_arc_tan(delta[0], delta[1]);
    math_approach_target_with_direction_mode(orientation, heading, (float *)(&state->turn_velocity), DEG_PER_SEC(6), DEG_PER_SEC(6), PER_SEC(DEG(360)), 0);
    vec_scale_to_length(step, delta, state->path_speed);
    FastVecAdd(moby->position, moby->position, step);
    if (!state->has_started) {
        coll_test_hit_at_bone(moby, 6.0f, 0, 0x90000, 50.0f, 1.0f, 0, 1, 0);
        coll_test_hit_at_bone(moby, 6.0f, 1, 0x90000, 50.0f, 1.0f, 0, 1, 0);
    }
    if (!finalPoint && distance < 0.5f) {
        int current = state->neighbor_228;
        int previous = state->previous_22C;
        if (previous < current) { state->previous_220 = previous; state->previous_224 = current; }
        else { state->previous_220 = current; state->previous_224 = previous; }
    }
}
