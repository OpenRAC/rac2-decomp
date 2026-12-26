#include "common.h"
#include "structs/weapon_row.h"
#include "game/hero.h"
#include "globals/hero_state_target_view.h"
#include "globals/item_matrix_buffers.h"

extern HeroStateTargetView g_hero_state_target_view;
extern int g_hero_item_anim_ids[2] __attribute__((sda));
extern ItemMatrixBuffers g_item_matrix_buffers[];
extern char *ref_L00_002AF3D8_0(int, int);
extern void ref_L00_002AF3D8_1(int, void *, int, int, int, int);

/* Creates the objects for the two item slots if they are missing, using the current item (PAL). */
void hero_create_item_slot_objects_pal(int inhibit, int request)
{
    int id, i;

    if (g_hero_state_target_view.disabled || !g_hero_state_target_view.enabled ||
        !g_hero_state_target_view.active || inhibit || !request)
        return;

    id = (&g_weapon_l00_table[g_item_slot_to_record[hero_slot_item_id(0)]])->fire_anim_arms;
    if (id == -1)
        return;

    for (i = 0; i < 2; i++) {
        char *object;

        if (g_hero_state_target_view.objects[i])
            continue;
        if (i == 1 && g_hero_state_target_view.mode != 2)
            break;

        object = ref_L00_002AF3D8_0(g_hero_state_target_view.resource, g_hero_item_anim_ids[i]);
        g_hero_state_target_view.objects[i] = object;
        if (object) {
            g_hero_state_target_view.pending = 0;
            *(int *)(object + 8) = 0;
            *(char **)(object + 0x38) = g_item_matrix_buffers[i].first;
            *(char **)(object + 0x3C) = g_item_matrix_buffers[i].second;
            ref_L00_002AF3D8_1(g_hero_state_target_view.resource, object, id, 0, 12, 1);
            *(float *)(object + 0x28) = 1.0f;
        }
    }
}
