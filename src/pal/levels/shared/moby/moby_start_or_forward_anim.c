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
extern void anim_start_blended_pal(u8 *a0, s32 a1, s32 a2,
                          s32 a3);
extern void set_hero_animation_pal(u8 *a0, s32 a1);

/* Starts an animation on the object, or passes the request on when it is in another mode (PAL). */
void moby_start_or_forward_anim_pal(Moby *moby, s32 anim_id, s32 start_frame, float blend_frames) {
    if (moby->command == 0) {
        if (moby->next_seq != anim_id) {
            anim_start_blended_pal(moby, anim_id, start_frame, (s32)blend_frames);
        }
    } else {
        set_hero_animation_pal((u8 *)anim_id, start_frame);
    }
}

/* the object's scale angles are re-submitted in degrees, then the matrix is rebuilt */
void moby_apply_pending_speed_limits_pal(Moby *moby) {
    ReceiverBotVars *vars = moby->pvars;
    if (moby->group != 0xFF) {
        if (vars->has_new_limits) {
            moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(1)) * vars->accel,
                          PAL_SPEED(PER_SEC(1)) * vars->speed,
                          PAL_ACCEL(DEG_PER_SEC_SQ(1)) * vars->turn_accel,
                          PAL_SPEED(DEG_PER_SEC(1)) * vars->turn_speed);
            fast_dec_word_timer(vars->unk_388);
        }
    }
    vars->has_new_limits = 0;
}
