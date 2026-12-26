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

extern void UpdateEquipmentPieces(void *);

extern void math_store_angle_update_result(void *, void *, int, int, float);

extern void moby_copy_group_word_to_members(void);

extern void EmitScaledObjectParticles(int);

/* func_PAL_L14_00306108, the PAL copy of func_L14_00304588: the same C, where the 0xFA0 mobs' call
   is skipped in game state 0x33 and its float argument scales by 6/5. As in func_PAL_L02_00302948,
   the mob pointer is read as base + i * 4 + 0x18C rather than ref_L14_00304588_00.mobs[i]. */
void level_process_mob_list_pal(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < g_l14_mob_list.count; i++) {
        Moby *moby = ((MobList *)((u8 *)&g_l14_mob_list + i * 4))->mobs[0];

        if (moby != 0 && moby->oclass == 0xE29)
            moby->flags |= 0x800;
        if (moby->oclass == 0xD54)
            UpdateEquipmentPieces(moby);
        if (moby != 0 && moby->oclass == MOBY_CLASS_TV_SCREENS && g_current_map_index != 0x33 && (u32)moby->pvars != 0)
            math_store_angle_update_result(moby, (u8 *)(u32)moby->pvars + 0xC, 0x80AAAAD2, 0x80396464, 0.07330384f);
    }
    if (g_current_map_index == 0xE && g_l14_mob_list.mode == 0) {
        moby_copy_group_word_to_members();
        EmitScaledObjectParticles(*(int *)((char *)&g_l14_mob_list + 0x194));
    }
}
