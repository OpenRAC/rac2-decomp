#include "include_asm.h"

#include "common.h"
#include "pvars/receiver_bot.h"
#include "structs/moby.h"

typedef struct { u8 reserved00[0x34]; u16 flags; } ObjectFlagsPrefix;
typedef struct { u8 reserved00[0x68]; u8 *state; } LinkEntityPrefix;
extern u8 *g_moby_l18_table MACRO_ADDR;
extern void moby_start_or_forward_anim_pal(u8 *, s32, s32, float);
extern s32 moby_set_path(u8 *, s32, s32);
extern s32 fast_dec_byte_timer(void *);
extern s32 moby_fuse_linked_objects(u8 *, void *, void *, s32, s32);
extern void moby_set_state(u8 *, s32, s32);

/* Wakes a linked enemy: moves it to its partner object and starts its first state, attached or free (PAL). */
void moby_wake_linked_enemy_pal(Moby *object)
{
    ReceiverBotVars *state = object->pvars;
    u8 *source;
    Moby *target;
    if (state->carrier_slot == -1) return;
    source = g_moby_l18_table + (state->carrier_slot << 8);
    qcopy(object->position, (source + 0x10));
    qcopy(object->rot, (source += 0xF0));
    state->info.morph = 1;
    state->reaction.phase = 0;
    state->reaction.flags = 0;
    state->info.health = (float)state->info.max_health;
    state->reaction.last_time = 0;
    object->hit_slot = MOBY_NO_HIT;
    moby_start_or_forward_anim_pal(object, 7, 0, 1.0f);
    object->anim_speed = 0.1f;
    state->move.area_path = state->walk_area;
    moby_set_path(object, state->start_path, -1);
    object->collision = 0;
    object->unk_7F = 0;
    ((ObjectFlagsPrefix *)object)->flags &= ~0x1000;
    if (!(state->spawn_kind & 0x80)) fast_dec_byte_timer(&state->spawn_kind);
    state->move.radius = 0.7f;
    if (state->carrier_slot != -1 && (target = (u8 *)((state->carrier_slot << 8) + (u32)g_moby_l18_table), target->oclass) == 0x114D && target->state != MOBY_FREE && target->state != MOBY_DELETED) {
        u8 *entities;
        s32 link_index;
        object->in_view = 0;
        ((ObjectFlagsPrefix *)object)->flags |= 1;
        entities = g_moby_l18_table;
        link_index = state->carrier_slot;
        *(u8 **)((LinkEntityPrefix *)((link_index << 8) + (u32)entities))->state = object;
        object->anim_speed = 1.0f;
        moby_set_state(object, 0, 11);
    } else {
        moby_fuse_linked_objects(object, object->position, object->rot, 0, 0);
        moby_set_state(object, 0, 14);
    }
}
