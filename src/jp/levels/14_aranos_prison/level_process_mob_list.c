#include "common.h"
#include "moby_classes.h"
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

extern void ship_update_parts_jp(void *);

/* Per-frame level update for Aranos Prison: runs the startup animations, patches
   the mobs in the list and, on map 0xE, emits the scaled-object particles. */
/* The Japanese copy of level_process_mob_list. */
void level_process_mob_list_jp(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < g_mob_list_l14.count; i++) {
        Moby *mob = ((MobList *)((u8 *)&g_mob_list_l14 + i * 4))->mobs[0];

        if (mob != 0 && mob->oclass == MOBY_CLASS_SCENE_ACTOR)
            mob->flags |= 0x800;
        if (mob->oclass == MOBY_CLASS_PLAYER_SHIP)
            ship_update_parts_jp(mob);
        if (mob != 0 && mob->oclass == MOBY_CLASS_TV_SCREENS && g_current_map_index != 0x33 && (u32)mob->pvars != 0)
            moby_pulse_glow(mob, (u8 *)(u32)mob->pvars + 0xC, 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
    }
    if (g_current_map_index == LEVEL_ARANOS_PRISON && g_mob_list_l14.mode == 0) {
        moby_copy_group_word_to_members();
        EmitScaledObjectParticles(*(int *)((char *)&g_mob_list_l14 + 0x194));
    }
}
