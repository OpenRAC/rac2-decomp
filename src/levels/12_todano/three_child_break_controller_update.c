#include "common.h"
#include "structs/moby.h"

extern int g_current_map_index __attribute__((sda));
extern u8 g_moby_nibble_table[];
extern struct { u8 pad[0x464]; u8 flags[0]; } g_object_flags;
extern u8 *g_moby_list_start MACRO_ADDR;
extern u8 *D_L12_001B2E9C_gp SDATA(D_L12_001B2E9C);
extern int g_break_controller_duration __attribute__((sda));

extern int linked_moby_is_finished(void *);
extern void linked_moby_trigger_burst(void *);
extern void moby_set_state(void *, int, int);
extern int fast_dec_word_timer(void *);
extern void vec_scale_to_length(void *, void *, float);
extern void part_spawn_masked_debris(void *, int, void *, float, float, float, float, u8);
/* GPR and FP arguments retain their respective EE ABI order. */
extern void *SpawnExplosion(void *, int, int, int, int, int, int, int,
                         int, int, int, int, float, float);
extern void DeleteMoby(void *);

/* Waits for three linked mobys to be ready, lifts them all, then blows them up together and counts the break as saved progress. */
void three_child_break_controller_update(Moby *self)
{
    u8 *state = self->pvars;
    float vec[4];
    int ready;

    switch (self->state) {
    case 0: {
        u16 id;

        self->state = 1;
        *(float *)(state + 0x10) = self->position[2];
        id = (u16)self->uid;
        if (g_object_flags.flags[(s16)id])
            goto Destroy0;
        {
            int packed = g_moby_nibble_table[((s16)id >> 1) + (g_current_map_index << 10)];

            if (id & 1) {
                if ((packed >> 4) & 7)
                    goto Destroy0;
                return;
            } else if (!(packed & 7)) {
                return;
            }
        }
Destroy0:
        DeleteMoby(self);
        break;
    }
    case 1: {
        int i;

        ready = 1;
        for (i = 0; i < 3; i++, state += 4) {
            if (*(int *)state != -1) {
                if (!linked_moby_is_finished(D_L12_001B2E9C_gp + (*(int *)state << 8)))
                    ready = 0;
            }
        }
        if (ready)
            self->state = 2;
        break;
    }
    case 4: {
        int i;
        int *child_ids;
        u8 *base = g_moby_list_start;

        *(float *)(state + 0xC) += 0.0013888889225199819f;
        self->position[2] += *(float *)(state + 0xC);
        child_ids = (int *)state;
        for (i = 0; i < 3; i++) {
            if (child_ids[i] != -1)
                *(float *)((child_ids[i] << 8) + (u32)base + 0x18) += *(float *)(state + 0xC);
        }
        if (*(float *)(state + 0x10) + 8.0f < self->position[2])
            self->state = 5;
        break;
    }
    case 2:
        moby_set_state(self, 3, -1);
        *(int *)(state + 0x14) = g_break_controller_duration;
        break;
    case 3: {
        int i;
        int *child_ids;
        Moby *child;
        u16 id;

        if (fast_dec_word_timer(state + 0x14)) {
            self->collision = 0;
            self->flags = (self->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            vec_scale_to_length(vec, self->rot_rows, -0.10000000894f);
            part_spawn_masked_debris(self, 63, vec, 3.0f, 6.0f, 3.0f, 6.0f, 255);
            child_ids = (int *)state;
            for (i = 0; i < 3; i++, child_ids++) {
                if (*child_ids != -1) {
                    child = D_L12_001B2E9C_gp + (*child_ids << 8);
                    linked_moby_trigger_burst(child);
                    SpawnExplosion(child->position, 1, 14, 10, 15, 10, 20, 1,
                                  1, 1, 0, 0, 2.0f, 20.0f);
                    DeleteMoby(g_moby_list_start + (*child_ids << 8));
                }
            }
            id = (u16)self->uid;
            if (id & 1) {
                u8 *counter = (u8 *)(((s16)id >> 1) + (g_current_map_index << 10)) + (int)g_moby_nibble_table;
                u8 packed = *counter;

                if (((packed >> 4) & 7) != 7)
                    *counter = packed + 16;
            } else {
                u8 *counter = (u8 *)(((s16)id >> 1) + (g_current_map_index << 10)) + (int)g_moby_nibble_table;
                u8 packed = *counter;

                if ((packed & 7) != 7)
                    *counter = packed + 1;
            }
            DeleteMoby(self);
            break;
        }
        if (*(int *)(state + 0x14) == g_break_controller_duration / 2) {
            int *child_ids2 = (int *)state;
            int j;

            for (j = 0; j < 3; j++, child_ids2++) {
                if (*child_ids2 != -1)
                    ((u8 *)((*child_ids2 << 8) + (u32)D_L12_001B2E9C_gp))[0x20] = 4;
            }
        }
        break;
    }
    case 5: {
        int i;
        Moby *child;
        u16 id;

        for (i = 0; i < 3; i++, state += 4) {
            if (*(int *)state != -1) {
                u8 *base = D_L12_001B2E9C_gp;

                child = (u8 *)((*(int *)state << 8) + (u32)base);
                child->flags &= ~MOBY_IS_TARGET;
                DeleteMoby(base + (*(int *)state << 8));
            }
        }
        id = (u16)self->uid;
        if (id & 1) {
            u8 *counter = (u8 *)(((s16)id >> 1) + (g_current_map_index << 10)) + (int)g_moby_nibble_table;
            u8 packed = *counter;

            if (((packed >> 4) & 7) != 7)
                *counter = packed + 16;
        } else {
            u8 *counter = (u8 *)(((s16)id >> 1) + (g_current_map_index << 10)) + (int)g_moby_nibble_table;
            u8 packed = *counter;

            if ((packed & 7) != 7)
                *counter = packed + 1;
        }
        DeleteMoby(self);
        break;
    }
    }
}
