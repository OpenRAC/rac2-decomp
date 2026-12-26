#include "include_asm.h"

#include "common.h"
#include "pvars/snivelak_aiming_and_debris.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int fast_dec_word_timer(void *);
extern void snivelak_sync_child(u8 *);
extern void AttachManipulator(u8 *, s32, void *);
extern void build_axis_rotation_quaternion(void *, s32, float);
extern float fast_subtract_rotations(float, float);
extern void make_hit_descriptor(void *, u8 *, s32, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float math_fabs(float);
extern void QueueMobyImpact(s32, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float vec_distance_xy(void *, void *);
extern u8 g_hero_l16_moby[];

/* Updates the boss turret each frame: animates it and shoots at the hero when he is lined up (PAL). */
void boss_turret_update_pal(Moby *moby)
{
    float delta[4];
    float pos[4];
    u8 query[0x30];
    SnivelakAimingAndDebrisVars *state;
    u8 *hero;
    state = moby->pvars;
    fast_dec_word_timer(&state->call_delay);
    if (moby->state_time < 0xFFFF) ++moby->state_time;
    snivelak_sync_child(moby);
    if (!state->joint7_part.attached) AttachManipulator(moby, 7, &state->joint7_part);
    build_axis_rotation_quaternion(state->joint7_part.quat, 2, state->part_heading);
    state->part_heading = fast_subtract_rotations(state->part_heading, 0.49916422f);
    if (state->third_part_lost) {
        make_hit_descriptor(query, moby, 1, moby->rot_rows[2], 10.0f);
        *(u16 *)(query + 0x1A) = (u16)moby->oclass;
        *(VecQuad *)pos = *(VecQuad *)moby->position;
        pos[2] += 3.5f;
        vec_scale_to_length(delta, moby->rot_rows, -1.3f);
        FastVecAdd(pos, delta, pos);
        hero = g_hero_l16_moby;
        if (math_fabs(*(float *)(hero + 0x88) - pos[2]) < 0.1f &&
            vec_distance_xy(pos, hero + 0x80) < 9.1f)
            QueueMobyImpact(*(s32 *)(hero + 0x2290), query);
    }
}
