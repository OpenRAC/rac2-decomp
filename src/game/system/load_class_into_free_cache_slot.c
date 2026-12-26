#include "common.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"


typedef struct Slot { int w; int rest[4]; } Slot;
typedef struct Table1 { char pad[19264]; Slot slots[48]; } Table1;
typedef struct Table2 { char pad[52]; int slots[4]; } Table2;
extern Table1 g_copy_setup_data;
extern Table2 g_load_slots;
extern int load_is_class_cached(int);
extern void load_class_into_cache_slot(int, int);

typedef struct { char pad[20]; int value; char rest[200]; } CacheRecord;
extern WeaponRow g_weapon_table[];
extern u8 g_item_slot_to_record[];
extern short g_sequence_active_flag;
extern int g_menu_choice_table __attribute__((sda));
extern int g_current_item_slot __attribute__((sda));

/* Loads the given item into a cache slot that the hero is not using right now. */
void LoadClassIntoFreeCacheSlot(int value)
{
    int primary_value, second_value, i, slot_a, slot_b;

    if (load_is_class_cached(value))
        return;
    if (g_sequence_active_flag)
        return;
    i = 0;
    {
        Hero *hero = &g_hero;
        int primary_index = hero->selected_item[0];
        int second_index = g_menu_choice_table;
        CacheRecord *rec = (CacheRecord *)&g_weapon_table[g_item_slot_to_record[primary_index]].is_weapon;
        CacheRecord *rec2 = (CacheRecord *)&g_weapon_table[g_item_slot_to_record[second_index]].is_weapon;

        primary_value = rec->value;
        second_value = rec2->value;
    }
    if (second_value == primary_value) {
        CacheRecord *rec = (CacheRecord *)&g_weapon_table[g_item_slot_to_record[g_current_item_slot]].is_weapon;

        second_value = rec->value;
    }
    slot_b = -1;
    if (primary_value == value)
        primary_value = -1;
    if (second_value == value)
        second_value = -1;
    slot_a = -1;
    for (; i < 3; i++) {
        Table2 *cache = &g_load_slots;
        /* A cache slot may be -1. Its word belongs to the preceding part of
           the complete table owner, not to slots[-1]. */
        int slot_value = *(int *)((char *)&g_copy_setup_data + (0x4B40 + cache->slots[i] * 20));

        if (primary_value == slot_value)
            slot_a = i;
        if (second_value == slot_value)
            slot_b = i;
    }
    for (i = 0; i == slot_a || i == slot_b; i++)
        ;
    {
        Hero *hero = &g_hero;
        int cur = hero->pending_item[0];

        if (cur) {
            Table2 *cache = &g_load_slots;
            int slot_id = cache->slots[i];

            if (slot_id != -1) {
                Table1 *toc = &g_copy_setup_data;
                CacheRecord *rec = (CacheRecord *)&g_weapon_table[g_item_slot_to_record[cur]].is_weapon;

                if (rec->value == toc->slots[slot_id].w)
                    hero->pending_item[0] = 0;
            }
        }
    }
    load_class_into_cache_slot(value, i);
}
