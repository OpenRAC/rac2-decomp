#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/gameplay.h"

extern s16 moby_get_vars_counter(char *);
extern char *g_moby_l02_list_head __attribute__((sda));
extern void moby_copy_sub_byte_40_to_25(char *);
extern void moby_copy_vars_byte_40_to_25(char *);
extern void moby_raise_state_to_eight(char *);
extern void moby_raise_state_to_eight_copy(char *);
extern void moby_release_slots_retire(char *);
extern void fade_reduce_by_10000(char *);

/* Walks the list of objects at g_moby_l02_list_head (linked through +0x28) and hands each one to the
   handler of its kind, the half-word at +0xAA. */
void arena_notify_mobys_challenge_start_pal(void) {
    Moby *moby;

    for (moby = g_moby_l02_list_head; moby != 0; moby = moby->next) {
        switch (moby->oclass) {
        case MOBY_CLASS_SHEEP:
            explosion_effect_update(moby);
            break;
        case MOBY_CLASS_DARK_SHEEP:
            moby_explode_and_hurt_nearby(moby);
            break;
        case MOBY_CLASS_SYNTHENOID:
            moby_copy_sub_byte_40_to_25(moby);
            break;
        case MOBY_CLASS_KILONOID:
            moby_copy_vars_byte_40_to_25(moby);
            break;
        case MOBY_CLASS_MINITURRET:
            moby_raise_state_to_eight(moby);
            break;
        case MOBY_CLASS_MEGATURRET:
            moby_raise_state_to_eight_copy(moby);
            break;
        case 0x326:
            moby_release_slots_retire(moby);
            break;
        case MOBY_CLASS_SHIELD_CHARGER:
        case MOBY_CLASS_TESLA_BARRIER:
            fade_reduce_by_10000(moby);
            break;
        case 0xAE0:
        case 0xAE1:
        case 0xAE2:
        case 0xAEC:
        case 0xB06:
        case 0xB09:
        case 0xCC0:
        case 0xCC1:
        case 0xCC2:
        case 0xCC3:
        case 0xCC4:
        case 0xCC5:
        case 0xCC6:
        case 0xCC7:
        case 0xCC8:
        case 0xCC9:
        case MOBY_CLASS_AMMO:
            DeleteMoby(moby);
            break;
        }
    }
}
