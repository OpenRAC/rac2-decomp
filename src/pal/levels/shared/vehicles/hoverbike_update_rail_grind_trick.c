/* func_PAL_L04_0041D788, the PAL copy of func_L04_00418BF0: the same C, where rename func_L04_003FA5A8 becomes func_PAL_L04_003FE7B0; lit 0.010000001f becomes 0.008333334f. */
#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct { char prefix[0x108]; float stick; char pad[0xA4]; unsigned int held; } PadState;

extern struct { s32 pad; s32 flags; u8 rest[56]; } g_race_challenge_table[];
extern int g_current_race_index __attribute__((sda));
extern int g_race_trick_state __attribute__((sda));
extern PadState g_pad_state;
extern unsigned int g_pad_pressed_rail NOT_SDA;
extern unsigned int g_pad_held_rail NOT_SDA;
extern char g_hoverbike_trick_offset_vec[];
extern void level_clear_leftover_flag(void *);
/* The EE passes the float arguments in their own registers; listing the 0x22 ahead of the 0.0f
   keeps both banks in order and gives retail's argument setup. */
extern void hud_add_moby_marker(void *, unsigned int, float, void *, int, float, int, float, int);
extern float math_fabs(float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern float FastVecDot(void *, void *);
extern float vec_distance_xy(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern int FastTweenColor(int, int, float);
extern float math_random_float_range(float, float);
extern float ApproachValue(float *, float, float);
extern float pad_read_float_history(int);
extern float ReadPadFloatHistory(int);
extern unsigned char *homing_rocket_spawn_pal(unsigned char *, float *, unsigned char *, float, float, float, float, float);


/* The rail-grind trick on Barlow's hoverbike tracks: arms after a jump onto a rail, reads the
   stick for the trick direction, spins and leans the bike, and draws the trick ring whose
   colour climbs with the combo. */
void hoverbike_update_rail_grind_trick_pal(Moby *self, u8 *s)
{
    Vector offset;
    Vector delta;
    Vector point;
    Vec4 rest;
    int limit;
    float height, stick, turn, spin, lean;

    if (!(g_race_challenge_table[g_current_race_index].flags & 2)) {
        return;
    }
    limit = 750;
    if (g_current_race_index == 4) {
        limit = 500;
    }
    if (*(int *)(s + 0x720) != 0 && limit < *(int *)(s + 0x738)) {
        height = *(float *)(s + 0x310) - *(float *)(*(u8 **)(*(u8 **)(s + 0x734) + 0x68) + 0x11C);
        if (1.0f < height && height < 15.0f) {
            if (*(int *)(s + 0x724) == 0 && math_fabs(*(float *)(s + 0x4A4)) < 1.5707964f && *(short *)(s + 0x274) == 0
                && *(int *)(s + 0x4D8) == 0) {
                *(float *)(s + 0x6A0) = 0.0f;
                *(int *)(s + 0x754) = 0;
                *(int *)(s + 0x728) = 0;
                *(float *)(s + 0x740) = -999.0f;
                *(int *)(s + 0x724) = 1;
                *(u8 **)(s + 0x730) = *(u8 **)(s + 0x734);
                if (math_random_float_range(*(float *)(s + 0x6A0), 1.0f) < 0.5f) {
                    *(float *)(s + 0x6A4) = -0.5f;
                } else {
                    *(float *)(s + 0x6A4) = 0.5f;
                }
            }
        }
        *(int *)(s + 0x720) = 0;
        *(int *)(s + 0x73C) = -1;
        *(int *)(s + 0x744) = 0;
    }
    (*(int *)(s + 0x738))++;
    if (*(int *)(s + 0x724) != 1) {
        return;
    }
    FastVecSub(delta, self->position, *(u8 **)(s + 0x730) + 0x10);
    height = *(float *)(s + 0x310) - *(float *)(*(u8 **)(*(u8 **)(s + 0x730) + 0x68) + 0x11C);
    if (*(int *)(s + 0x728) < 4
        && (height < 0.1f || FastVecDot(delta, delta) > 500.0f || math_fabs(*(float *)(s + 0x6A4)) > 0.55f)) {
        if (math_fabs(*(float *)(s + 0x6A4)) > 0.55f) {
            g_race_trick_state = 4;
        }
        *(int *)(s + 0x724) = 0;
        return;
    }
    stick = pad_read_float_history(1);
    if (*(int *)(s + 0x73C) == -1 && (0.9f < stick || (stick < 0.4f && (g_pad_held_rail & 0xF000)))) {
        if (*(float *)(s + 0x740) == -999.0f) {
            if (0.9f < stick) {
                *(float *)(s + 0x740) = ReadPadFloatHistory(1);
                *(int *)(s + 0x758) = 0;
            } else {
                unsigned int pressed = g_pad_pressed_rail;

                if (pressed & 0x1000) {
                    *(float *)(s + 0x740) = -1.5707964f;
                } else if (pressed & 0x4000) {
                    *(float *)(s + 0x740) = 1.5707964f;
                } else if (pressed & 0x8000) {
                    *(float *)(s + 0x740) = 3.1415927f;
                } else {
                    *(float *)(s + 0x740) = 0.0f;
                }
                *(int *)(s + 0x758) = 1;
            }
        }
        *(int *)(s + 0x73C) = 0;
    }
    if (*(int *)(s + 0x73C) >= 0) {
        unsigned int held;

        (*(int *)(s + 0x73C))++;
        held = g_pad_state.held;
        if (held & 0x1000) {
            stick = -1.5707964f;
        } else if (held & 0x4000) {
            stick = 1.5707964f;
        } else if (held & 0x8000) {
            stick = 3.1415927f;
        } else if (held & 0x2000) {
            stick = 0.0f;
        } else if (*(int *)(s + 0x758) == 0) {
            stick = ReadPadFloatHistory(1);
        }
        turn = FastDiffRots(*(float *)(s + 0x740), stick);
        if (*(int *)(s + 0x758) != 0 ? 1.3f < turn : 2.0f < turn) {
            *(float *)(s + 0x740) = stick;
            if (*(int *)(s + 0x728) >= 4) {
                if (*(int *)(s + 0x744) == 0) {
                    if (math_random_float_range(0.0f, 1.0f) < 0.5f) {
                        *(int *)(s + 0x744) = 2;
                    } else {
                        *(int *)(s + 0x744) = 1;
                    }
                } else {
                    *(int *)(s + 0x744) += 2;
                }
            } else {
                turn = math_fabs(*(float *)(s + 0x6A0));
                if (*(int *)(s + 0x758) != 0) {
                    spin = turn + 0.55f;
                } else {
                    spin = turn + 0.4f;
                }
                lean = spin;
                if (*(int *)(s + 0x73C) < 12) {
                    lean += 0.1f;
                }
                *(float *)(s + 0x6A0) = lean;
                if (math_fabs(lean) < 0.55f
                    && (g_pad_state.stick < 0.0f || (g_pad_state.held & 0x8000))) {
                    *(float *)(s + 0x6A0) = -*(float *)(s + 0x6A0);
                }
            }
            *(int *)(s + 0x73C) = -1;
        }
        if (*(int *)(s + 0x728) >= 4) {
            limit = *(int *)(s + 0x758) != 0 ? 12 : 8;
        } else {
            limit = *(int *)(s + 0x758) != 0 ? 29 : 25;
        }
        if (limit < *(int *)(s + 0x73C)) {
            *(int *)(s + 0x73C) = -1;
        }
    }
    ApproachValue((float *)(s + 0x6A0), 0.0f, 0.010000001f);
    if (*(float *)(s + 0x6A0) != 0.0f) {
        ApproachValue((float *)(s + 0x6A4), *(float *)(s + 0x6A0), 0.038000003f);
    } else {
        ApproachValue((float *)(s + 0x6A4), *(float *)(s + 0x6A0), 0.010000001f);
    }
    if (*(int *)(s + 0x728) >= 34) {
        float yaw, pitch;

        rest.q = 0;
        rest.f[0] = -5.0f;
        rest.f[2] = 3.5f;
        offset[1] = math_random_float_range(-0.75f, 0.75f);
        if (math_random_float_range(0.0f, 1.0f) < 0.5f) {
            offset[1] -= 2.0f;
        } else {
            offset[1] += 2.0f;
        }
        matrix_mul_vec3(point, rest.f, self->rot_rows);
        FastVecAdd(point, point, self->position);
        yaw = fast_arc_tan(self->position[0] - point[0], self->position[1] - point[1]);
        pitch = -fast_arc_tan(vec_distance_xy(point, self->position), self->position[2] - point[2]);
        homing_rocket_spawn_pal(*(u8 **)(s + 0x730), point, self, yaw, pitch, 0.0f, yaw, pitch);
        *(int *)(s + 0x724) = 2;
    }
    FastVecScale(offset, g_hoverbike_trick_offset_vec, *(float *)(s + 0x6A4));
    FastVecAdd(offset, offset, self->position);
    level_clear_leftover_flag(self);
    {
        int combo = *(int *)(s + 0x728);

        if (combo < 8) {
            stick = (float)combo * 0.125f;
            if (1.0f < stick) stick = 1.0f;
            if (stick < 0.0f) stick = 0.0f;
            limit = FastTweenColor(0x500FFF0F, 0x500000EE, stick);
        } else if (combo < 17) {
            stick = (float)(combo - 8) * 0.125f;
            if (1.0f < stick) stick = 1.0f;
            if (stick < 0.0f) stick = 0.0f;
            limit = FastTweenColor(0x500000EE, 0x800000FF, stick);
        } else if (combo < 25) {
            stick = (float)(combo - 17) * 0.125f;
            if (1.0f < stick) stick = 1.0f;
            if (stick < 0.0f) stick = 0.0f;
            limit = FastTweenColor(0x800000FF, 0x50000033, stick);
        } else if (combo < 34) {
            stick = (float)(combo - 25) * 0.125f;
            if (1.0f < stick) stick = 1.0f;
            if (stick < 0.0f) stick = 0.0f;
            limit = FastTweenColor(0x50000033, 0x800000FF, stick);
        } else {
            limit = 0x800000FF;
        }
        hud_add_moby_marker(self, limit, 2.0f, offset, 0x22, 0.0f, -1, 90.0f, 4);
    }
    if (*(float *)(s + 0x6A4) == 0.0f && *(float *)(s + 0x6A0) == 0.0f) {
        (*(int *)(s + 0x728))++;
    } else {
        *(int *)(s + 0x728) = 0;
    }
    *(int *)(s + 0x738) = 0;
}
