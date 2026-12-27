#include "common.h"
#include "units.h"
#include "enums/level.h"
#include "structs/mob_list.h"
#include "structs/moby.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/moby.h"

extern MobList g_mob_list_l14;

/* sda in this -G0 unit gives the bare-symbol load: retail has it as `lui`/`lw` in the loop and after
   it and, as the filler of the first branch's delay slot, as the one-instruction `$gp` form gas
   makes of it there. */
extern int g_current_map_index __attribute__((sda));

extern void UpdateEquipmentPieces_us2(void *);

/* Per-frame level update for Aranos Prison (USA v2.00): runs the startup animations, patches
   the mobs in the list and, on map 0xE, emits the scaled-object particles. */
/* level_process_mob_list_us2, the USA v2.00 copy of level_process_mob_list: the same C, where the 0xFA0 mobs' call
   is skipped in game state 0x33, UpdateEquipmentPieces becomes UpdateEquipmentPieces_us2, and the mob pointer is read as
   base + i * 4 + 0x18C rather than g_mob_list_l14.mobs[i], as in level_process_mob_list_pal. */
void level_process_mob_list_us2(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < g_mob_list_l14.count; i++) {
        Moby *mob = ((MobList *)((u8 *)&g_mob_list_l14 + i * 4))->mobs[0];

        if (mob != 0 && mob->oclass == 0xE29 /* moby class 3625 */)
            mob->flags |= 0x800;
        if (mob->oclass == 0xD54 /* moby class 3412 */)
            UpdateEquipmentPieces_us2(mob);
        if (mob != 0 && mob->oclass == MOBY_CLASS_TV_SCREENS && g_current_map_index != 0x33 && (u32)mob->pvars != 0)
            math_store_angle_update_result(mob, (u8 *)(u32)mob->pvars + 0xC, 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
    }
    if (g_current_map_index == LEVEL_ARANOS_PRISON && g_mob_list_l14.mode == 0) {
        moby_copy_group_word_to_members();
        EmitScaledObjectParticles(*(int *)((char *)&g_mob_list_l14 + 0x194));
    }
}
