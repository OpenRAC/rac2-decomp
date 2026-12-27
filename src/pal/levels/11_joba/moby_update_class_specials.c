#include "common.h"

#include "moby_classes.h"
#include "structs/moby.h"
#include "game/moby.h"
extern s8 *g_joba_moby_list_head;
extern s8 g_impact_effect_data[];
extern void moby_release_slots_retire(void *);
extern void moby_call_helper_10000_pal(void *);
extern void moby_raise_state_to_8_l00(void *);
extern void moby_raise_state_to_eight_copy(void *);
extern void moby_disable_to_idle(void *);
extern void explosion_effect_update_pal(void *);
extern void moby_explode_and_hurt_nearby_pal(void *);

/* Walks the level's moby list and calls the per-class special update for each class that has
   one (decoys, sheep, turrets, tesla barriers and so on). */
void moby_update_class_specials_pal(s32 param) {
    Moby *moby;
    s16 class_id;

    moby = g_joba_moby_list_head;
    if (moby != 0) {
        do {
            class_id = moby->oclass;
            switch (class_id) {
            case MOBY_CLASS_DECOY:
                moby_queue_hit(moby, param, 0x10000, moby->position, g_impact_effect_data, 100.0f);
                break;
            case MOBY_CLASS_SHEEP:
                explosion_effect_update_pal(moby);
                break;
            case MOBY_CLASS_DARK_SHEEP:
                moby_explode_and_hurt_nearby_pal(moby);
                break;
            case MOBY_CLASS_SYNTHENOID:
                moby_copy_sub_byte_40_to_25(moby);
                break;
            case MOBY_CLASS_KILONOID:
                moby_copy_vars_byte_40_to_25(moby);
                break;
            case MOBY_CLASS_MINITURRET:
                moby_raise_state_to_8_l00(moby);
                break;
            case MOBY_CLASS_MEGATURRET:
                moby_raise_state_to_eight_copy(moby);
                break;
            case MOBY_CLASS_NANOTECH_BALL:
                moby_release_slots_retire(moby);
                break;
            case MOBY_CLASS_SHIELD_CHARGER:
            case MOBY_CLASS_TESLA_BARRIER:
                moby_call_helper_10000_pal(moby);
                break;
            case 0xE20:
                moby_disable_to_idle(moby);
                break;
            case 0xAE0:
            case 0xAE1:
            case 0xAE2:
            case 0xAEC:
            case 0xB06:
            case 0xB09:
            case 0xCC0 ... 0xCC9:
            case MOBY_CLASS_AMMO:
                DeleteMoby(moby);
                break;
            default:
                break;
            }
            moby = moby->next;
        } while (moby != 0);
    }
}
