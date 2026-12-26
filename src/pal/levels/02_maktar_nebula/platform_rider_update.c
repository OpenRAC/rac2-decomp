#include "common.h"
#include "structs/voice.h"
#include "structs/vector.h"
#include "structs/moby.h"

extern void moby_set_state(void *, int, int);
extern float math_fabs(float);
extern void FastVecSub(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern float FastAddRotations(float, float);
extern float FastSin(float);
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
extern int PlayMobySound(int, int, void *);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern void elevator_l02_l02_update_pal();
extern SoundVoices g_sound_state;
extern char *g_matrix_l02_record_table;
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

    *(VecQuad *)pos = *(VecQuad *)moby->position;
    *(VecQuad *)vel = *(VecQuad *)moby->rot;
    switch (moby->state) {
    case 0:
        if (state->index == -1) {
            moby_set_state(moby, 3, -1);
            return;
        }
        if (math_fabs(*(float *)((char *)((state->index << 7) + (int)g_matrix_l02_record_table) + 0x28) - 2.0f) < 0.01f) {
            *(int *)&moby->update = (int)elevator_l02_l02_update_pal;
            return;
        }
        state->flags |= 0x10;
        FastVecSub(offset, moby->position, g_matrix_l02_record_table + (state->index << 7) + 0x30);
        matrix_mul_vec3(offset, offset, g_matrix_l02_record_table + (state->index << 7) + 0x40);
        state->angle = state->phase * 6.2831855f - 3.1415927f;
        state->local_x = offset[0];
        state->local_z = offset[2];
        state->slot = -1;
        moby_set_state(moby, 2, -1);
        break;
    case 2:
        state->angle = FastAddRotations(state->angle, g_platform_rider_angle_speed * 0.0003490659f);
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
        transform_vector(moby->position, offset, g_matrix_l02_record_table + (state->index << 7));
        break;
    }
    FastVecSub(offset, moby->position, pos);
    mat_combine_and_store(state->x20, offset, vel, moby->rot);
}
