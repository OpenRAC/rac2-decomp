#include "common.h"
#include "structs/vector.h"
#include "pvars/lift_scene.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/camera.h"
#include "game/math.h"

extern float g_searchlight_effect_x __attribute__((sda));
extern float g_searchlight_effect_y __attribute__((sda));
extern void *cam_alloc_override_slot_pal(int size);

/* Scans the four slot words at state+0x20; at the first one that is set and passes IsPointInCuboid,
   makes sure the pool record at state+0x14 exists and writes g_searchlight_effect_x/BC into its first two
   floats. If none passes, frees the record. */
void part_update_slot_triggered_record_pal(Moby *self)
{
    LiftSceneVars *vars = self->pvars;
    int *cuboid_id = (int *)vars->cuboids;
    int i;

    for (i = 0; i < 4; i++, cuboid_id++) {
        if (*cuboid_id != -1 && IsPointInCuboid(g_hero.motion.pos, *cuboid_id) != 0) {
            if (vars->searchlight == 0) {
                vars->searchlight = cam_alloc_override_slot_pal(5);
            }
            (((Vec2f *)vars->searchlight))->x = g_searchlight_effect_x;
            (((Vec2f *)vars->searchlight))->y = g_searchlight_effect_y;
            return;
        }
    }

    if (vars->searchlight != 0) {
        cam_end_override(vars->searchlight);
        vars->searchlight = 0;
    }
}
