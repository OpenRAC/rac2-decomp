#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BotUpdateHeadTiltVars {
    /* 0x00 */ u8 pad_00[0x2A4];
    /* 0x2A4 */ f32 pitch_2A4;
    /* 0x2A8 */ f32 yaw_2A8;
    /* 0x2AC */ u8 pad_2AC[0x78];
    /* 0x324 */ f32 pitch_324;
    /* 0x328 */ f32 yaw_328;
    /* 0x32C */ u8 pad_32C[0x58];
    /* 0x384 */ s32 timer;
    /* 0x388 */ f32 yaw_388;
    /* 0x38C */ f32 pitch_38C;
    /* 0x390 */ s32 unk_390;
} BotUpdateHeadTiltVars;

/* func_PAL_L03_003C8BE8, the PAL copy of func_L03_003C4BD8: the same C, with the timers scaled
   to 50 Hz. */

extern int fast_dec_word_timer(void *);

extern float math_random_signed_float_range(float, float);

extern float math_random_float_range(float, float);

extern int math_random_int_range(int, int);

extern int math_random_int_below(int);

/* The level's own copy of the object's tilt routine (func_L03_003C4A10), at another address
   in every level that has it. */
extern void ref_L03_003C4BD8_00(unsigned char *, void *);

/* The position the tilt is measured from: a four-float vector in the boot's resident data. */
extern char g_zero_l00_vector[];

/* Every so often picks a new random head tilt for the bot, or makes it look toward a fixed point. (PAL: timers scaled to 50 Hz) */
void bot_update_head_tilt_pal(Moby *object) {
    BotUpdateHeadTiltVars *state = object->pvars;
    float pitch;
    float yaw;
    int flag;

    if (fast_dec_word_timer((unsigned char *)state + 0x384) != 0) {
        if (object->behavior == 2) {
            state->yaw_388 = math_random_signed_float_range(5.0f, 60.0f) * 0.017453294f;
            state->pitch_38C = math_random_float_range(-20.0f, 0.0f) * 0.017453294f;
            state->timer = (math_random_int_range(30, 45) * 5 + 2) / 6;
            state->unk_390 = 0;
        } else {
            state->yaw_388 = math_random_signed_float_range(5.0f, 20.0f) * 0.017453294f;
            state->pitch_38C = math_random_float_range(-15.0f, 5.0f) * 0.017453294f;
            flag = (math_random_int_below(4) == 0);
            state->unk_390 = flag;
            if (flag) {
                state->timer = (math_random_int_range(180, 300) * 5 + 2) / 6;
            } else {
                state->timer = (math_random_int_range(60, 120) * 5 + 2) / 6;
            }
        }
    }

    if (state->unk_390 != 0) {
        ref_L03_003C4BD8_00(object, g_zero_l00_vector);
    } else {
        pitch = state->pitch_38C;
        yaw = state->yaw_388;
        /* This cc1 emits the two pairs of stores in the opposite order to the source, so the
           pair at 0x324 comes first here to land them at 0x2A4 as the retail has them. */
        state->pitch_324 = pitch;
        state->yaw_328 = yaw;
        state->pitch_2A4 = pitch;
        state->yaw_2A8 = yaw;
    }
}
