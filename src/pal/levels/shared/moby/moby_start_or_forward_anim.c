#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/gameplay.h"

#include "pvars/receiver_bot.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef unsigned char BatchA_A18_u8;
typedef int BatchA_A18_s32;
extern void anim_start_blended_pal(BatchA_A18_u8 *a0, BatchA_A18_s32 a1, BatchA_A18_s32 a2,
                          BatchA_A18_s32 a3);
extern void set_hero_animation_pal(BatchA_A18_u8 *a0, BatchA_A18_s32 a1);

/* Starts an animation on the object, or passes the request on when it is in another mode (PAL). */
void moby_start_or_forward_anim_pal(Moby *moby, BatchA_A18_s32 anim_or_arg, BatchA_A18_s32 arg2, float speed) {
    if (moby->command == 0) {
        if (moby->next_seq != anim_or_arg) {
            anim_start_blended_pal(moby, anim_or_arg, arg2, (BatchA_A18_s32)speed);
        }
    } else {
        set_hero_animation_pal((BatchA_A18_u8 *)anim_or_arg, arg2);
    }
}

/* the object's scale angles are re-submitted in degrees, then the matrix is rebuilt */
void moby_apply_pending_speed_limits_pal(Moby *moby) {
    ReceiverBotVars *vars = moby->pvars;
    if (moby->group != 0xFF) {
        if (vars->unk_39D[2] != 0) {
            moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(1)) * vars->accel,
                          PAL_SPEED(PER_SEC(1)) * vars->speed,
                          PAL_ACCEL(DEG_PER_SEC_SQ(1)) * vars->turn_accel,
                          PAL_SPEED(DEG_PER_SEC(1)) * vars->turn_speed);
            fast_dec_word_timer(*(void **)vars->unk_388);
        }
    }
    vars->unk_39D[2] = 0;
}
