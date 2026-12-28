#include "common.h"
#include "units.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/ui.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/save.h"
#include "game/text.h"
#include "game/moby.h"

extern void msg_box_show_text_id_jp(int first, int second, int third);

/* Passes three values on to another routine. */
void msg_box_show_localized_jp(int first, int second, int third) {
    msg_box_show_text_id_jp(first, second, third);
}
