#include "common.h"
#include "units.h"
#include "structs/mob_list.h"
#include "structs/moby.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/particles.h"

/* the list of mobs: level 04 has it at 0x001BD3C0, every level at its own address */
extern MobList g_level_update_mob_list;

extern s32 g_current_map_index MACRO_ADDR;

/* shared callees, named by their catalogue rows */
extern void UpdateEquipmentPieces_us2(void *mob);

void level_update_mob_list_by_type_us2(void) {
    s32 i;

    anim_start_startup_animations();
    for (i = 0; i < g_level_update_mob_list.count; i++) {
        Moby *mob = g_level_update_mob_list.mobs[i];

        if (mob != 0 && mob->oclass == 0xE29 /* moby class 3625 */) {
            mob->flags |= 0x800;
        }
        if (mob->oclass == 0xD54 /* moby class 3412 */) {
            UpdateEquipmentPieces_us2(mob);
        }
        if (mob != 0) {
            s32 type = 0xFA0;

            if (mob->oclass == type && g_current_map_index != 0x33 && (u32)mob->pvars != 0) {
                math_store_angle_update_result(mob, (void *)((u8 *)(u32)mob->pvars + 0xC), 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
            }
        }
    }
}
