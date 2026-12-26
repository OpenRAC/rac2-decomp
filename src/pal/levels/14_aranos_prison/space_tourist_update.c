#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/animation.h"
#include "vector_math.h"

extern void actor_init_pal();
extern void protopet_holder_update_pal();
extern void prison_actor_state_update_pal();
extern void func_423B30();
extern void func_423BD8();

/* Updates the tourist actor: sets it up on its first update, then runs its per-frame handlers. (PAL) */
void space_l14_tourist_update_pal(Moby *moby)
{
    if (moby->state == 0) {
        actor_init_pal(moby);
    } else {
        protopet_holder_update_pal(moby);
        prison_actor_state_update_pal(moby);
        func_423B30(moby);
        func_423BD8(moby);
    }
}



/* Dispatches on the owner's animation step and plays the matching bone animation. */
void actor_play_bone_anim_pal(Moby *moby)
{
    char *vars;
    unsigned int anim_step;

    anim_step = moby->seq - 1;
    vars = moby->pvars;
    switch (anim_step) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
    case 10:
    case 11:
    case 12:
            if (*(short *)(vars + 0x776) != 0) {
                moby_step_at_own_position_factor(moby, *(float *)(vars + 0x744));
            } else {
                moby_step_at_own_position(moby);
            }
            goto out;
    case 5:
    case 6:
    case 7:
    case 8:
    case 13:
    case 14:
            if (*(short *)(vars + 0x77A) != 0) {
                moby_step_controller(moby, vars + 0x700, *(float *)(vars + 0x768));
            } else {
                moby_turn_toward_target_and_step(moby, vars + 0x700, *(float *)(vars + 0x740));
            }
        out:
            return;
    case 15:
    case 16:
    case 17:
    case 18:
    default:
                return;
    }
}


/* The private data of the object, as far as this file uses it. */
typedef struct AranosActorRestartVars {
    /* 0x00 */ u8 pad_00[0x776];
    /* 0x776 */ u16 unk_776;
    /* 0x778 */ u16 unk_778;
    /* 0x77A */ u16 unk_77A;
} AranosActorRestartVars;

extern char g_tether_l14_origin_vec[];
extern char g_tether_l14_origin_vec[];
extern void gfx_update_color_fade_pal(char *a0, void *a1);

/* Restarts the owner's animation: two timed fades, the counter, then the panic state. */
void actor_restart_anim_pal(Moby *moby)
{
    AranosActorRestartVars *vars;
    float ease_limit;
    float ease_rate;

    vars = moby->pvars;
    ease_rate = 0.0432f;
    ease_limit = PAL_ACCEL(0.3f);
    gfx_update_color_fade_pal(moby, (char *)vars + 0x50);
    joint_turn_update(moby, (char *)vars + 0x680, 1, ease_rate, ease_limit);
    joint_turn_update(moby, (char *)vars + 0x600, 0, ease_rate, ease_limit);
    if (moby->state_time <= 0xFFFE)
        moby->state_time = moby->state_time + 1;
    vars->unk_776 = 0;
    vars->unk_778 = 0;
    vars->unk_77A = 0;
    if (moby->in_view != 0) {
        if (fast_vec_dist(moby->position, g_tether_l14_origin_vec) < 24.0f) {
            moby_update_ground_check(moby);
            moby->shadow_range = 0x16;
        }
    }
}
