#include "common.h"
#include "pvars/blast_shell.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/save.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"

/* Draws the Mini-Nuke blast when it is close to the camera, or removes it if its data is gone. */
void mini_nuke_blast_draw(Moby *object)
{
    BlastShellVars *data;
    Vec4f local;
    int result;

    data = object->pvars;
    if (save_is_record_value(object->oclass, data->entity_slot) == 0) {
        blast_clear_state();
        DeleteMoby(object);
        return;
    }
    vec_copy(&local, object->position);
    local.w = 2.0f;
    result = fast_bsphere_check(&local, 100.0f);
    if (result != -1) {
        if (object->state != 6) {
            blast_draw_ring_mesh_large(object);
            blast_draw_ring_mesh_small(object);
            blast_draw_screen_flash(object);
        }
        blast_draw_shell_mesh(object);
        blast_draw_ripple_mesh(object);
        blast_draw_records(object);
    }
}
