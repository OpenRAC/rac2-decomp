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

extern void resident_msg_box_init_short_alt_kr(void *first, int second);
extern void msg_box_show_text_id_kr(int first, int second, int third);

/* Looks up an entry by index and passes it on with one more value. */
void msg_box_show_short_text_id_kr(int first, int second)
{
    resident_msg_box_init_short_alt_kr(GetLocalizedString(first), second);
}

/* Passes three values on to another routine. */
void msg_box_show_localized_kr(int first, int second, int third) {
    msg_box_show_text_id_kr(first, second, third);
}
