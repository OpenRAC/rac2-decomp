#include "common.h"
#include "structs/hero.h"
#include "pvars/snivelak.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/animation.h"

extern s32 g_snivelak_attach_rotation __attribute__((sda));
extern s32 g_snivelak_attach_offset __attribute__((sda));
extern s32 g_snivelak_voice_cue_count __attribute__((sda));
extern char g_hero_l16_moby[] __attribute__((nosda));
extern float g_snivelak_hover_height_offset __attribute__((sda));
extern float g_snivelak_hover_limit __attribute__((nosda));
extern s32 FastDecTimer(void *);
extern s32 weapon_select_aim_target(void *, s32, float, float, s32, s32);

/* func_L16_00413EC8 is defined in L16_00403900.c (this unit has no $gp access for it). */

/* Two timed transitions of the same handle: the first drops the swung state once the
   measured clock passes the level's threshold, the second raises it below the other. */
void snivelak_switch_fly_hover_state_pal(Moby *moby)
{
    SnivelakVars *state;
    Hero *hero;

    state = moby->pvars;
    if (state->has_started != 0) {
        if (state->initial_height + g_snivelak_hover_height_offset > g_snivelak_hover_limit) {
            state->has_started = 0;
            state->last_state = moby->state;
            state->last_behavior = moby->behavior;
            moby_set_state(moby, 0x10, 4);
        }
    } else {
        hero = g_hero_l16_moby;
        if (hero->state.current != HERO_STATE_BOUNCE_JUMP
            && state->initial_height + g_snivelak_hover_height_offset < hero->motion.near_ground_point[2]) {
            state->rise_speed = 0;
            state->has_started = 1;
            if (moby->next_seq != 0x16)
                anim_start_blended(moby, 0x16, 0, 0x19);
            if (*(u8 *)(((u8 *)state->body) + 0x43) == 0xA)
                anim_start_blended(state->body, 0, 0, 0x19);
        }
    }
}
