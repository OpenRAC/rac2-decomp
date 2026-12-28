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

extern void resident_msg_box_init_short_alt_jp(void *first, int second);

/* Looks up an entry by index and passes it on with one more value. */
void msg_box_show_short_text_id_jp(int first, int second)
{
    resident_msg_box_init_short_alt_jp(GetLocalizedString(first), second);
}
