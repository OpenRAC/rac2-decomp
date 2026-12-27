#include "common.h"
#include "structs/particle.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "vector_math.h"


/* Returns 1 when both button masks were pressed within the last window_frames frames and their
   two press times are fewer than max_gap frames apart, else 0. */
int pad_presses_within_frames(int first_buttons, int second_buttons, int window_frames, int max_gap)
{
	int result = 0;
	int first_age;
	int second_age;

	if (PadPressedWithin(first_buttons, window_frames, &first_age)) {
		if (PadPressedWithin(second_buttons, window_frames, &second_age))
			result = subtract_integer_with_clamp(first_age - second_age) < max_gap;
	}
	return result;
}


/* Returns the float n entries back from the head of a 30-entry history ring (n capped at the
   ring's count); RAC1's read_pad_float_history. */
float ReadPadFloatHistory(int n)
{
    if (g_pad_state.hist_count < n)
        n = g_pad_state.hist_count;
    return g_pad_state.hist_ang[(g_pad_state.hist_idx - n + 30) % 30];
}


/* Does nothing. */
void nop_stub_2_l00(void)
{
}

/* Does nothing. */
void nop_stub_3_l00(void) {
}

/* Moves both points of a two-point particle by its velocity and lowers its alpha by the
   velocity's w component each update, killing it once the alpha falls below zero. */
void part_update_fading_effect_l00(Particle *particle)
{
    char *position = particle->position;
    char *second_position = particle->data;
    char *velocity = &particle->data[16];
    int color;

    FastVecAdd(position, position, velocity);
    FastVecAdd(second_position, second_position, velocity);
    vec_transform_or_copy(position, position);
    vec_transform_or_copy(second_position, second_position);
    color = particle->color - (FloatToInt(*(float *)(velocity + 0xC)) << 24);
    particle->color = color;
    *(int *)((char *)particle + 0xC) = color;
    if (color < 0)
        part_kill(particle);
}

/* Calls a routine on pointer-plus-10 and, when it returns non-zero, calls a second routine with the pointer itself. */
void part_free_effect_if_done(char *p)
{
    if (FastDecTimer(p + 10)) {
        part_kill(p);
    }
}


/* Particle update: damps the velocity by 0.975, moves the particle, grows its size by 14700,
   adds a spin step to the byte at +8 and lowers alpha by 2, killing it once the alpha falls
   below zero. */
void part_update_decaying_effect(char *particle)
{
    char *base = particle;
    char *velocity = base + 32;
    int color;

    FastVecScale(velocity, velocity, 0.975f);
    FastVecAdd(base + 16, base + 16, velocity);
    *(float *)(base + 0xC) = *(float *)(base + 0xC) + 14700.0f;
    *(u8 *)(base + 8) = *(u8 *)(base + 8) + *(u8 *)(velocity + 0x10);
    color = *(int *)(base + 4) + 0xFE000000;
    *(int *)(base + 4) = color;
    if (color < 0) {
        part_kill(base);
    }
}
