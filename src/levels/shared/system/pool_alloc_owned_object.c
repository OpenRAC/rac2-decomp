#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/ui.h"
extern void STUB_printf(const char *format, ...);
extern char g_str_pool_alloc_child_debug[];
extern char g_str_pool_alloc_owner_debug[];
extern int g_level_frame_count_l08 MACRO_ADDR;

/* Bounded view of the owner's two pool slots and their status bytes. */
typedef struct {
    u8 unknown00[0x131];
    u8 activeCount;
    u8 unknown132;
    u8 smallScale;
    int slots[2];
} PoolSlotsPrefix;

/* Takes a free object from the owner's two pool slots, sets it up at the given position facing
   the given direction, and returns it (or 0 if none is free). */
u8 *pool_alloc_owned_object(Moby *owner, VecQuad *position, float *direction)
{
    Moby *child;
    PoolSlotsPrefix *vars;
    TargetInfo *part;
    u8 *result;
    u8 *head_part;
    int i;
    if (owner == 0)
        return 0;
    vars = owner->pvars;
    child = 0;
    for (i = 0; i < 2; i++) {
        if (GetFirstMobyInGroup(&child, vars->slots[i], 1, 1) != 0)
            continue;
        vars->activeCount++;
        {
            u8 *new_object = child;
            *(VecQuad *)(new_object + 0x10) = *position;
            *(int *)(new_object + 0x1c) = 0;
        }
        child->state = 0;
        child->command = 0;
        child->flags = child->pclass->flags;
        child->scale = child->pclass->scale;
        child->update_dist = 255;
        child->draw_dist = 255;
        child->in_view = 1;
        if (((MobyClass *)(*(u8 * *)&child->pclass))->glow_color != 0)
            child->flags |= MOBY_GLOWS;
        if (((MobyClass *)(*(u8 * *)&child->pclass))->has_shadow != 0)
            child->flags |= MOBY_HAS_SHADOW;
        child->occlusion = 0x7f80;
        child->bounds_frame = 255;
        child->lod_dist = 255;
        child->hit_slot = 255;
        child->seq = 0;
        child->next_seq = 0;
        child->frame = 0;
        child->next_frame = 1;
        child->anim_time = 0.0f;
        child->anim_speed = 1.0f;
        child->blend_from_seq = 0;
        child->state_time = 0;
        child->death_count = 0;
        child->rot[0] = 0.0f;
        child->rot[1] = 0.0f;
        child->rot[2] = fast_arc_tan(direction[0], direction[1]);
        head_part = (u8 *)moby_get_hit_reaction(child);
        if (head_part != 0)
            vec_copy(head_part + 0x80, direction);
        else
            STUB_printf(g_str_pool_alloc_child_debug, child->oclass, child->uid, g_level_frame_count_l08);
        if (vars->smallScale)
            child->scale = child->pclass->scale * 0.1f;
        if (owner->bolts < child->bolts)
            child->bolts = owner->bolts;
        owner->bolts -= child->bolts;
        if (owner->bolts < 0)
            owner->bolts = 0;
        child->parent = owner;
        child->anim_trigger_count = 0;
        child->loop_sound = 255;
        child->sound_slot = 255;
        update_moby_animation_state(child);
        child->collision = child->pclass->collision;
        moby_copy_hero_light(child);
        refresh_moby_spatial_bounds(child);
        result = child;
        part = (u8 *)moby_get_target_info(result);
        if ((unsigned char *)part != 0) {
            part->unk_24 = 0;
            part->unk_20 = 0;
            part->health = part->max_health;
        }
        return result;
    }
    STUB_printf(g_str_pool_alloc_owner_debug, owner->uid, g_level_frame_count_l08);
    return 0;
}
