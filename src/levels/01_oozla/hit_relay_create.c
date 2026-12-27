#include "common.h"
#include "moby_classes.h"
#include "pvars/relay_helper.h"
#include "structs/moby.h"
#include "game/moby.h"


/* Spawns a helper object linked to a parent object and puts it at the given position. Returns the new object, or nothing if it could not be made. */
void *hit_relay_create(Moby *parent, void *position, u32 param, f32 size_scale, f32 extra_value) {
    Moby *spawned = (u8 *)CreateMoby(MOBY_CLASS_HIT_RELAY);
    RelayHelperVars *vars;

    if (spawned != 0) {
        spawned->update_dist = parent->update_dist;
        vars = spawned->pvars;
        spawned->draw_dist = (u16)parent->draw_dist;
        spawned->in_view = 1;
        spawned->state = 0;
        vars->parent = (u32)parent;
        spawned->scale = spawned->pclass->scale * size_scale;
        qcopy(spawned->position, position);
        if (parent != 0) {
            vars->parent_class = parent->oclass;
        }
        vars->damage_scale = extra_value;
        vars->joint_index = param;
        refresh_moby_spatial_bounds(spawned);
    }
    return spawned;
}
