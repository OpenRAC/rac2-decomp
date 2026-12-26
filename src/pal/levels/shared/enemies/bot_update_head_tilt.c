#include "common.h"
#include "pvars/bot.h"
#include "structs/moby.h"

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
    BotVars *state = object->pvars;
    float pitch;
    float yaw;
    int flag;

    if (fast_dec_word_timer(state->unk_384) != 0) {
        if (object->behavior == 2) {
            *(f32 *)&state->unk_384[4] = math_random_signed_float_range(5.0f, 60.0f) * 0.017453294f;
            *(f32 *)&state->unk_384[8] = math_random_float_range(-20.0f, 0.0f) * 0.017453294f;
            *(s32 *)state->unk_384 = (math_random_int_range(30, 45) * 5 + 2) / 6;
            *(s32 *)&state->unk_384[12] = 0;
        } else {
            *(f32 *)&state->unk_384[4] = math_random_signed_float_range(5.0f, 20.0f) * 0.017453294f;
            *(f32 *)&state->unk_384[8] = math_random_float_range(-15.0f, 5.0f) * 0.017453294f;
            flag = (math_random_int_below(4) == 0);
            *(s32 *)&state->unk_384[12] = flag;
            if (flag) {
                *(s32 *)state->unk_384 = (math_random_int_range(180, 300) * 5 + 2) / 6;
            } else {
                *(s32 *)state->unk_384 = (math_random_int_range(60, 120) * 5 + 2) / 6;
            }
        }
    }

    if (*(s32 *)&state->unk_384[12] != 0) {
        ref_L03_003C4BD8_00(object, g_zero_l00_vector);
    } else {
        pitch = *(f32 *)&state->unk_384[8];
        yaw = *(f32 *)&state->unk_384[4];
        /* This cc1 emits the two pairs of stores in the opposite order to the source, so the
           pair at 0x324 comes first here to land them at 0x2A4 as the retail has them. */
        state->body_turn.goal[1] = pitch;
        state->body_turn.goal[2] = yaw;
        state->head_turn.goal[1] = pitch;
        state->head_turn.goal[2] = yaw;
    }
}
