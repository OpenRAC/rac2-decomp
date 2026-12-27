#include "common.h"
#include "structs/path.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/math.h"

#include "structs/moby.h"

/* Advances the measured state machine of the given object. */
void rising_object_update_pal(Moby *object) {
    switch (object->state) {
    case 0:
        if (flag_is_third_pending_set(object) != 0)
            moby_set_state(object, 1, -1);
        break;
    case 1:
        if (object->position[2] < 160.0f)
            object->position[2] = object->position[2] + PAL_SPEED(PER_SEC(5));
        break;
    }
}
