#include "common.h"
#include "structs/moby.h"


typedef struct {
    unsigned char pad00[0x30];
    int mode;
    unsigned char pad34[0x44 - 0x34];
    short count;
    unsigned char pad46[0x18C - 0x46];
    Moby *mobs[1];
} MobList_PAL;

extern MobList_PAL ref_L09_002F8FD8_00;
extern int g_current_map_index __attribute__((sda));
extern void anim_start_startup_animations(void);
extern void update_equipment_pieces_pal(void *);
extern void math_store_angle_update_result(void *, void *, int, int, float);
extern void gfx_add_draw_callback_first(void *, void *);
extern void gfx_draw_state_nine_pulsing_quad_pal(void *);

/* func_PAL_L09_002FAA98, the PAL copy of func_L09_002F8FD8: the same C, with a game-state
   test before the 0xFA0 mob's call and its angle 0.0610865355f becoming 0.07330384f. */
void mob_list_update_flags_pal(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < ref_L09_002F8FD8_00.count; i++) {
        Moby *mob = ref_L09_002F8FD8_00.mobs[i];

        if (mob != 0 && mob->oclass == 0xE29)
            mob->flags |= 0x800;
        if (mob->oclass == 0xD54)
            update_equipment_pieces_pal(mob);
        if (mob != 0) {
            int class_id = 0xFA0;

            if (mob->oclass == class_id && g_current_map_index != 0x33 && (unsigned int)mob->pvars != 0)
                math_store_angle_update_result(mob, (unsigned char *)(unsigned int)mob->pvars + 0xC, 0x80AAAAD2, 0x80396464, 0.07330384f);
        }
    }
    if (g_current_map_index == 9 && ref_L09_002F8FD8_00.mode == 1)
        gfx_add_draw_callback_first(gfx_draw_state_nine_pulsing_quad_pal, *(void **)((char *)&ref_L09_002F8FD8_00 + 0x194));
}
