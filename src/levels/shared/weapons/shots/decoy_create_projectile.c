#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef struct { int active; unsigned char kind; char pad05[0xDB]; } WeaponRecord;
typedef struct { short count; short index[31]; } ProjectileList;
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_l00_table[];
extern ProjectileList g_decoy_moby_index_list MACRO_ADDR;
extern s32 D_L00_001B1E9C_base __asm__("D_L00_001B1E9C") MACRO_ADDR;
extern s16 D_L00_001B1FF0_list[] __asm__("D_L00_001B1FF0") MACRO_ADDR;
extern int part_alloc_effect_slot(void *, int, float, float, float);
extern void hero_copy_field_to_moby(u8 *);
extern void func_002A0F48(char *);
extern void RemoveMobyFromIndexList(int, unsigned short *), AddMobyToIndexList(int, short *, short);
/* Separate predicates match the weapon pool's two active families. */
static __inline__ int projectile_standard_weapon(void) {
    unsigned char *game = g_item_slot_to_record;
    WeaponRecord *entry = (WeaponRecord *)&g_weapon_l00_table[game[0x11]].is_weapon;
    int result;
    if (!entry->active) goto no;
    if (entry->kind != 2) {
        if (entry->kind != 1) goto no;
    }
    result = 1;
    return result;
no:
    result = 0;
    return result;
}
/* Returns 1 when the weapon record of item 0x11 is active and of kind 3 (probably its upgraded
   form). */
static __inline__ int projectile_upgraded_weapon(void) {
    unsigned char *slot_to_record = g_item_slot_to_record;
    WeaponRecord *entry = (WeaponRecord *)&g_weapon_l00_table[slot_to_record[0x11]].is_weapon;
    int result = 0;
    if (entry->active) result = entry->kind == 3;
    return result;
}
/* Creates a projectile and retires the oldest live entries when the shared list is full. */
char *decoy_create_projectile(char *position, char *direction) {
    Moby *actor = CreateMoby(MOBY_CLASS_DECOY);
    char *state;
    Moby *hero;
    Moby *oldest;
    int i, count, age, oldestAge;
    if (actor) {
        actor->update_dist = 0xFF;
        actor->draw_dist = 0x1FF;
        actor->flags |= MOBY_OWN_MATRIX;
        state = actor->pvars;
        qcopy(actor->position, position);
        qcopy(state + 0x10, direction);
        actor->state = 0;
        hero = g_hero.moby;
        qcopy(actor->rot_rows, hero->rot_rows);
        qcopy(actor->rot_rows[1], hero->rot_rows[1]);
        qcopy(actor->rot_rows[2], hero->rot_rows[2]);
        *(int *)(state + 0x30) = 0;
        *(int *)(state + 0x2C) = 0;
        *(int *)(state + 0x28) = 0;
        *(int *)(state + 0x20) = part_alloc_effect_slot(actor, 0, 1.0f, 1.0f, 1.0f);
        hero_copy_field_to_moby((u8 *)actor);
        *(unsigned char *)(state + 7) = 250;
        *(short *)(state + 0xC) = 4;
        *(short *)(state + 0xE) = 15;
        *(short *)state = 0;
        *(unsigned char *)(state + 8) = 0;
        *(unsigned char *)(state + 9) = 0;
        *(int *)(state + 0x44) = 0;
        *(int *)(state + 0x48) = 0;
        *(int *)(state + 0x4C) = 0;
        *(int *)(state + 0x40) = 0;
        *(int *)(state + 0x3C) = 0;
        *(int *)(state + 0x38) = 0;
        if (projectile_standard_weapon() || projectile_upgraded_weapon()) *(float *)(state + 0x24) = 60.0f;
        else *(float *)(state + 0x24) = 6.0f;
        while (D_L00_001B1FF0_list[0] >= 6) {
            unsigned char retired = 5;
            oldest = 0;
            oldestAge = 0;
            for (i = 1; i <= D_L00_001B1FF0_list[0]; i++) {
                Moby *candidate = (char *)(D_L00_001B1E9C_base + (D_L00_001B1FF0_list[i] << 8));
                if (candidate && candidate->oclass == MOBY_CLASS_DECOY && candidate->state < 4) {
                    age = *(int *)(candidate->pvars + 0x3C);
                    if (oldestAge <= age) { oldest = candidate; oldestAge = age; }
                }
            }
            if (oldest) {
                oldest->state = retired;
                RemoveMobyFromIndexList((int)oldest, (unsigned short *)&g_decoy_moby_index_list);
                *(int *)(oldest->pvars + 0x40) = 1;
            }
        }
        AddMobyToIndexList((int)actor, (short *)&g_decoy_moby_index_list, 31);
        func_002A0F48(actor);
    }
    return actor;
}
