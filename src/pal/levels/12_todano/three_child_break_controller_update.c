#include "common.h"
#include "structs/checkpoint.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"

extern CheckpointState g_level_l12_checkpoint;
/* three_child_break_controller_update_pal, the PAL copy of three_child_break_controller_update: the same C, where rename part_spawn_masked_debris becomes part_spawn_masked_debris_pal; rename linked_moby_trigger_burst becomes linked_moby_trigger_burst_pal; rename SpawnExplosion becomes SpawnExplosion_pal; scale g_break_controller_duration / 2; wrap g_break_controller_duration (((int)({e}) * 5 + 2) / 6). */
#include "structs/moby.h"

extern int g_current_map_index __attribute__((sda));
extern u8 g_moby_nibble_table[];
extern u8 *g_moby_list_start MACRO_ADDR;
extern u8 *g_moby_list_start_gp SDATA(D_L12_001B2E9C);
extern int g_break_controller_duration __attribute__((sda));

extern int linked_moby_is_finished(void *);
extern void linked_moby_trigger_burst_pal(void *);
extern void part_spawn_masked_debris_pal(void *, int, void *, float, float, float, float, u8);
/* GPR and FP arguments retain their respective EE ABI order. */
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int,
                         int, int, int, int, float, float);

/* Waits for three linked mobys to be ready, lifts them all, then blows them up together and counts the break as saved progress (PAL: 50 Hz timings). */
void three_child_break_controller_update_pal(Moby *self)
{
    u8 *state = self->pvars;
    float push_vec[4];
    int ready;

    switch (self->state) {
    case 0: {
        u16 object_id;

        self->state = 1;
        *(float *)(state + 0x10) = self->position[2];
        object_id = (u16)self->uid;
        if (g_level_l12_checkpoint.mobys.gone[(s16)object_id])
            goto Destroy0;
        {
            int packed = g_moby_nibble_table[((s16)object_id >> 1) + (g_current_map_index << 10)];

            if (object_id & 1) {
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
                if (!linked_moby_is_finished(g_moby_list_start_gp + (*(int *)state << 8)))
                    ready = 0;
            }
        }
        if (ready)
            self->state = 2;
        break;
    }
    case 4: {
        int i;
        int *links;
        u8 *base = g_moby_list_start;

        *(float *)(state + 0xC) += 0.002f;
        self->position[2] += *(float *)(state + 0xC);
        links = (int *)state;
        for (i = 0; i < 3; i++) {
            if (links[i] != -1)
                *(float *)((links[i] << 8) + (u32)base + 0x18) += *(float *)(state + 0xC);
        }
        if (*(float *)(state + 0x10) + 8.0f < self->position[2])
            self->state = 5;
        break;
    }
    case 2:
        moby_set_state(self, 3, -1);
        *(int *)(state + 0x14) = (((int)(g_break_controller_duration) * 5 + 2) / 6);
        break;
    case 3: {
        int i;
        int *links;
        u8 *child;
        u16 object_id;

        if (fast_dec_word_timer(state + 0x14)) {
            self->collision = 0;
            self->flags = (self->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            vec_scale_to_length(push_vec, self->rot_rows, -0.120000005f);
            part_spawn_masked_debris_pal(self, 63, push_vec, 3.0f, 6.0f, 3.0f, 6.0f, 255);
            links = (int *)state;
            for (i = 0; i < 3; i++, links++) {
                if (*links != -1) {
                    child = g_moby_list_start_gp + (*links << 8);
                    linked_moby_trigger_burst_pal(child);
                    SpawnExplosion_pal(child + 0x10, 1, 14, 10, 15, 10, 20, 1,
                                  1, 1, 0, 0, 2.0f, 20.0f);
                    DeleteMoby(g_moby_list_start + (*links << 8));
                }
            }
            object_id = (u16)self->uid;
            if (object_id & 1) {
                u8 *counter = (u8 *)(((s16)object_id >> 1) + (g_current_map_index << 10)) + (int)g_moby_nibble_table;
                u8 packed = *counter;

                if (((packed >> 4) & 7) != 7)
                    *counter = packed + 16;
            } else {
                u8 *counter = (u8 *)(((s16)object_id >> 1) + (g_current_map_index << 10)) + (int)g_moby_nibble_table;
                u8 packed = *counter;

                if ((packed & 7) != 7)
                    *counter = packed + 1;
            }
            DeleteMoby(self);
            break;
        }
        if (*(int *)(state + 0x14) == (((int)(g_break_controller_duration / 2) * 5 + 2) / 6)) {
            int *links2 = (int *)state;
            int j;

            for (j = 0; j < 3; j++, links2++) {
                if (*links2 != -1)
                    ((u8 *)((*links2 << 8) + (u32)g_moby_list_start_gp))[0x20] = 4;
            }
        }
        break;
    }
    case 5: {
        int i;
        u8 *child;
        u16 object_id;

        for (i = 0; i < 3; i++, state += 4) {
            if (*(int *)state != -1) {
                u8 *base = g_moby_list_start_gp;

                child = (u8 *)((*(int *)state << 8) + (u32)base);
                *(u16 *)(child + 0x34) &= 0xEFFF;
                DeleteMoby(base + (*(int *)state << 8));
            }
        }
        object_id = (u16)self->uid;
        if (object_id & 1) {
            u8 *counter = (u8 *)(((s16)object_id >> 1) + (g_current_map_index << 10)) + (int)g_moby_nibble_table;
            u8 packed = *counter;

            if (((packed >> 4) & 7) != 7)
                *counter = packed + 16;
        } else {
            u8 *counter = (u8 *)(((s16)object_id >> 1) + (g_current_map_index << 10)) + (int)g_moby_nibble_table;
            u8 packed = *counter;

            if ((packed & 7) != 7)
                *counter = packed + 1;
        }
        DeleteMoby(self);
        break;
    }
    }
}
