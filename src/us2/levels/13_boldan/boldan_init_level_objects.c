#include "common.h"
#include "structs/mob_list.h"
#include "structs/moby.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/math.h"


extern MobList ref_L13_00306F38_00;
extern int g_current_map_index __attribute__((sda));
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
