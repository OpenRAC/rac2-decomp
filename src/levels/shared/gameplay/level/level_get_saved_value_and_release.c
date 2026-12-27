#include "common.h"
#include "structs/moby.h"

extern int g_level_saved_value_l05;
extern void menu_clear_level_choice(void);

/* Returns the saved value and then calls a shared helper. */
int level_get_saved_value_and_release(void) {
    int value = g_level_saved_value_l05;
    menu_clear_level_choice();
    return value;
}

extern int g_level_step_table[1] __attribute__((sda));

/* Replaces the shared step with its table entry, leaving a negative step alone. */
int level_lookup_step_table(void)
{
    int step = level_get_saved_value_and_release();

    if (step >= 0)
        step = g_level_step_table[step];
    return step;
}

extern int g_level_counter;

/* Stores the given value plus one in a shared counter. */
void level_set_counter_plus_one(int value) {
    g_level_counter = value + 1;
}

extern int g_space_enemy_kind_count __attribute__((sda));
extern int g_space_enemy_kinds[];
extern int g_space_enemy_kind_on_spawn[];
extern int g_space_enemy_kind_on_update[];
extern int g_space_enemy_kind_on_reset[];

/* Adds a kind of enemy: the moby that leads its group, and what runs when the kind spawns, is
   updated and is reset. */
void space_add_enemy_kind(struct Moby *object, int data, int callback, int extra) {
    int count = g_space_enemy_kind_count;
    g_space_enemy_kinds[count] = object;
    g_space_enemy_kind_on_spawn[count] = data;
    g_space_enemy_kind_on_update[count] = callback;
    g_space_enemy_kind_on_reset[count] = extra;
    g_space_enemy_kind_count = count + 1;
}

/* Walk the live object list and return the first one whose id matches. */
/* Standalone declarations recovered from src/levels/shared/gameplay/level/level_get_saved_value_and_release.c. */
extern int g_space_enemy_kind_count __attribute__((sda));

extern int g_space_enemy_kinds[];

/* Returns the leader of the enemies with that class, or 0. */
void *space_find_enemy_kind(int classId) {
    int i;

    for (i = 0; i < g_space_enemy_kind_count; i++) {
        Moby *item = (char *)g_space_enemy_kinds[i];

        if (item->oclass == classId)
            return (int)item;
    }
    return 0;
}
