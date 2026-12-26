#include "common.h"
#include "structs/moby.h"
#include "pvars/elevator_platform.h"

typedef int TI128 __attribute__((mode(TI)));
typedef union { TI128 q; float f[4]; } Vector;

/* The measured table step is 0x80 bytes; count is unspecified. */
extern char *g_platform_projection_table __attribute__((sda));
extern char g_sound_state[];
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern float math_fabs(float);
extern int PlayMobySound(int, int, void *);
extern void snd_stop_voice(int);

/* Slides a platform toward its target height, moves whatever rides on it and keeps its motion sound playing. */
void elevator_platform_move_to_target(Moby *self) {
    struct { Vector argument, rotation; } scratch;
    ElevatorPlatformVars *vars = self->pvars;
    float target;
    int sound_slot;
    if (vars->unk_7C)
        target = *(float *)(((char (*)[0x80])g_platform_projection_table)[vars->cuboid_index] + 0x38);
    else
        target = vars->original_height;
    math_step_value_toward_target(&self->position[2], &vars->unk_74, target,
                 0.0011111111f, 0.0022222222f, 1.0f);
    scratch.rotation.q = 0;
    scratch.rotation.f[2] = vars->unk_74;
    scratch.argument.q = scratch.rotation.q;
    mat_combine_and_store((char *)vars + 0x20, &scratch.argument, self->rot, self->rot);
    if (0.01f < math_fabs(vars->unk_74)) {
        char *sound_entry = g_sound_state + vars->sound * 0x70;
        if (*(char **)(sound_entry + 0x88) != self || *(unsigned char *)(sound_entry + 0x74) == 0)
            vars->sound = PlayMobySound(0, 4, self);
    } else {
        sound_slot = vars->sound;
        if (sound_slot != -1) {
            char *sound_entry = g_sound_state + sound_slot * 0x70;
            if (*(char **)(sound_entry + 0x88) == self && *(unsigned char *)(sound_entry + 0x74) != 0)
                snd_stop_voice(sound_slot);
        }
        vars->sound = -1;
    }
}
