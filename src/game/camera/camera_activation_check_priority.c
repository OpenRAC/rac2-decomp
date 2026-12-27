#include "names.h"
/* Camera activation priority check; corresponds to RAC1 Camera_ActivationCheckPriority. */
#include "common.h"
#include "structs/hero.h"
#include "game/math.h"
#include "structs/camera.h"
#include "globals/rail_entry.h"

extern CameraType g_camera_types[];
extern CameraDef *g_camera_defs __attribute__((section(".sdata")));
extern RailEntry *g_rails __attribute__((section(".sdata")));
/* Returns 1 if camera record `camera` may take over from `active_camera` (which may be null),
   else 0. A per-class check can decide first; otherwise the activation type, priority and, for
   some types, the hero's position or requested camera decide. */
int Camera_ActivationCheckPriority(Camera *camera, Camera *active_camera) {
    unsigned char *activation = (unsigned char *)&camera->activation; /* activation[8]: priority, [9]: handoff_state */

    if (camera->priority == 0) return 0;
    /* The type's own check comes first; any other answer leaves it to the rule. */
    {
        int (*custom_check)(Camera *, Camera *) = g_camera_types[camera->type].check;
        if (custom_check) {
            switch (custom_check(camera, active_camera)) {
                case CAMERA_CHECK_NEVER: return 0;
                case CAMERA_CHECK_ALWAYS: return 1;
            }
        }
    }
    switch (*(int *)activation) {
        case 1:
        case 2:
            if (activation[9] == CAMERA_NOT_HANDED_OFF) return 0;
            /* fall through */
        case 0:
            if (!active_camera) return 1;
            if (active_camera->transition_state != CAMERA_TRANSITION_NONE) return 1;
            if (activation[8] > active_camera->priority) return 1;
            break;
        case 4: {
            CameraInfo *info = g_camera_defs[camera->def_index].info;
            if (active_camera && active_camera->transition_state == CAMERA_TRANSITION_NONE && !(activation[8] > active_camera->priority)) return 0;
            if (IsPointInCuboid(g_hero.motion.pos, info->clip_volume)) return 1;
            break;
        }
        case 7: {
            Hero *hero = &g_hero;
            short camera_id = camera->id;
            if (camera_id != hero->camera_id) return 0;
            if (active_camera->transition_state == CAMERA_TRANSITION_NONE && !(activation[8] > active_camera->priority)) return 0;
            if (camera_id != 3) return 1;
            {
                CameraDef *definition = &g_camera_defs[camera->def_index];
                int rail = definition->info->rule7_index;
                if (rail < 0 || (hero->rail_spline == g_rails[rail].path && hero->rail_off_frames == 0)) return 1;
            }
            break;
        }
    }
    return 0;
}
