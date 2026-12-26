#include "common.h"
#include "structs/moby.h"

/* func_US2_L13_00307BE0, the v2.00 copy of func_L13_00306F38: the same C, with a game-state
   test added before the third call. Setting `wanted` ahead of the field read gives the 0xFA0
   constant a longer life, so loop.c hoists it in its first pass and 0x33 in its second. */

typedef struct {
    unsigned char pad00[0x30];
    int mode;
    unsigned char pad34[0x44 - 0x34];
    short count;
    unsigned char pad46[0x18C - 0x46];
    Moby *mobs[1];
} MobList;

extern MobList ref_L13_00306F38_00;
extern int g_current_map_index __attribute__((sda));
extern void anim_start_startup_animations(void);
extern void UpdateEquipmentPieces(void *);
extern void math_store_angle_update_result(void *, void *, int, int, float);
typedef struct { unsigned char pad[0x7C]; short f7C; } ObjectView;

/* Sets up the level's objects each load: shows some, runs setup on others, and prepares two special ones. (USA v2.00) */
void boldan_init_level_objects_us2(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < ref_L13_00306F38_00.count; i++) {
        Moby *mob = ref_L13_00306F38_00.mobs[i];

        if (mob != 0 && mob->oclass == 0xE29)
            mob->flags |= 0x800;
        if (mob->oclass == 0xD54)
            UpdateEquipmentPieces(mob);
        if (mob != 0) {
            int wanted = 0xFA0;

            if (mob->oclass == wanted && g_current_map_index != 0x33 && (unsigned int)mob->pvars != 0)
                math_store_angle_update_result(mob, (unsigned char *)(unsigned int)mob->pvars + 0xC, 0x80AAAAD2, 0x80396464, 0.0610865355f);
        }
    }
    if (g_current_map_index == 0xD) {
        switch (ref_L13_00306F38_00.mode) {
        case 0:
            (*(ObjectView **)((char *)&ref_L13_00306F38_00 + 0x1A0))->f7C = 7;
            (*(ObjectView **)((char *)&ref_L13_00306F38_00 + 0x1A4))->f7C = 7;
            break;
        case 1:
            (*(ObjectView **)((char *)&ref_L13_00306F38_00 + 0x19C))->f7C = 7;
            (*(ObjectView **)((char *)&ref_L13_00306F38_00 + 0x1A0))->f7C = 7;
            break;
        }
    }
}
