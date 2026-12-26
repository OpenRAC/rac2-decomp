#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/swingshot_hook.h"
#include "structs/vector.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/moby.h"

/* Creates the Swingshot hook moby at the Swingshot's joint, linked to its owner (PAL build). */
s32 swingshot_hook_spawn_pal(Moby *swingshot, f32 length) {
    Moby *hook;
    SwingshotHookVars *hook_vars;

    hook = CreateMoby(MOBY_CLASS_SWINGSHOT_HOOK);
    if (hook != 0) {
        hook_vars = ((s32)hook->pvars);
        hook_vars->length = length;
        ((s32)hook_vars->swingshot) = swingshot;
        hook->update_dist = 0xFF;
        hook->draw_dist = 0xFF;
        ((s8)hook->in_view) = 1;
        set_moby_color(hook, 0x80, 0x80, 0x80);
        moby_transform_joint_to_world(swingshot, 0, (int)hook->position);
        (*(VecQuad *)hook->rot_rows) = (*(VecQuad *)swingshot->rot_rows);
        (*(VecQuad *)hook->rot_rows[1]) = (*(VecQuad *)swingshot->rot_rows[1]);
        (*(VecQuad *)hook->rot_rows[2]) = (*(VecQuad *)swingshot->rot_rows[2]);
        if (hook->next_seq != 0) {
            anim_start_blended(hook, 0, 0, 0x8);
        }
        refresh_moby_spatial_bounds(hook);
        ((s8)hook->state) = 0;
        hook->flags = hook->flags | 4;
    }
    return hook;
}
