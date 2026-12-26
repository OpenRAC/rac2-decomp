#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AlongPathVars {
    /* 0x00 */ u8 pad_00[0x170];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ u8 pad_174[0x7C];
    /* 0x1F0 */ void *unk_1F0;
    /* 0x1F4 */ s32 unk_1F4;
    /* 0x1F8 */ s32 unk_1F8;
    /* 0x1FC */ u8 pad_1FC[0x4];
    /* 0x200 */ f32 unk_200[4];
    /* 0x210 */ u8 pad_210[0x10];
    /* 0x220 */ s32 previous_220;
    /* 0x224 */ s32 previous_224;
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ s32 previous_22C;
    /* 0x230 */ f32 unk_230;
    /* 0x234 */ u8 pad_234[0x38];
    /* 0x26C */ s32 unk_26C;
} AlongPathVars;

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
    AlongPathVars *state = moby->pvars;
    u8 *path = g_path_l16_table[state->unk_170];
    int finalPoint = 1;
    float distance, heading;
    float *orientation;
    moby->anim_speed = state->unk_230 * 3.0f;
    *(float *)(((u8 *)state->unk_1F0) + 0x48) = moby->anim_speed;
    if (state->previous_220 == state->unk_1F4 && state->previous_224 == state->unk_1F8) {
        qcopy(point, state->unk_200);
    } else {
        int previous = state->previous_22C;
        if (previous == state->previous_220 || previous == state->previous_224 ||
            state->unk_228 != state->previous_220 || state->unk_228 != state->previous_224) snivelak_pick_next_path_segment(moby);
        qcopy(point, (path + state->unk_228 * 16 + 16));
        finalPoint = 0;
    }
    orientation = &moby->rot[2];
    FastVecSub(delta, point, moby->position);
    delta[2] = 0.0f;
    distance = FastVecLength(delta);
    math_approach_target_with_braking(&state->unk_230, distance, g_snivelak_path_move_speed * 0.00027777778f, g_snivelak_path_move_speed * 0.00027777778f, dt);
    heading = fast_arc_tan(delta[0], delta[1]);
    math_approach_target_with_direction_mode(orientation, (float *)((u8 *)state + 0x234), 0, heading, 0.00174532947f, 0.00174532947f, 0.104719773f);
    vec_scale_to_length(step, delta, state->unk_230);
    FastVecAdd(moby->position, moby->position, step);
    if (!state->unk_26C) {
        coll_test_hit_at_bone(moby, 6.0f, 0, 0x90000, 50.0f, 1.0f, 0, 1, 0);
        coll_test_hit_at_bone(moby, 6.0f, 1, 0x90000, 50.0f, 1.0f, 0, 1, 0);
    }
    if (!finalPoint && distance < 0.5f) {
        int current = state->unk_228;
        int previous = state->previous_22C;
        if (previous < current) { state->previous_220 = previous; state->previous_224 = current; }
        else { state->previous_220 = current; state->previous_224 = previous; }
    }
}
