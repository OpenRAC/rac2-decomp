#include "common.h"
#include "structs/hero.h"
#include "structs/weapon_row.h"
#include "structs/vector.h"
#include "game/hero.h"
#include "vector_math.h"
#include "game/gameplay.h"

extern void set_hero_animation_pal(void *a, void *b, float f);
typedef struct {
    char reserved00[5];
    unsigned char state;             
    char reserved06[2];
    float weight;
    char reserved0C[0x17];
    unsigned char animation;
    int reserved24;
    int loopCount;
    char reserved2C[0xC];
    unsigned char *firstMatrices;
    unsigned char *secondMatrices;
} HeldAnimationSlot;
typedef struct {
    char reserved00[0x1C];
    int category;
    char reserved20[8];
    int primaryAnimation, heldAnimation, alternateAnimation, flags;
    char reserved38[0xA8];
} HeldAnimationItem;
typedef struct {
    unsigned char first[0x600];
    unsigned char second[0x600];
} HeldMatrixBuffers;
extern HeldMatrixBuffers g_item_matrix_buffers[];
extern int D_L00_001A7D00[2] __asm__("D_L00_001A7D00__gp") __attribute__((section(".sdata")));
extern HeldAnimationSlot *allocate_moby_animation_slot(void *, int);
extern void initialize_moby_animation_blend(void *, HeldAnimationSlot *, int, int, int, int);

/* func_L00_002AF3D8 is defined in a sibling unit. */

/* starts the equipped item's animation: the hero's own animation in the default control mode,
 * otherwise a held animation in one slot (two for a dual item) with its matrix workspaces */
void start_equipped_item_animation_pal(void)
{
    int duration, item, primary, held, blendDuration, i;
    HeldAnimationSlot *slot;
    HeldAnimationItem *definition;

    item = hero_slot_item_id(0);
    if (item == -1 || item == 0)
        return;
    g_hero.item_anim_item_id = item;
    definition = (HeldAnimationItem *)&g_weapon_l00_table[g_item_slot_to_record[item]].is_weapon;
    primary = definition->primaryAnimation;
    held = definition->heldAnimation;
    if (g_hero.state.control_mode == 12)
        held = definition->alternateAnimation;
    g_hero.item_anim_active = 1;
    { int flags = definition->flags; g_hero.item_anim_held = flags; }
    duration = -1;
    if (g_weapon_l00_table[g_item_slot_to_record[item]].hold_type == 0)
        duration = 9;
    else if (primary == 0x36)
        duration = 2;
    else if (item == 0x24 || item == 0x1A)
        duration = 2;
    else if (item == 0x1E || item == 0x19 || item == 0x46)
        duration = 4;
    blendDuration = duration;
    if (blendDuration < 0)
        blendDuration = 9;
    hero_clear_slot_records();
    g_hero.idle_look_timer = math_random_int_range(75, 100);
    if (g_hero.state.control_mode == 0 && g_hero.item_near_wall == 0) {
        g_hero.item_hold_anim = primary;
        set_hero_animation_pal((void *)primary, 0, (float)duration);
        return;
    }
    if (held == -1)
        return;
    for (i = 0; i < 2 && (i != 1 || g_hero.item_hands == 2); i++) {
        if (g_hero.held_item_anim_blend[i])
            release_moby_animation_slot(g_hero.moby, &g_hero.held_item_anim_blend[i]);
        slot = allocate_moby_animation_slot(g_hero.moby, g_hero_item_anim_ids[i]);
        g_hero.held_item_anim_blend[i] = slot;
        if (slot) {
            g_hero.item_hold_anim = held;
            g_hero.item_anim_fade = 0;
            slot->weight = 1.0f;
            slot->firstMatrices = g_item_matrix_buffers[i].first;
            slot->secondMatrices = g_item_matrix_buffers[i].second;
            initialize_moby_animation_blend(g_hero.moby, slot, g_hero.item_hold_anim, 0, blendDuration, 1);
        }
    }
}
