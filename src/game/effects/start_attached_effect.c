#include "names.h"
/* func_0032D758: start an attached effect on an object, in the first free slot of the level's
   effect table. Its own unit because the slot array has its real type here, where 00327038.c
   only has an opaque search view of it. D_001A7A80 is reached by an unsplit lui/addiu pair. */
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"

/* Declarations */
extern s32 part_find_effect_slot_by_object(void *object);
/* func_0032D758's effect type rows, kind flags and per-bank effect parameters. */
typedef struct { int active; unsigned char type; char pad[0x47]; short kind; char tail[0x92]; } EffectType;
extern WeaponRow g_weapon_table[];
extern unsigned char g_movie_seen_flags[] MACRO_ADDR;
extern u8 g_item_slot_to_record[];
typedef struct { float scale; int ticks; char pad[8]; } EffectParams;
extern EffectParams g_effect_params_table[2][119];
extern float *moby_get_private_value_0(void *);
/* The matched slot consumer reads +0x0C as phase; creation clears its bits. */
typedef struct {
    int remaining, color, flags;
    union { float value; unsigned int bits; } phase;
    float rate;
    char *object;
    int tag, active;
} EffectSlot;
extern EffectSlot g_health_l00_drain_slots[];
extern void get_moby_color(void *, int *, int *, int *);

/* Returns 1 if the item's record is active and is of type 2, or is of type 1 and the item is 12,
   14, 17, 18 or 53. */
static __inline__ int EffectAlternate(int kind)
{
    EffectType *type = (EffectType *)&g_weapon_table[g_item_slot_to_record[kind]].is_weapon;
    if (type->active) {
        if (type->type == 2) return 1;
        if (type->type == 1) {
            int selected = 0;
            switch (kind) {
            case 12: case 14: case 17: case 18: case 53: selected = 1; break;
            }
            if (selected) return 1;
        }
    }
    return 0;
}

/* Returns 1 if the item's record is active and is of type 3. */
static __inline__ int EffectThird(int kind)
{
    EffectType *type = (EffectType *)&g_weapon_table[g_item_slot_to_record[kind]].is_weapon;
    int result = 0;
    if (type->active) result = type->type == 3;
    return result;
}

/* Attaches a timed health drain from the given weapon to a moby, using the first free of 30
   slots. It requires flag bit 3 to be set for the weapon and a target that is alive, damageable
   and not already affected. Returns 0 when it started and 1 otherwise. */
int StartAttachedEffect(Moby *target, int weapon_id, int tag)
{
    int base_weapon_id = g_weapon_table[weapon_id].prev_row;
    int result = 1, alternate;
    int i, red, green, blue;
    char *p;
    float *health;
    if (!base_weapon_id) base_weapon_id = weapon_id;
    if (!(g_movie_seen_flags[base_weapon_id] & 8)) return result;
    alternate = 0;
    if (EffectAlternate(base_weapon_id) || EffectThird(base_weapon_id)) alternate = 1;
    if (target->pclass->type != MOBY_TYPE_CREATURE) return 1;
    if (!(target->flags & MOBY_IS_TARGET)) return 1;
    if ((signed char)target->state < 0) return 1;
    if (!target->collision) return 1;
    health = moby_get_private_value_0(target);
    if (!health || *health <= 0.0f) return 1;
    if (part_find_effect_slot_by_object(target) != -1) return 1;
    for (i = 0; i < 30; i++) {
        EffectSlot *slot;
        int found;
        unsigned int flags;
        if (g_health_l00_drain_slots[i].object)
            continue;
        slot = &g_health_l00_drain_slots[i];
        found = 0;
        slot->object = target;
        slot->remaining = g_effect_params_table[alternate][weapon_id].ticks * 60;
        slot->rate = g_effect_params_table[alternate][weapon_id].scale * 0.01666667f;
        flags = target->flags;
        if (flags & 0x20) {
            char *colour = *(char **)(target->pvars + 0x10);
            if (colour && *(short *)colour) {
                red = *(unsigned char *)(colour + 4);
                green = *(unsigned char *)(colour + 5);
                blue = *(unsigned char *)(colour + 6);
                found = 1;
            }
        }
        if (!found) get_moby_color(slot->object, &red, &green, &blue);
        slot->phase.bits = 0;
        slot->flags = 0x8000;
        slot->color = (blue << 16) + (green << 8) + red;
        slot->tag = tag;
        slot->active = 1;
        result = 0;
        break;
    }
    return result;
}
