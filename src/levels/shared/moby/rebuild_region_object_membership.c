#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/collision.h"
#include "game/math.h"

extern unsigned char *g_areas_l00[] __attribute__((sda));
/* Only the two entry words and the byte count are needed by the reset. */
typedef struct {
    int firstEntry;
    unsigned char count;
    unsigned char pad[3];
    int secondEntry;
} RegionMembers;
extern RegionMembers **g_area_members_l00[] __attribute__((sda));
extern Moby *g_moby_pool_start_l00[] __attribute__((sda));
extern short g_decoy_moby_index_list_l00[] __attribute__((sda));
extern short g_dark_sheep_moby_index_list_l00[] __attribute__((sda));
extern unsigned char *g_weapon_target_candidates_2_l00[];
extern int g_aim_target_count_l00[] __attribute__((sda));
extern void AppendIndexedObjectRecord(unsigned char *, int, int);

/* Rebuild each live region's resident/object membership lists for this frame. */
void RebuildRegionObjectMembership(void) {
    int region, index;
    Moby *object;
    /* Match the integer table-address arithmetic in AppendIndexedObjectRecord. */
    for (region = 0; region < *(int *)g_areas_l00[0]; ++region) {
        RegionMembers **members = (RegionMembers **)(region * 4 + (unsigned int)g_area_members_l00[0]);
        (*members)->firstEntry = 0;
        (*members)->secondEntry = 0;
        (*members)->count = 0;
        if (FastDecTimer((short *)(region * 0x30 + (unsigned int)g_areas_l00[0] + 0x3A))) continue;
        if (coll_point_inside_region(g_hero.motion.pos, region))
            AppendIndexedObjectRecord(g_hero.moby, region, 1);
        for (index = 1; index <= g_decoy_moby_index_list_l00[0]; ++index) {
            object = &g_moby_pool_start_l00[0][g_decoy_moby_index_list_l00[index]];
            if (object && object->oclass == MOBY_CLASS_DECOY &&
                object->state != MOBY_FREE && object->state != MOBY_DELETED && object->state == 3) {
                if (coll_point_inside_region(object->position, region))
                    AppendIndexedObjectRecord(object, region, 2);
            }
        }
        {
            int dynamicIndex;
            for (dynamicIndex = 0; dynamicIndex < g_aim_target_count_l00[0]; ++dynamicIndex) {
                if (coll_point_inside_region(g_weapon_target_candidates_2_l00[dynamicIndex] + 0x10, region))
                    AppendIndexedObjectRecord(g_weapon_target_candidates_2_l00[dynamicIndex], region, 3);
            }
        }
        for (index = 1; index <= g_dark_sheep_moby_index_list_l00[0]; ++index) {
            object = &g_moby_pool_start_l00[0][g_dark_sheep_moby_index_list_l00[index]];
            if (object && object->oclass == MOBY_CLASS_DARK_SHEEP &&
                object->state != MOBY_FREE && object->state != MOBY_DELETED) {
                if (coll_point_inside_region(object->position, region))
                    AppendIndexedObjectRecord(object, region, 4);
            }
        }
    }
    g_aim_target_count_l00[0] = 0;
}
