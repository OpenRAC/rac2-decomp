#include "common.h"
#include "pvars/swingshot.h"
#include "pvars/swingshot_hook.h"
#include "structs/hero.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/camera.h"
#include "vector_math.h"
#include "game/gameplay.h"

/* Updates the Swingshot hook. It copies the Swingshot's state into matching animations and removes itself when the Swingshot is gone (PAL build). */
void swingshot_hook_update_pal(Moby *hook)
{
    Moby *swingshot;
    SwingshotHookVars *hook_vars;
    int state;

    if (hook == 0)
        return;
    hook_vars = hook->pvars;
    if (hook_vars == 0)
        return;
    swingshot = hook_vars->swingshot;
    if (swingshot == 0 || swingshot->oclass != MOBY_CLASS_SWINGSHOT || swingshot->state == MOBY_FREE ||
        swingshot->state == MOBY_DELETED || ((SwingshotVars *)swingshot->pvars)->hook != hook)
        goto destroy;
    if ((swingshot->flags & MOBY_HIDDEN) || g_hero.hide_item != 0)
        hook->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
    else
        hook->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
    state = hook->state;
    switch (state) {
    case 0:
            if (hook->anim_flags & MOBY_ANIM_ENDED) {
                if (hook->next_seq != 1)
                    anim_start_blended(hook, 1, 0, 8);
                hook->state = 1;
                hook->anim_speed = 1.0f;
            }
            break;
    case 1:
            if (hook_vars->swingshot->state == SWINGSHOT_GRAPPLE_FLY) {
                if (hook->next_seq != 3)
                    anim_start_blended(hook, 3, 0, 8);
                hook->state = 3;
                hook->anim_speed = 1.0f;
            } else if (hook_vars->swingshot->state == SWINGSHOT_PUT_AWAY) {
                if (hook->next_seq != 2)
                    anim_start_blended(hook, 2, 0, 8);
                hook->state = 2;
                hook->anim_speed = 1.0f;
            }
            break;
    case 2:
            if (!(hook->anim_flags & MOBY_ANIM_ENDED))
                break;
        destroy:
            DeleteMoby(hook);
            return;
    case 3:
            if (hook->anim_flags & MOBY_ANIM_ENDED) {
                if (hook->next_seq != 4)
                    anim_start_blended(hook, 4, 0, 8);
                hook->state = 4;
            }
            break;
    case 4:
            if ((unsigned int)(hook_vars->swingshot->state - SWINGSHOT_GRAPPLE_HIT) < 3) {
                if (hook->next_seq != 5)
                    anim_start_blended(hook, 5, 0, 8);
                hook->state = 5;
            }
            break;
    case 5:
            if (hook->anim_flags & MOBY_ANIM_ENDED)
                hook->anim_speed = 0.0f;
            if ((unsigned int)(hook_vars->swingshot->state - SWINGSHOT_GRAPPLE_LET_GO) < 2) {
                hook->anim_speed = 1.0f;
                if (hook->next_seq != 7)
                    anim_start_blended(hook, 7, 0, 8);
                hook->state = 7;
            }
            break;
    case 7:
            if (!(hook->anim_flags & MOBY_ANIM_ENDED))
                break;
    default:
            if (hook->next_seq != 1)
                anim_start_blended(hook, 1, 0, 8);
            hook->state = 1;
    case 6:
            break;
    }
    refresh_moby_spatial_bounds_from_basis(hook);
}

extern Moby *g_turret_target_moby __attribute__((sda));
extern float g_draw_frame_time_ratio[] __attribute__((sda));

/* Waits to be hit or set off at random, then fades out and removes itself (PAL build). */
void moby_fade_out_update_pal(Moby *moby)
{
    if (g_turret_target_moby != 0)
        moby_carry_with_surface((char *)moby, g_turret_target_moby);
    switch (moby->state) {
    case 0:
        if (cam_moby_update(moby) != 0 ||
            (g_draw_frame_time_ratio[0] > 0.95f && math_random_int_below(10) == 0)) {
            moby_set_state(moby, 1, -1);
            moby->flags |= 0x2800;
        }
        break;
    case 1:
        cam_moby_update(moby);
        if (moby->alpha < 2)
            DeleteMoby(moby);
        else
            moby->alpha -= 2;
        break;
    }
}
