#include "include_asm.h"

#include "common.h"
#include "pvars/group_switch.h"
#include "structs/moby.h"

extern void path_sample_position(char *, int, float *, float *, int, float);
extern float FastAddRotations(float, float);
extern float FastSin(float);
extern float math_random_float_range(float, float);
extern float g_bob_l06_amplitude __attribute__((sda));

/* Advance a moving object's path and keep its spacing from the next object. */
void update_path_moby_spacing_pal(Moby *moby)
{
    GroupSwitchVars *state = moby->pvars;
    char *next;
    float phase, path_position;
    int length;
    path_sample_position(state->path, state->loop,
                 moby->position, moby->rot, 0, state->path_position);
    phase = FastAddRotations(state->phase, state->phase_speed);
    state->phase = phase;
    moby->position[2] += g_bob_l06_amplitude * FastSin(phase);
    length = *((int *)state->path);
    path_position = state->path_position + state->speed;
    state->path_position = path_position;
    if ((float)length <= path_position)
        state->path_position = path_position - (float)length;
    if (state->speed > state->next_speed)
        state->speed -= state->deceleration;
    else
        state->speed += state->deceleration;
    next = state->neighbour;
    if (next && next != moby) {
        char *other = *(char **)(next + 0x68);
        float next_speed;
        float gap = *(float *)(other + 0x10) - state->path_position;
        float own_speed;
        if (gap < 0.0f)
            gap += (float)*((int *)state->path);
        next_speed = *(float *)(other + 0x38);
        own_speed = state->next_speed;
        if (next_speed < own_speed) {
            float difference = own_speed - next_speed;
            float deceleration = state->deceleration;
            float next_margin = *(float *)(other + 0x1C);
            float own_margin = state->margin;
            deceleration += deceleration;
            /* The shared source line preserves the measured debug-label padding. */
            difference *= difference; if (gap < difference / deceleration + next_margin + own_margin) {
                *(float *)(other + 0x38) = own_speed;
                state->next_speed = next_speed;
            }
        }
        if (*(unsigned char *)(((char *)state->neighbour) + 0x20) == 2 &&
            gap < state->margin * 3.0f) {
            state->start_speed = state->next_speed;
            state->next_speed = 0;
        }
        if (*(unsigned char *)(((char *)state->neighbour) + 0x20) == 3) {
            state->next_speed = state->start_speed;
            state->neighbour = *(char **)(other + 0x34);
        }
        if (state->next_speed != 0.0f)
            return;
        if (*(float *)(other + 0x38) == 0.0f)
            return;
        state->next_speed = *(float *)(other + 0x38);
    } else {
        float random = math_random_float_range(state->random_min, state->random_max);
        state->next_speed = (state->target_speed * (0.020000001f)) * random;
    }
}
