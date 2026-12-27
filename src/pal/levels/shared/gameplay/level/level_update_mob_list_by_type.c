#include "common.h"
#include "moby_classes.h"
#include "structs/mob_list.h"
#include "game/animation.h"
#include "game/math.h"
/* level_update_mob_list_by_type_pal, the PAL copy of level_update_mob_list_by_type: the same C, where the alpha becomes
   0.07330384f and the type 0xFA0 test also needs g_current_level != 0x33. */
#include "structs/moby.h"


/* the list of mobs: every level has it at its own address */
extern MobList g_level_update_mob_list;

extern int g_current_level MACRO_ADDR;

extern void update_equipment_pieces_pal(void *mob);

/* Walks the list of mobs: the ones of type 0xE29 get the 0x800 flag, the ones of type
   0xD54 are handed to update_equipment_pieces_pal, and the ones of type 0xFA0 with a 0x68 pointer
   get that pointer's block (from +0xC) to math_store_angle_update_result, unless g_current_level is 0x33. */
void level_update_mob_list_by_type_pal(void) {
    s32 i;

    anim_start_startup_animations();
    for (i = 0; i < g_level_update_mob_list.count; i++) {
        MobList *list = &g_level_update_mob_list;
        Moby *mob = (Moby *)*(list->mobs + i);

        if (mob != 0 && mob->oclass == 0xE29) {
            mob->flags |= 0x800;
        }
        if (mob->oclass == MOBY_CLASS_PLAYER_SHIP) {
            update_equipment_pieces_pal(mob);
        }
        if (mob != 0 && mob->oclass == MOBY_CLASS_TV_SCREENS && g_current_level != 0x33 && (u32)mob->pvars != 0) {
            math_store_angle_update_result(mob, (void *)((u8 *)(u32)mob->pvars + 0xC), 0x80AAAAD2, 0x80396464, 0.07330384f);
        }
    }
}
