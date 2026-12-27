#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/checkpoint.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "structs/moby.h"

extern CheckpointState g_level_checkpoint_l12;
/* single_child_rise_controller_update_pal, the PAL copy of single_child_rise_controller_update: the same C, where rename SpawnExplosion becomes SpawnExplosion_pal; rename linked_moby_trigger_burst becomes linked_moby_trigger_burst_pal; rename part_spawn_masked_debris becomes part_spawn_masked_debris_pal; scale g_rise_controller_duration; scale g_rise_controller_duration / 2. */

extern s32 linked_moby_is_finished(u8 *);
extern void linked_moby_trigger_burst_pal(u8 *);
extern u8 *SpawnExplosion_pal(void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, s32, s32, s32, void *);
extern void part_spawn_masked_debris_pal(f32, f32, f32, f32, char *, s32, f32 *, u8);

/* level 12 data reached through $gp (small-data) */
extern int g_current_map_index __attribute__((sda));
extern Moby *g_moby_pool_start_l12 MACRO_ADDR;
extern Moby *g_moby_pool_start_l12;
extern int g_rise_controller_duration __attribute__((sda));

/* level 12 data reached absolutely: out of the $gp window */
extern u8 g_moby_nibble_table[];

typedef struct SingleChildRiseNode {
    s32 f0;               /* 0x00 */
    f32 f4;               /* 0x04 */
    f32 f8;               /* 0x08 */
    s32 fC;               /* 0x0C */
} SingleChildRiseNode;

/* Waits for its linked moby to finish, rises with it, then blows both up and counts the break as saved progress (PAL: 50 Hz timings). */
void single_child_rise_controller_update_pal(Moby *self)
{
    SingleChildRiseNode *vars = self->pvars;

    switch (self->state) {

    case 0: {
        u16 raw_id;

        self->state = 1;
        vars->f8 = self->position[2];
        raw_id = (u16)self->uid;
        if (g_level_checkpoint_l12.mobys.gone[(s16)raw_id] != 0)
            goto Destroy;
        {
            s32 saved_bits = g_moby_nibble_table[((s16)raw_id >> 1) + (g_current_map_index << 10)];
            if (raw_id & 1) {
                if (((saved_bits >> 4) & 7) != 0)
                    goto Destroy;
                return;
            } else {
                if ((saved_bits & 7) == 0)
                    return;
                goto Destroy;
            }
        }

    }
    case 1:
        if (vars->f0 != -1) {
            if (linked_moby_is_finished(&g_moby_pool_start_l12[vars->f0]) == 0)
                return;
        }
        self->state = 2;
        vars->fC = 0x43;
        return;

    case 4: {
        s32 index;
        vars->f4 = vars->f4 + PAL_ACCEL(PER_SEC_SQ(5));
        self->position[2] = self->position[2] + vars->f4;
        index = vars->f0;
        if (index != -1) {
            u8 *base = g_moby_pool_start_l12;
            ((Moby *)base)[index].position[2] += vars->f4;
        }
        if (vars->f8 + 8.0f < self->position[2])
            self->state = 5;
        return;

    }
    case 2:
        if (fast_dec_word_timer(&vars->fC) != 0)
            return;
        moby_set_state(self, 3, -1);
        vars->fC = PAL_FRAMES(g_rise_controller_duration);
        return;

    case 3: {
        u16 raw_id;

        if (fast_dec_word_timer(&vars->fC) != 0) {
            Moby *child = &g_moby_pool_start_l12[vars->f0];
            f32 push_vec[4];

            SpawnExplosion_pal((unsigned char *)child->position, 1, 0xE, 0xA, 0xF, 0xA, 0x14, 1,
                          2.0f, 20.0f, 1, 1, 0, 0);
            self->collision = 0;
            self->flags = (self->flags | 0x41) & 0xEFFF;
            linked_moby_trigger_burst_pal(child);
            vec_scale_to_length(push_vec, (self->rot_rows[0]), -0.120000005f);
            part_spawn_masked_debris_pal(3.0f, 6.0f, 3.0f, 6.0f, self, 0x3F, push_vec, 0xFF);
            if (vars->f0 != -1) {
                ((Moby *)(u8 *)g_moby_pool_start_l12)[vars->f0].flags &= 0xEFFF;
                DeleteMoby(&g_moby_pool_start_l12[vars->f0]);
            }
        raw_id = (u16)self->uid;
        if (raw_id & 1) {
            u8 *cell = g_moby_nibble_table + (((s16)raw_id >> 1) + (g_current_map_index << 10));
            if (((*cell >> 4) & 7) != 7)
                *cell += 0x10;
        } else {
            u8 *cell = g_moby_nibble_table + (((s16)raw_id >> 1) + (g_current_map_index << 10));
            if ((*cell & 7) != 7)
                *cell += 1;
        }
Destroy:
        DeleteMoby(self);
        } else if (vars->fC == PAL_FRAMES(g_rise_controller_duration / 2)) {
            if (vars->f0 != -1)
                ((Moby *)(u8 *)g_moby_pool_start_l12)[vars->f0].state = 4;
        }
        return;

    }
    case 5: {
        u16 raw_id;

        raw_id = (u16)self->uid;
        if (raw_id & 1) {
            u8 *cell = g_moby_nibble_table + (((s16)raw_id >> 1) + (g_current_map_index << 10));
            if (((*cell >> 4) & 7) != 7)
                *cell += 0x10;
        } else {
            u8 *cell = g_moby_nibble_table + (((s16)raw_id >> 1) + (g_current_map_index << 10));
            if ((*cell & 7) != 7)
                *cell += 1;
        }
        DeleteMoby(self);
        return;
    }
    }

}
