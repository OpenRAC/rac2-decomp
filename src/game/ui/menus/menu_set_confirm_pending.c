#include "common.h"
#include "structs/weapon_row.h"
#include "game/ui.h"
#include "structs.h"

   /* current buffer */
extern int g_menu_confirm_pending __attribute__((sda));

/* Sets a flag that tells the menu a confirmation is pending. */
void menu_set_confirm_pending(void) {
    g_menu_confirm_pending = 1;
}

/* Clears the confirmation-pending flag. */
void menu_clear_confirm_pending(void) {
    g_menu_confirm_pending = 0;
}

extern int g_weapon_experience[];
extern int g_item_ammo_counts[];

/* The second lookup re-reads g_item_slot_to_record[index], which cc1 forwards from the stored value. With
   a cast on v instead, index and the link swap $a2/$a3 and the second mult moves ahead of the
   store. */
/* Brings a weapon to its next level, with at least the experience for it and full ammo. */
void menu_advance_chain_entry(int index)
{
    WeaponRow *s = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[index]].is_weapon;
    short v = s->next_row;
    if (v == 0) return;
    {
        int x = s->xp_next;
        if (x >= 0) {
            x <<= 5;
            if (g_weapon_experience[index] < x) g_weapon_experience[index] = x;
        }
    }
    g_item_slot_to_record[index] = v;
    if (g_weapon_table[g_item_slot_to_record[index]].is_weapon != 0) g_item_ammo_counts[index] = g_weapon_table[g_item_slot_to_record[index]].max_ammo;
}

/* Counts how often a weapon can be upgraded: the rows after the first one of its chain. */
int weapon_count_levels(int index)
{
    int count = 0;
    int i = index;
    while (g_weapon_table[i].prev_row != 0) i = g_weapon_table[i].prev_row;
    if (g_weapon_table[i].next_row != 0) {
        do {
            i = g_weapon_table[i].next_row;
            count++;
        } while (g_weapon_table[i].next_row != 0);
    }
    return count;
}

/* Sets the level of a weapon: n steps after its first row, if it has that many. Returns 1 on success. */
int weapon_set_level(int slot, int n)
{
    int result = 0;
    int i = slot;
    int k;
    if (weapon_count_levels(i) >= n) {
        while (g_weapon_table[i].prev_row != 0) i = g_weapon_table[i].prev_row;
        if (n > 0) {
            for (k = n; k != 0; k--) i = g_weapon_table[i].next_row;
        }
        g_item_slot_to_record[slot] = (unsigned char)i;
        result = 1;
    }
    return result;
}
