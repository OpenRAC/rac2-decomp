#include "common.h"
#include "enums/progress_flag.h"
#include "structs/cuboid.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/mob_list.h"
#include "structs/hero.h"
#include "pvars/boldan_linked_door.h"
#include "pvars/boldan_progress_flags_from_triggers.h"
#include "pvars/cam_value_from_trigger_boxes.h"
#include "pvars/lift_arm.h"
#include "pvars/lift_arm_tilt_up.h"
#include "pvars/rising_platform3826.h"
#include "pvars/rising_platform_sound.h"
#include "pvars/toggle_switch_trigger_boxes.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/animation.h"

/* Spins the object a small step around its vertical axis each frame. */
void moby_spin_yaw_jp(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], PER_SEC(DEG(60)));
}

/* Spins the object a small step around its vertical axis each frame. */
void moby_spin_yaw_alt_jp(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], PER_SEC(DEG(60)));
}
