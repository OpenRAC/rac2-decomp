#include "common.h"
#include "enums/item_id.h"
#include "enums/text_id_kr.h"
#include "structs/camera.h"
#include "structs/collision.h"
#include "units.h"
#include "pvars/charge_boots_pickup.h"
#include "pvars/charging_weapon.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/ui.h"
#include "game/particles.h"
#include "game/gameplay.h"
#include "game/weapons.h"

extern void msg_box_show_short_text_id_kr(int first, int second);

extern unsigned char g_has_charge_boots __attribute__((sda));

/* Updates the Charge Boots pickup (moby class 3696): when Ratchet walks up to it, the pickup sound plays and it is collected. */
void charge_boots_pickup_update_kr(Moby *arg)
{
    ChargeBootsPickupVars *object = arg->pvars;
    unsigned char state = arg->state;

    switch (state) {
    case 0:
        arg->update_dist = 255;
        if (g_has_charge_boots != 0 && object->message != 0) {
            DeleteMoby((char *)object->message);
            DeleteMoby(arg);
            return;
        } else {
            moby_set_state(arg, 1, -1);
            glow_effect_init_vars(arg);
        }
        break;
    case 1:
        glow_ring_effect_update(arg);
        if (vec_distance_xy(arg->position, g_hero.motion.pos) < 2.0f) {
            if (math_fabs(arg->position[2] - g_hero.motion.pos[2]) < 2.0f) {
                msg_box_show_short_text_id_kr(TEXT_YOU_GOT_THE_CHARGE_BOOTS, -1);
                give_item(ITEM_CHARGE_BOOTS);
                hero_equip_item(ITEM_CHARGE_BOOTS);
                if (object->message != 0) {
                    DeleteMoby((char *)object->message);
                    DeleteMoby(arg);
                    return;
                }
                object->message_frames = 120;
            }
        }
        break;
    }
}

typedef struct __attribute__((packed)) { unsigned char b[8]; } Blob8;
