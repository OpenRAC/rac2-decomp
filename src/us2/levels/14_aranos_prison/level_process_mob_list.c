#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"


typedef struct {
    u8 pad00[0x30];
    s32 mode;
    u8 pad34[0x44 - 0x34];
    s16 count;
    u8 pad46[0x18C - 0x46];
    Moby *mobs[1];
} MobList;

extern MobList g_l14_mob_list;

/* sda in this -G0 unit gives the bare-symbol load: retail has it as `lui`/`lw` in the loop and after
   it and, as the filler of the first branch's delay slot, as the one-instruction `$gp` form gas
   makes of it there. */
extern int g_current_map_index __attribute__((sda));

extern void anim_start_startup_animations(void);

extern void UpdateEquipmentPieces_us2(void *);

extern void math_store_angle_update_result(void *, void *, int, int, float);

extern void moby_copy_group_word_to_members(void);

extern void EmitScaledObjectParticles(int);

/* Per-frame level update for Aranos Prison (USA v2.00): runs the startup animations, patches
   the mobs in the list and, on map 0xE, emits the scaled-object particles. */
/* func_US2_L14_00305238, the USA v2.00 copy of func_L14_00304588: the same C, where the 0xFA0 mobs' call
   is skipped in game state 0x33, func_002E64A0 becomes func_US2_002E72D8, and the mob pointer is read as
   base + i * 4 + 0x18C rather than ref_L14_00304588_00.mobs[i], as in func_PAL_L14_00306108. */
void level_process_mob_list_us2(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < g_l14_mob_list.count; i++) {
        Moby *mob = ((MobList *)((u8 *)&g_l14_mob_list + i * 4))->mobs[0];

        if (mob != 0 && mob->oclass == 0xE29)
            mob->flags |= 0x800;
        if (mob->oclass == 0xD54)
            UpdateEquipmentPieces_us2(mob);
        if (mob != 0 && mob->oclass == MOBY_CLASS_TV_SCREENS && g_current_map_index != 0x33 && (u32)mob->pvars != 0)
            math_store_angle_update_result(mob, (u8 *)(u32)mob->pvars + 0xC, 0x80AAAAD2, 0x80396464, 0.061086535f);
    }
    if (g_current_map_index == 0xE && g_l14_mob_list.mode == 0) {
        moby_copy_group_word_to_members();
        EmitScaledObjectParticles(*(int *)((char *)&g_l14_mob_list + 0x194));
    }
}
