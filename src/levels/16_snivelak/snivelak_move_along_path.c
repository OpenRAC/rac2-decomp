#include "common.h"
#include "pvars/snivelak.h"
#include "structs/moby.h"

extern u8 *g_path_l16_table[];
extern float g_snivelak_path_move_speed __attribute__((sda));
extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern void math_approach_target_with_braking(float *, float, float, float, float);
extern float fast_arc_tan(float, float);
/* The callee explicitly returns the updated rate (or angular difference) in f0. */
extern float math_approach_target_with_direction_mode(float *, float *, int, float, float, float, float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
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
    u8 *path = g_path_l16_table[state->path];
    int finalPoint = 1;
    float distance, heading;
    float *orientation;
    moby->anim_speed = state->path_speed * 3.0f;
    *(float *)(((u8 *)state->body) + 0x48) = moby->anim_speed;
    if (state->previous_220 == state->next_target && state->previous_224 == state->neighbor_1F8) {
        qcopy(point, state->point);
    } else {
        int previous = state->previous_22C;
        if (previous == state->previous_220 || previous == state->previous_224 ||
            state->neighbor_228 != state->previous_220 || state->neighbor_228 != state->previous_224) snivelak_pick_next_path_segment(moby);
        qcopy(point, (path + state->neighbor_228 * 16 + 16));
        finalPoint = 0;
    }
    orientation = &moby->rot[2];
    FastVecSub(delta, point, moby->position);
    delta[2] = 0.0f;
    distance = FastVecLength(delta);
    math_approach_target_with_braking(&state->path_speed, distance, g_snivelak_path_move_speed * 0.00027777778f, g_snivelak_path_move_speed * 0.00027777778f, dt);
    heading = fast_arc_tan(delta[0], delta[1]);
    math_approach_target_with_direction_mode(orientation, (float *)(&state->turn_velocity), 0, heading, 0.00174532947f, 0.00174532947f, 0.104719773f);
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
