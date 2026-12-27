#include "common.h"
#include "structs/moby_blocks.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"

extern MobyRide *moby_get_ride(struct Moby *moby);
extern void moby_ride_from_poses(void *info, void *movement, void *old_rotation, void *rotation);
/* moby_update_sway (1,248 bytes, 28 places): the camera sway update. The offset copy uses qcopy_nc
 * although work[2] is read right after it (the generated code still reloads it from memory);
 * allowed by owner ruling, 13 November 2026.
 * Own unit: -O2 -G0 -ffunction-sections -frac2-gcse-hash-111 -frac2-gcse-hash-pseudo-spread -frac2-reorg-reverse-filled-branch
 * (config/cflags.txt; docs/build/compiler-notes.md). Owner standard of 12 November 2026 for
 * the switches.
 */
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

typedef struct {
    VecQuad anchor;
    VecQuad offset;
    VecQuad rotation;
    float position[3];
    float velocity[3];
    float spring[3];
    float damping[3];
    float limit[3];
    float scale[3];
    float kick[3];
    float phase[3];
    float speed[3];
    float amplitude[3];
    int unused;
    int timer;
} Sway;


extern void gravity_offset_object_position(char *, void *, void *, float);

/* Makes an object sway like a spring: it is pushed toward a target or the player, wobbles and settles, and its position and tilt follow. */
void moby_update_sway(Moby *self, Sway *sway, float *target)
{
    float old_position[4];
    float old_rotation[4];
    float push[4];
    float delta[4];
    float angles[4];
    float work[4];
    float matrix[12];
    float moved[4];
    float shift[4];
    float step[4];
    MobyRide *body;
    float roll;
    int i;
    int kick_axis;

    qcopy_nc(old_position, self->position);
    qcopy(old_rotation, self->rot);
    memset(push, 0, 16);
    if (target == 0) {
        if (g_hero.ground_moby == self && g_hero.grounded_frames >= 2)
            goto player_delta;
        goto decay;
    }
    FastVecSub(delta, target, self->position);
    goto active;
player_delta:
    FastVecSub(delta, g_hero.motion.pos, self->position);
active:
    vec_transform_by_object_or_given(self, delta, delta, 0);
    FastVecSub(delta, delta, &sway->offset);
    push[0] = -delta[1] * sway->scale[0];
    push[1] = delta[0] * sway->scale[1];
    push[2] = -sway->scale[2];
    if (sway->timer == 0) {
        for (kick_axis = 0; kick_axis < 3; kick_axis++)
            sway->velocity[kick_axis] += push[kick_axis] * sway->kick[kick_axis];
        sway->timer = 10;
    }
    goto update;
decay:
    fast_dec_word_timer(&sway->timer);
update:
    for (i = 0; i < 3; i++) {
        sway->velocity[i] += sway->spring[i] * (push[i] - sway->position[i]);
        sway->velocity[i] -= sway->damping[i] * sway->velocity[i];
        sway->position[i] += sway->velocity[i];
        sway->phase[i] = FastAddRotations(sway->phase[i], sway->speed[i]);
        delta[i] = sway->amplitude[i] * FastSin(sway->phase[i]);
    }
    *(VecQuad *)work = 0;
    work[0] = sway->position[0] + delta[0];
    work[1] = sway->position[1] + delta[1];
    vec_copy(angles, work);
    if (sway->limit[0] < angles[0])
        angles[0] = sway->limit[0];
    else if (angles[0] < -sway->limit[0])
        angles[0] = -sway->limit[0];
    if (angles[1] > sway->limit[1])
        angles[1] = sway->limit[1];
    else if (angles[1] < -sway->limit[1])
        angles[1] = -sway->limit[1];
    euler_rotation_basis(matrix, angles);
    euler_rotation_basis(self->rot_rows, &sway->rotation);
    multiply_matrix3x3(self->rot_rows, self->rot_rows, matrix);
    qcopy_nc(work, &sway->offset);
    work[2] += delta[2];
    matrix_mul_vec3(moved, work, self->rot_rows);
    FastVecAdd(moved, moved, self->position);
    FastVecSub(shift, &sway->anchor, moved);
    FastVecAdd(self->position, self->position, shift);
    roll = -sway->position[2];
    if (sway->limit[2] < roll)
        roll = sway->limit[2];
    else if (roll < -sway->limit[2])
        roll = -sway->limit[2];
    gravity_offset_object_position(self, self->position, self->position, roll);
    body = moby_get_ride(self);
    if ((char *)body != 0) {
        FastVecSub(step, self->position, old_position);
        moby_ride_from_poses(body, step, old_rotation, self->rot);
    }
}
