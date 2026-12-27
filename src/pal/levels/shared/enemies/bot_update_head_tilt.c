#include "common.h"
#include "structs/hero.h"
#include "pvars/bot.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"

/* bot_update_head_tilt_pal, the PAL copy of bot_update_head_tilt: the same C, with the timers scaled
   to 50 Hz. */

/* The level's own copy of the object's tilt routine (moby_aim_body_toward_point), at another address
   in every level that has it. */

/* The position the tilt is measured from: a four-float vector in the boot's resident data. */

/* Every so often picks a new random head tilt for the bot, or makes it look toward a fixed point. (PAL: timers scaled to 50 Hz) */
void bot_update_head_tilt_pal(Moby *object) {
    BotVars *state = object->pvars;
    float tilt_yaw;
    float tilt_pitch;
    int look_at_point;

    if (fast_dec_word_timer(state->unk_384) != 0) {
        if (object->behavior == BOT_ATTACKS) {
            *(f32 *)&state->unk_384[4] = math_random_signed_float_range(5.0f, 60.0f) * 0.017453294f;
            *(f32 *)&state->unk_384[8] = math_random_float_range(-20.0f, 0.0f) * 0.017453294f;
            *(s32 *)state->unk_384 = (math_random_int_range(30, 45) * 5 + 2) / 6;
            *(s32 *)&state->unk_384[12] = 0;
        } else {
            *(f32 *)&state->unk_384[4] = math_random_signed_float_range(5.0f, 20.0f) * 0.017453294f;
            *(f32 *)&state->unk_384[8] = math_random_float_range(-15.0f, 5.0f) * 0.017453294f;
            look_at_point = (math_random_int_below(4) == 0);
            *(s32 *)&state->unk_384[12] = look_at_point;
            if (look_at_point) {
                *(s32 *)state->unk_384 = (math_random_int_range(180, 300) * 5 + 2) / 6;
            } else {
                *(s32 *)state->unk_384 = (math_random_int_range(60, 120) * 5 + 2) / 6;
            }
        }
    }

    if (*(s32 *)&state->unk_384[12] != 0) {
        moby_aim_body_toward_point(object, (char *)g_hero.motion.body_center);
    } else {
        tilt_yaw = *(f32 *)&state->unk_384[8];
        tilt_pitch = *(f32 *)&state->unk_384[4];
        /* This cc1 emits the two pairs of stores in the opposite order to the source, so the
           pair at 0x324 comes first here to land them at 0x2A4 as the retail has them. */
        state->body_turn.goal[1] = tilt_yaw;
        state->body_turn.goal[2] = tilt_pitch;
        state->head_turn.goal[1] = tilt_yaw;
        state->head_turn.goal[2] = tilt_pitch;
    }
}
