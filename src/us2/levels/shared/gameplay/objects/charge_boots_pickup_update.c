#include "common.h"
#include "enums/item_id.h"
#include "enums/text_id_us2.h"
#include "game/moby.h"
#include "game/ui.h"
#include "vector_math.h"

#include "pvars/charge_boots_pickup.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/weapons.h"
#include "game/particles.h"
extern unsigned char g_has_charge_boots __attribute__((sda));

/* two-phase update on a record: phase 0 marks a byte with 255 and either runs a shared two-call teardown when a global latch byte is set and a sub-vars field is non-zero, or plays a mode/value pair plus a call; phase 1 runs a setup call and two float queries against a stored table and, when both are below 2.0, plays three fixed calls and either tears down or writes 120 into a sub-vars field */
void charge_boots_pickup_update_us2(Moby *arg)
{
    ChargeBootsPickupVars *object = arg->pvars;
    unsigned char phase = arg->state;

    switch (phase) {
    case 0:
        arg->update_dist = 255;
        if (g_has_charge_boots != 0 && object->message != 0) {
            DeleteMoby((char *)object->message);
            DeleteMoby(arg);
            return;
        } else {
            moby_set_state(arg, CHARGE_BOOTS_WAITS, -1);
            glow_effect_init_vars(arg);
        }
        break;
    case 1:
        glow_ring_effect_update(arg);
        if (vec_distance_xy(arg->position, g_hero.motion.pos) < 2.0f) {
            if (math_fabs(arg->position[2] - g_hero.motion.pos[2]) < 2.0f) {
                msg_box_show_short_text_id(TEXT_YOU_GOT_THE_CHARGE_BOOTS, -1);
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
