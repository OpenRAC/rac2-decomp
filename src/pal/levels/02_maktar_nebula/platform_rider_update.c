#include "common.h"
#include "structs/cuboid.h"
#include "pal_units.h"
#include "structs/voice.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"

typedef struct {
    char pad0[0x20];
    char x20[0x3C];
    int flags;
    int index;
    float phase;
    float angle;
    char pad6c[8];
    float local_x;
    float local_y;
    float local_z;
    int slot;
} PlatformRiderState;
extern void elevator_l02_update_l02_pal();
extern Cuboid *g_cuboids_l02;
extern float g_platform_rider_amplitude __attribute__((sda));
extern float g_platform_rider_angle_speed __attribute__((sda));

/* Attaches a rider moby to a moving platform surface and bobs it up and down on it (PAL). */
void platform_rider_update_pal(Moby *actor) {
    PlatformRiderState *state = actor->pvars;
    float prevPos[4];
    float prevVel[4];
    float offset[4];
    float localPoint[4];
    VoicePoolRow *soundSlot;
    VecQuad quad;

    vec_copy(prevPos, actor->position);
    vec_copy(prevVel, actor->rot);
    switch (actor->state) {
    case 0:
        if (state->index == -1) {
            moby_set_state(actor, 3, -1);
            return;
        }
        if (math_fabs(g_cuboids_l02[state->index].axes[2][2] - 2.0f) < 0.01f) {
            actor->update = elevator_l02_update_l02_pal;
            return;
        }
        state->flags |= 0x10;
        FastVecSub(offset, actor->position, g_cuboids_l02[state->index].position);
        matrix_mul_vec3(offset, offset, g_cuboids_l02[state->index].inverse[0]);
        state->angle = state->phase * (2 * PI) - PI;
        state->local_x = offset[0];
        state->local_z = offset[2];
        state->slot = -1;
        moby_set_state(actor, 2, -1);
        break;
    case 2:
        state->angle = FastAddRotations(state->angle, g_platform_rider_angle_speed * PAL_SPEED(DEG_PER_SEC(1)));
        state->local_y = g_platform_rider_amplitude * FastSin(state->angle);
        soundSlot = VOICE_ROW(state->slot);
        if ((int)soundSlot->voice.moby != (int)actor || soundSlot->voice.state == VOICE_FREE)
            state->slot = PlayMobySound(0, 4, actor);
        *(VecQuad *)localPoint = 0;
        localPoint[0] = state->local_x;
        localPoint[1] = state->local_y;
        localPoint[2] = state->local_z;
        localPoint[3] = 1.0f;
        quad = *(VecQuad *)localPoint;
        *(VecQuad *)offset = quad;
        transform_vector(actor->position, offset, &g_cuboids_l02[state->index]);
        break;
    }
    FastVecSub(offset, actor->position, prevPos);
    moby_ride_from_poses(state->x20, offset, prevVel, actor->rot);
}
