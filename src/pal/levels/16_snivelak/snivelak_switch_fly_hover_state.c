#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SnivelakSwitchFlyVars {
    /* 0x00 */ u8 pad_00[0x1F0];
    /* 0x1F0 */ void *unk_1F0;
    /* 0x1F4 */ u8 pad_1F4[0x70];
    /* 0x264 */ f32 unk_264;
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ s32 unk_274;
} SnivelakSwitchFlyVars;

extern void moby_set_state(void *, s32, s32);
extern s32 g_snivelak_attach_rotation __attribute__((sda));
extern s32 g_snivelak_attach_offset __attribute__((sda));
extern s32 g_snivelak_voice_cue_count __attribute__((sda));
extern char g_hero_l16_moby[] __attribute__((nosda));
extern float g_snivelak_hover_height_offset __attribute__((sda));
extern float g_snivelak_hover_limit __attribute__((nosda));
extern void anim_start_blended(void *, s32, s32, void *);
extern s32 FloatToInt(float);
extern void *moby_get_hit(void *, s32, s32);
extern s32 FastDecTimer(void *);
extern s32 weapon_select_aim_target(void *, s32, float, float, s32, s32);
extern s32 math_random_int_range(s32, s32);

/* func_L16_00413EC8 is defined in L16_00403900.c (this unit has no $gp access for it). */

/* Two timed transitions of the same handle: the first drops the swung state once the
   measured clock passes the level's threshold, the second raises it below the other. */
void snivelak_switch_fly_hover_state_pal(Moby *moby)
{
    SnivelakSwitchFlyVars *state;
    u8 *hero;

    state = moby->pvars;
    if (state->unk_26C != 0) {
        if (state->unk_264 + g_snivelak_hover_height_offset > g_snivelak_hover_limit) {
            state->unk_26C = 0;
            state->unk_270 = moby->state;
            state->unk_274 = moby->behavior;
            moby_set_state(moby, 0x10, 4);
        }
    } else {
        hero = g_hero_l16_moby;
        if (*(s32 *)(hero + 0x2294) != 0x81
            && state->unk_264 + g_snivelak_hover_height_offset < *(float *)(hero + 0xD8)) {
            state->unk_268 = 0;
            state->unk_26C = 1;
            if (moby->next_seq != 0x16)
                anim_start_blended(moby, 0x16, 0, 0x19);
            if (*(u8 *)(((u8 *)state->unk_1F0) + 0x43) == 0xA)
                anim_start_blended(state->unk_1F0, 0, 0, 0x19);
        }
    }
}
