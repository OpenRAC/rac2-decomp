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
} State;
extern void elevator_l02_l02_update_pal();
extern Cuboid *g_cuboids_l02;
extern float g_platform_rider_amplitude __attribute__((sda));
extern float g_platform_rider_angle_speed __attribute__((sda));

/* Attaches a rider moby to a moving platform surface and bobs it up and down on it (PAL). */
void platform_rider_update_pal(Moby *moby) {
    State *state = moby->pvars;
    float pos[4];
    float vel[4];
    float offset[4];
    float local_point[4];
    VoicePoolRow *sound_slot;
    VecQuad local_quad;

    vec_copy(pos, moby->position);
    vec_copy(vel, moby->rot);
    switch (moby->state) {
    case 0:
        if (state->index == -1) {
            moby_set_state(moby, 3, -1);
            return;
        }
        if (math_fabs(g_cuboids_l02[state->index].axes[2][2] - 2.0f) < 0.01f) {
            moby->update = elevator_l02_l02_update_pal;
            return;
        }
        state->flags |= 0x10;
        FastVecSub(offset, moby->position, g_cuboids_l02[state->index].position);
        matrix_mul_vec3(offset, offset, g_cuboids_l02[state->index].inverse[0]);
        state->angle = state->phase * (2 * PI) - PI;
        state->local_x = offset[0];
        state->local_z = offset[2];
        state->slot = -1;
        moby_set_state(moby, 2, -1);
        break;
    case 2:
        state->angle = FastAddRotations(state->angle, g_platform_rider_angle_speed * PAL_SPEED(DEG_PER_SEC(1)));
        state->local_y = g_platform_rider_amplitude * FastSin(state->angle);
        sound_slot = VOICE_ROW(state->slot);
        if ((int)sound_slot->voice.moby != (int)moby || sound_slot->voice.state == VOICE_FREE)
            state->slot = PlayMobySound(0, 4, moby);
        *(VecQuad *)local_point = 0;
        local_point[0] = state->local_x;
        local_point[1] = state->local_y;
        local_point[2] = state->local_z;
        local_point[3] = 1.0f;
        local_quad = *(VecQuad *)local_point;
        *(VecQuad *)offset = local_quad;
        transform_vector(moby->position, offset, &g_cuboids_l02[state->index]);
        break;
    }
    FastVecSub(offset, moby->position, pos);
    moby_ride_from_poses(state->x20, offset, vel, moby->rot);
}
