#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/checkpoint.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern CheckpointState g_level_l12_checkpoint;
/* UpdateThreeChildRiseController_pal, the PAL copy of UpdateThreeChildRiseController: the same C, where rename SpawnExplosion becomes SpawnExplosion_pal; rename part_spawn_masked_debris becomes part_spawn_masked_debris_pal; rename linked_moby_trigger_burst becomes linked_moby_trigger_burst_pal; scale g_break_child_duration / 2; wrap g_break_child_duration PAL_FRAMES({e}). */
#include "pvars/three_child_rise.h"

extern u8 g_moby_nibble_table[];
extern s32 g_current_map_index __attribute__((sda));
extern u8 *g_moby_list_start MACRO_ADDR;
extern u8 *g_moby_list_start_gp SDATA(D_L12_001B2E9C);
extern s32 g_break_child_duration __attribute__((sda));
/* The burst helper reads a vector at this GP-relative address. */
extern f32 g_explosion_position_offset[] SDATA(D_L12_001B1DD0);

extern s32 linked_moby_is_finished(void *);
extern void linked_moby_trigger_burst_pal(void *);
/* Eight GPR inputs, four stack inputs and two FP inputs, in their EE ABI order. */
extern void *SpawnExplosion_pal(void *, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, f32, f32);
extern void part_spawn_masked_debris_pal(void *, s32, void *, u8, f32, f32, f32, f32);

/* Waits for three linked mobys to be ready, lifts them, then blows up and leaves a burst of effects (PAL: 50 Hz timings). */
void UpdateThreeChildRiseController_pal(Moby *self)
{
    ThreeChildRiseVars *vars = self->pvars;
    s32 ready;
    f32 push_vec[4] __attribute__((aligned(16)));

    switch (self->state) {
    case 0: {
        u16 object_id;
        s32 packed;

        self->state = 1;
        vars->start_z = self->position[2];
        object_id = (u16)self->uid;
        if (g_level_l12_checkpoint.mobys.gone[(s16)object_id])
            goto Destroy0;
        packed = g_moby_nibble_table[((s16)object_id >> 1) + (g_current_map_index << 10)];
        if (object_id & 1) {
            if ((packed >> 4) & 7)
                goto Destroy0;
            return;
        } else {
            if (!(packed & 7))
                return;
        }
Destroy0:
        DeleteMoby(self);
        break;
    }
    case 1: {
        s32 *links;
        s32 i;

        ready = 1;
        links = (s32 *)vars;
        for (i = 0; i < 3; i++) {
            if (links[i] != -1) {
                if (!linked_moby_is_finished(g_moby_list_start_gp + (links[i] << 8)))
                    ready = 0;
            }
        }
        if (ready)
            self->state = 2;
        break;
    }
    case 4: {
        u8 *list_base = g_moby_list_start;
        s32 *links;
        s32 i;

        vars->unk_0C += PAL_ACCEL(PER_SEC_SQ(5));
        self->position[2] += vars->unk_0C;
        links = (s32 *)vars;
        for (i = 0; i < 3; i++) {
            if (links[i] != -1)
                *(f32 *)((links[i] << 8) + (u32)list_base + 0x18) += vars->unk_0C;
        }
        if (vars->start_z + 8.0f < self->position[2])
            self->state = 5;
        break;
    }
    case 2:
        moby_set_state(self, 3, -1);
        vars->timer = PAL_FRAMES(g_break_child_duration);
        break;

    case 3: {
        s32 *links;
        s32 i;
        s32 *links2;
        s32 j;

        if (fast_dec_word_timer(&vars->timer)) {
            SpawnExplosion_pal(g_explosion_position_offset, 1, 14, 10, 15, 10, 20, 1,
                          1, 1, 0, 0, 2.0f, 20.0f);
            self->collision = 0;
            self->flags = (self->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            FastVecSub(push_vec, self->position, g_hero.motion.pos);
            vec_transform_and_set_height(self, push_vec, push_vec, 0, 0.0f);
            vec_scale_to_length(push_vec, push_vec, 0.120000005f);
            part_spawn_masked_debris_pal(self, 0xFFF, push_vec, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
            moby_set_state(self, 5, -1);
            links = (s32 *)vars;
            for (i = 0; i < 3; i++) {
                if (links[i] != -1) {
                    g_moby_list_start_gp[(links[i] << 8) + 0x20] = 4;
                    linked_moby_trigger_burst_pal(g_moby_list_start + (links[i] << 8));
                }
            }
        }
        if (vars->timer == PAL_FRAMES(g_break_child_duration / 2)) {
            links2 = (s32 *)vars;
            for (j = 0; j < 3; j++) {
                if (links2[j] != -1)
                    g_moby_list_start_gp[(links2[j] << 8) + 0x20] = 4;
            }
        }
        break;
    }
    case 5: {
        u8 *list_base;
        Moby *child;
        u8 *counter;
        u16 object_id;
        s32 *links;
        s32 i;

        links = (s32 *)vars;
        for (i = 0; i < 3; i++) {
            if (links[i] != -1) {
                list_base = g_moby_list_start_gp;
                child = (u8 *)((links[i] << 8) + (u32)list_base);
                child->flags &= ~MOBY_IS_TARGET;
                DeleteMoby(list_base + (links[i] << 8));
            }
        }
        object_id = (u16)self->uid;
        if (object_id & 1) {
            counter = &g_moby_nibble_table[((s16)object_id >> 1) + (g_current_map_index << 10)];
            if (((*counter >> 4) & 7) != 7)
                *counter += 16;
        } else {
            counter = &g_moby_nibble_table[((s16)object_id >> 1) + (g_current_map_index << 10)];
            if ((*counter & 7) != 7)
                *counter += 1;
        }
        DeleteMoby(self);
        break;
    }
    }
}
