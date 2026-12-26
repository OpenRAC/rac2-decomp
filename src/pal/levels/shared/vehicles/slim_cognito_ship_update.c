#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SlimCognito2Vars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10;
} SlimCognito2Vars;

extern void moby_set_state(u8 *, s32, s32);
extern f32 math_step_value_toward_target(void *, void *, f32, f32, f32, f32);
extern f32 ApproachValue(f32 *, f32, f32);
extern s32 fast_dec_word_timer(void *);
extern f32 g_slim_ship_speed __attribute__((sda));
extern f32 g_slim_ship_turn_rate __attribute__((sda));
extern f32 g_slim_ship_accel __attribute__((sda));

/* Moves the Slim Cognito ship up and down: it rises to a set height, then slowly settles back down (PAL: 50 Hz rates). */
void slim_cognito_ship_update_pal(Moby *moby)
{
    SlimCognito2Vars *vars = moby->pvars;
    switch (moby->state) {
    case 0:
        qcopy(vars, moby->position);
        moby_set_state(moby, 1, -1);
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        break;
    case 2:
        math_step_value_toward_target(&moby->position[2], &vars->unk_10, vars->unk_08, 0.0f,
                     g_slim_ship_turn_rate * 0.00040000002f,
                     g_slim_ship_accel * 0.020000001f);
        if (moby->position[2] <= vars->unk_08) {
            vars->unk_10 = 0.0f;
            if (fast_dec_word_timer((u8 *)vars + 0x14) != 0)
                moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        ApproachValue(&vars->unk_10,
                     g_slim_ship_accel * 0.020000001f,
                     g_slim_ship_speed * 0.00040000002f);
        moby->position[2] += vars->unk_10;
        if (moby->in_view == 0) {
            moby->collision = 0;
            moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
