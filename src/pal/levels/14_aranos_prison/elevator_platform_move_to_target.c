#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/elevator_platform.h"
typedef int TI128 __attribute__((mode(TI)));
typedef union { TI128 q; float f[4]; } Vector;
extern char *g_platform_projection_table __attribute__((sda));
extern char g_sound_state[];
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern float math_fabs(float);
extern int PlayMobySound(int, int, void *);
extern void snd_stop_voice(int);

/* Slides a platform toward its target height, moves whatever rides on it and keeps its motion sound playing. (PAL) */
void elevator_platform_move_to_target_pal(Moby *self) {
    struct { Vector argument, rotation; } work;
    ElevatorPlatformVars *state = self->pvars;
    float target;
    int index;
    if (state->unk_7C)
        target = *(float *)(((char (*)[0x80])g_platform_projection_table)[state->cuboid_index] + 0x38);
    else
        target = state->original_height;
    math_step_value_toward_target(&self->position[2], &state->unk_74, target,
                 0.0016000001f, 0.0032000002f, 1.0f);
    work.rotation.q = 0;
    work.rotation.f[2] = state->unk_74;
    work.argument.q = work.rotation.q;
    mat_combine_and_store((char *)state + 0x20, &work.argument, self->rot, self->rot);
    if (0.01f < math_fabs(state->unk_74)) {
        char *entry = g_sound_state + state->sound * 0x70;
        if (*(char **)(entry + 0x88) != self || *(unsigned char *)(entry + 0x74) == 0)
            state->sound = PlayMobySound(0, 4, self);
    } else {
        index = state->sound;
        if (index != -1) {
            char *entry = g_sound_state + index * 0x70;
            if (*(char **)(entry + 0x88) == self && *(unsigned char *)(entry + 0x74) != 0)
                snd_stop_voice(index);
        }
        state->sound = -1;
    }
}
