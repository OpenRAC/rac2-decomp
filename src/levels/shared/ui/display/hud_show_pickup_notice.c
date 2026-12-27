#include "common.h"
#include "enums/text_id.h"
#include "structs/moby.h"
#include "game/gameplay.h"


extern s32 g_pickup_notice_ids[];

/* Shows the pickup message for the item kind stored in the moby. */
void hud_show_pickup_notice(Moby *moby)
{
    s32 itemKind = *((s32 *)moby->pvars);

    if (itemKind == 0x18) {
        ForceClaimNotice(8, TEXT_COORDINATES_FOR_SLIM_COGNITO, 1);
    } else {
        ForceClaimNotice(8, g_pickup_notice_ids[itemKind - 1], 1);
    }
}
