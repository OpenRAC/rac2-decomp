#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyWakeVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x62];
    /* 0x88 */ s16 unk_88;
    /* 0x8A */ u8 pad_8A[0xA];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ u8 pad_98[0x68];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ u8 pad_104[0x38];
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ u8 pad_140[0x22C];
    /* 0x36C */ s32 path_id;
    /* 0x370 */ u8 pad_370[0x10];
    /* 0x380 */ s32 unk_380;
    /* 0x384 */ u8 pad_384[0x30];
    /* 0x3B4 */ s32 link_index;
} MobyWakeVars;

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
    MobyWakeVars *state = object->pvars;
    u8 *source;
    Moby *target;
    if (state->link_index == -1) return;
    source = g_moby_l18_table + (state->link_index << 8);
    qcopy(object->position, (source + 0x10));
    qcopy(object->rot, (source += 0xF0));
    ((u8 *)state)[0x2E] = 1;
    ((u8 *)state)[0x6A] = 0;
    state->unk_88 = 0;
    state->unk_20 = (float)state->unk_24;
    state->unk_94 = 0;
    object->hit_slot = MOBY_NO_HIT;
    moby_start_or_forward_anim_pal(object, 7, 0, 1.0f);
    object->anim_speed = 0.1f;
    state->unk_13C = state->unk_380;
    moby_set_path(object, state->path_id, -1);
    object->collision = 0;
    object->unk_7F = 0;
    ((ObjectFlagsPrefix *)object)->flags &= ~0x1000;
    if (!(((u8 *)state)[0x3B1] & 0x80)) fast_dec_byte_timer((u8 *)state + 0x3B1);
    state->unk_100 = 0.7f;
    if (state->link_index != -1 && (target = (u8 *)((state->link_index << 8) + (u32)g_moby_l18_table), target->oclass) == 0x114D && target->state != MOBY_FREE && target->state != MOBY_DELETED) {
        u8 *entities;
        s32 link_index;
        object->in_view = 0;
        ((ObjectFlagsPrefix *)object)->flags |= 1;
        entities = g_moby_l18_table;
        link_index = state->link_index;
        *(u8 **)((LinkEntityPrefix *)((link_index << 8) + (u32)entities))->state = object;
        object->anim_speed = 1.0f;
        moby_set_state(object, 0, 11);
    } else {
        moby_fuse_linked_objects(object, object->position, object->rot, 0, 0);
        moby_set_state(object, 0, 14);
    }
}
