#include "include_asm.h"
#include "names.h"

extern int PadPressedWithin(int, int, int *);

extern int subtract_integer_with_clamp(int);

extern void func_00282CC0_2(char *dst, char *left, char *right);

extern void vec_transform_or_copy(char *dst, char *src);

extern int FloatToInt(float value);

extern void func_002B9180_2(char *object);

extern int func_00282978_11();

extern void func_002B9180_17();

typedef unsigned char u8;

extern void func_00282D30_2(void *, void *, float);

extern void func_00282CC0_3(void *, void *, void *);

extern void func_002B9180_1(void *);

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


typedef struct {
    char gap_L00_0032F038[0x18E];
    short head;
    int count;
    char gap2_L00_0032F038[0xC4];
    float v[30];
} Table;

extern Table g_pad_state;

/* Returns the float n entries back from the head of a 30-entry history ring (n capped at the
   ring's count); RAC1's read_pad_float_history. */
float ReadPadFloatHistory(int n)
{
    if (g_pad_state.count < n)
        n = g_pad_state.count;
    return g_pad_state.v[(g_pad_state.head - n + 30) % 30];
}


/* Does nothing. */
void nop_l00_stub_2(void)
{
}

/* Does nothing. */
void nop_l00_stub_3(void) {
}

/* func_L00_00333F90 is in L00_00333F90.c. */

/* Moves both points of a two-point particle by its velocity and lowers its alpha by the
   velocity's w component each update, killing it once the alpha falls below zero. */
void part_l00_update_fading_effect(char *particle)
{
    char *position = particle + 16;
    char *second_position = particle + 32;
    char *velocity = particle + 48;
    int color;

    func_00282CC0_2(position, position, velocity);
    func_00282CC0_2(second_position, second_position, velocity);
    vec_transform_or_copy(position, position);
    vec_transform_or_copy(second_position, second_position);
    color = *(int *)(particle + 4) - (FloatToInt(*(float *)(velocity + 12)) << 24);
    *(int *)(particle + 4) = color;
    *(int *)(particle + 12) = color;
    if (color < 0)
        func_002B9180_2(particle);
}

/* func_L00_00335558 is in L00_00335558.c. */

/* Calls a routine on pointer-plus-10 and, when it returns non-zero, calls a second routine with the pointer itself. */
void part_free_effect_if_done(char *p)
{
    if (func_00282978_11(p + 10)) {
        func_002B9180_17(p);
    }
}


/* func_L00_00338D28 is matched in L00_00338D28.c (built with -frac2-qcopy). */

/* Particle update: damps the velocity by 0.975, moves the particle, grows its size by 14700,
   adds a spin step to the byte at +8 and lowers alpha by 2, killing it once the alpha falls
   below zero. */
void part_update_decaying_effect(char *particle)
{
    char *base = particle;
    char *velocity = base + 32;
    int color;

    func_00282D30_2(velocity, velocity, 0.975f);
    func_00282CC0_3(base + 16, base + 16, velocity);
    *(float *)(base + 12) = *(float *)(base + 12) + 14700.0f;
    *(u8 *)(base + 8) = *(u8 *)(base + 8) + *(u8 *)(velocity + 16);
    color = *(int *)(base + 4) + 0xFE000000;
    *(int *)(base + 4) = color;
    if (color < 0) {
        func_002B9180_1(base);
    }
}

/* func_L00_0033AA40 is in L00_0033AA40.c. */

/* func_L00_0033BA68 is matched in L00_0033BA68.c (built with -frac2-qcopy). */

/* func_L00_0033C238 is matched in L00_0033C238.c. */





/* func_L00_0033E3B8 is in L00_0033E3B8.c. */



/* func_L00_0033EA00 is matched in L00_0033EA00-g8.c. */


/* func_L00_0033EE38 is in L00_0033EE38.c (built with -g). */
