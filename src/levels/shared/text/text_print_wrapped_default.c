#include "common.h"
#include "structs/moby.h"
#include "structs/flight_motion.h"
#include "game/gameplay.h"


extern unsigned int g_equipment_bits __attribute__((sda));
extern int g_spawn_entry_table[];

extern int GetEffectTextureDescriptor(int);

typedef struct L05Glyph L05Glyph;
extern int FontPrintWrapped(int, int, int, int, unsigned long long, unsigned char *, int,
                             unsigned long long, L05Glyph *);

extern L05Glyph g_font_glyph_table[];

/* Word-wrapped text in a box with a fresh texture and the shared font; returns the height used. */
int text_print_wrapped_default(int x, int y, int width, int height, unsigned long long color,
                      unsigned char *text, int count)
{
    int step = GetEffectTextureDescriptor(2);

    return FontPrintWrapped(x, y, width, height, color, text, count, step, g_font_glyph_table);
}


extern int g_level_pair_store[];

/* Stores the pair and steps the second half of the counter. */
/* Stores a pair of numbers in a shared block, adding one to the second. */
void level_store_pair_with_increment(int first, int second) {
    int *pair = g_level_pair_store;
    pair[0x11] = second + 1;
    pair[0x10] = first;
}


/* Fills the slot table from the hero's equipment bits (the word SpawnEquipmentPieces reads).
 * The table holds 15 entries of 0x28 bytes; each bit group sets the +0x00 and +0x18
 * words of a few entries; bits 7-8, 10-11 and 14-15 are read as two-bit fields. */
void InitSlotFlagsFromEquipment(void)
{
    if (g_equipment_bits & 0x40) {
        g_spawn_entry_table[0x158/4] = 1;
        g_spawn_entry_table[0x140/4] = 1;
        g_spawn_entry_table[0] = 0;
    } else {
        g_spawn_entry_table[0] = 1;
        g_spawn_entry_table[0x140/4] = 0;
    }
    {
        int *state = g_spawn_entry_table;
        int flags;
        state[0x18/4] = 1;
        flags = g_equipment_bits;
        if (flags & 0x100) {
            state[0x1D0/4] = 1;
            state[0x90/4] = 1;
        } else if (flags & 0x80) {
            state[0x1D0/4] = 0;
            state[0x90/4] = 1;
        } else {
            state[0x1D0/4] = 0;
            state[0x90/4] = 0;
        }
    }
    {
        int *state = g_spawn_entry_table;
        int flags = g_equipment_bits;
        state[0x78/4] = 0;
        state[0x1B8/4] = 0;
        if (flags & 0x200) {
            state[0x28/4] = 0;
            state[0x180/4] = 1;
            state[0x168/4] = 1;
        } else {
            state[0x168/4] = 0;
            state[0x28/4] = 1;
        }
    }
    {
        int *state = g_spawn_entry_table;
        int flags;
        state[0x40/4] = 1;
        flags = g_equipment_bits;
        if (flags & 0x800) {
            state[0x1A8/4] = 1;
            state[0x68/4] = 1;
        } else if (flags & 0x400) {
            state[0x1A8/4] = 0;
            state[0x68/4] = 1;
        } else {
            state[0x1A8/4] = 0;
            state[0x68/4] = 0;
        }
    }
    {
        int *state = g_spawn_entry_table;
        int flags = g_equipment_bits;
        state[0x50/4] = 0;
        state[0x190/4] = 0;
        if (flags & 0x1000) state[0xB8/4] = 1;
        else state[0xB8/4] = 0;
    }
    {
        int *state = g_spawn_entry_table;
        int flags = g_equipment_bits;
        state[0xA0/4] = 0;
        if (flags & 0x2000) state[0xE0/4] = 1;
        else state[0xE0/4] = 0;
    }
    {
        int *state = g_spawn_entry_table;
        int flags = g_equipment_bits;
        state[0xC8/4] = 0;
        if (flags & 0x8000) {
            state[0x1E0/4] = 0;
            state[0x230/4] = 1;
            state[0xF0/4] = 0;
            state[0x248/4] = 1;
            state[0x1F8/4] = 1;
        } else if (flags & 0x4000) {
            state[0x1E0/4] = 1;
            state[0x1F8/4] = 1;
            state[0xF0/4] = 0;
            state[0x248/4] = 0;
            state[0x230/4] = 0;
        } else {
            state[0xF0/4] = 1;
            state[0x230/4] = 0;
            state[0x1E0/4] = 0;
            state[0x248/4] = 0;
            state[0x1F8/4] = 0;
        }
    }
    {
        int *state = g_spawn_entry_table;
        int flags;
        state[0x108/4] = 1;
        flags = g_equipment_bits;
        if (flags & 0x10) {
            state[0x118/4] = 0;
            state[0x220/4] = 1;
            state[0x208/4] = 1;
        } else {
            state[0x118/4] = 1;
            state[0x208/4] = 0;
        }
    }
    g_spawn_entry_table[0x130/4] = 1;
}


/* Finds an object's state and stores a value in it. */
void level_set_object_state_field(int objectId, int value) {
    FlightMotion *state = moby_get_motion_data(objectId, value);
    if (state != 0)
        state->marker_value = value;
}

extern int g_level_object_list[];

/* Returns the live object list. */
int *level_get_object_list(void) {
    return g_level_object_list;
}

extern int g_feltzin_challenge_state[];

/* Stores a value in the shared player state. */
void hero_set_state_value_a(int value) {
    g_feltzin_challenge_state[13] = value;
}

/* Stores a value in the shared player state. */
void hero_set_state_value_b(int value) {
    g_feltzin_challenge_state[15] = value;
}

/* Returns a value from the shared player state. */
int hero_get_state_value_b(void) {
    return g_feltzin_challenge_state[15];
}

/* Stores a value in the shared player state. */
void hero_set_state_value_c(int value) {
    g_feltzin_challenge_state[18] = value;
}

/* Returns a value from the shared player state. */
int hero_get_state_value_c(void) {
    return g_feltzin_challenge_state[18];
}

/* Clears a field in each of 128 records of the shared state. */
void level_clear_object_records(void) {
    char *base = (char *)g_feltzin_challenge_state + 0xC0;
    int *entry = (int *)(base + 0x3FD0);
    int i = 0x7F;
    do {
        *entry = 0;
        entry -= 0x20;
        i--;
    } while (i >= 0);
}


typedef struct L05Slot40 {
    int state;      /* 0x00 */
    int next;       /* 0x04, the index the chain moves to */
    int pad08[2];
    int limit;      /* 0x10 */
    int value;      /* 0x14 */
    int pad18[4];
} L05Slot40;

extern L05Slot40 g_slot_value_table[];


/* Takes a step off the stored value, never below zero. */
void slot_subtract_value_clamped(int index, int step)
{
    int slot = slot_find_active_in_chain(index);

    if (slot < 0)
        slot = table_find_last_used_entry(index);
    g_slot_value_table[slot].value -= step;
    if (g_slot_value_table[slot].value <= 0)
        g_slot_value_table[slot].value = 0;
}

/* Adds a step to the stored value, never above the stored limit. */
void slot_add_value_clamped(int index, int step)
{
    int slot = slot_find_active_in_chain(index);

    if (slot < 0)
        slot = table_find_last_used_entry(index);
    g_slot_value_table[slot].value += step;
    if (g_slot_value_table[slot].limit < g_slot_value_table[slot].value)
        g_slot_value_table[slot].value = g_slot_value_table[slot].limit;
}

/* Add an argument to the stored value and clamp it into [8, 15]. */
/* Adds to the stored value and keeps it between 8 and 15. */
void hero_add_clamped_stat(float amount)
{
    float *values = (float *)g_feltzin_challenge_state;
    float total = values[12] + amount;
    float limit = 15.0f;

    values[12] = total;
    if (total > limit) {
        values[12] = limit;
    } else {
        limit = 8.0f;
        if (total < limit)
            values[12] = limit;
    }
}

/* Returns the stored value that is kept between 8 and 15. */
float hero_get_clamped_stat(void) {
    return ((float *)g_feltzin_challenge_state)[12];
}


extern char *moby_get_motion_data(char *);

extern void moby_release_motion_slot(char *);

/* Hand the object over, then clear its action state and step the shared counter. */
void moby_reset_action_state(Moby *moby)
{
    char *state = moby_get_motion_data(moby);

    if (state == 0)
        return;
    moby_release_motion_slot(moby);
    moby->draw_dist = 0;
    moby->flags = moby->flags | (MOBY_HIDDEN | MOBY_NO_UPDATE);
    moby->update_dist = 0;
    moby->collision = 0;
    *(int *)(state + 0x110) = 0;
    if (g_feltzin_challenge_state[4] != 0)
        g_feltzin_challenge_state[4] = g_feltzin_challenge_state[4] - 1;
}
