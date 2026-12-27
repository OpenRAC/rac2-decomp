#include "common.h"
#include "structs/weapon_row.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "globals/hero_state_target_view.h"
#include "globals/item_matrix_buffers.h"

extern HeroStateTargetView g_hero_state_target_view;
extern int g_hero_item_anim_ids[2] __attribute__((sda));
extern ItemMatrixBuffers g_item_matrix_buffers[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 pad_0C[0x1C];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 pad_2C[0xC];
    /* 0x38 */ u8 *unk_38;
    /* 0x3C */ u8 *unk_3C;
} HeroCreateItemSlotObjectsObject;

/* Creates the objects for the two item slots if they are missing, using the current item (PAL). */
void hero_create_item_slot_objects_pal(int inhibit, int request)
{
    int id, i;

    if (g_hero_state_target_view.disabled || !g_hero_state_target_view.enabled ||
        !g_hero_state_target_view.active || inhibit || !request)
        return;

    id = (&g_weapon_table_l00[g_item_slot_to_record[hero_slot_item_id(0)]])->fire_anim_arms;
    if (id == -1)
        return;

    for (i = 0; i < 2; i++) {
        HeroCreateItemSlotObjectsObject *object;

        if (g_hero_state_target_view.objects[i])
            continue;
        if (i == 1 && g_hero_state_target_view.mode != 2)
            break;

        object = allocate_moby_animation_slot(g_hero_state_target_view.resource, g_hero_item_anim_ids[i]);
        g_hero_state_target_view.objects[i] = object;
        if (object) {
            g_hero_state_target_view.pending = 0;
            object->unk_08 = 0;
            object->unk_38 = g_item_matrix_buffers[i].first;
            object->unk_3C = g_item_matrix_buffers[i].second;
            initialize_moby_animation_blend(g_hero_state_target_view.resource, object, id, 0, 12, 1);
            object->unk_28 = 1.0f;
        }
    }
}
