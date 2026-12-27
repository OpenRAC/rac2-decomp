#include "common.h"
#include "pvars/teleporter.h"
#include "structs/moby.h"
#include "game/gameplay.h"


/* Shows the help message that matches the moby's state value (USA v2.00). */
void hud_show_message_for_state_us2(Moby *object) {
    int message_state = ((TeleporterVars *)object->pvars)->selector;
    int message_id;

    switch (message_state) {
    case 1:
        message_id = 0x130B;
        break;
    case 3:
        message_id = 0x133B;
        break;
    case 4:
        message_id = 0x1348;
        break;
    case 5:
        message_id = 0x133D;
        break;
    case 6:
        message_id = 0x1344;
        break;
    case 7:
        message_id = 0x1345;
        break;
    case 8:
        message_id = 0x1346;
        break;
    case 9:
        message_id = 0x1347;
        break;
    case 0:
    case 2:
    default:
        message_id = 0x12E5;
        break;
    }
    TryClaimNotice(0xB, message_id, 1);
}
