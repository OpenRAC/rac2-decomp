#include "common.h"
#include "moby_classes.h"
#include "units.h"
#include "pvars/burst4372.h"
#include "pvars/zone_color_pulse.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/hero.h"
#include "game/camera.h"
#include "game/gameplay.h"


/* The callee reads component bounds through +0x18 and two-float ranges.
 * Keep the owning allocations incomplete; SDATA describes their measured GP binding. */
extern f32 g_burst_piece_params_a[] SDATA(D_L12_001B1F50);
extern f32 g_burst_piece_params_b[] SDATA(D_L12_001B1F58);
extern f32 g_burst_piece_params_c[] SDATA(D_L12_001B1F60);
extern s32 g_burst_piece_effect_id __attribute__((sda));
extern f32 g_burst_offset_x __attribute__((sda));
extern f32 g_burst_offset_y __attribute__((nosda));
extern f32 g_burst_offset_z __attribute__((nosda));
extern char g_burst_piece_params_d[];

extern char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);

/* Waits until the hero hits it, then shows a flash, a burst of sparks and a sound before removing itself. */
void hit_burst_update_l12(Moby *self)
{
    Burst4372Vars *vars = self->pvars;
    f32 pos[4];

    switch (self->state) {
    case 0:
        moby_set_state(self, 1, -1);
        break;
    case 1:
        if (moby_get_hit(self, 0x4010000, 0) != 0 && vars->unbreakable == 0) {
            moby_set_state(self, 2, -1);
            PlayMobySound(0, 0, self);
        }
        self->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces(self, g_burst_piece_params_c, g_burst_piece_params_b, g_burst_piece_params_a, 0xFFFF, 0,
                          g_burst_piece_effect_id, 0, 1, 0xFF, 0);
        part_explode_object_into_pieces(self, g_burst_piece_params_d, g_burst_piece_params_b, g_burst_piece_params_a, 0xFFFF, 0,
                          g_burst_piece_effect_id, 1, 0x1FE, 0xFF, 0);
        vec_local_offset_to_world(self, pos, g_burst_offset_x, g_burst_offset_y, g_burst_offset_z);
        SpawnExplosion(pos, self->scale * 20.0f, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1, 0, 1, 0, 20.0f);
        DeleteMoby(self);
        break;
    }
}

extern Moby *g_moby_pool_start_l12 MACRO_ADDR;
extern s32 g_level_frame_count_l12 __attribute__((sda));
extern u8 *g_hud_timer_a_state_l12 __attribute__((nosda));
extern u8 *g_second_tracked_object __attribute__((nosda));
extern int second_tracked_object_is_open(void);

/* Pulses the colour of a linked moby. When the hero walks into its zone, it turns the linked moby off and wakes up a third one. */
void zone_color_pulse_update(Moby *self)
{
    ZoneColorPulseVars *vars = self->pvars;
    Moby *rec;
    u8 *obj;
    f32 phase, period;

    switch (self->state) {
    case 0:
        moby_set_state(self, 1, -1);
        break;
    case 1:
        rec = &g_moby_pool_start_l12[vars->linked_moby];
        if (rec->in_view != 0) {
            phase = IntToFloat(g_level_frame_count_l12 % 60);
            period = IntToFloat(60);
            phase *= 2 * PI;
            phase /= period;
            rec->glow_color = PulseColor(0x802020A0, 0x80202050, phase - 3.1415927f);
        }
        if (vars->cuboid_index == -1)
            break;
        obj = g_hud_timer_a_state_l12;
        if (obj != 0) {
            if (IsPointInCuboid(obj + 0x10, vars->cuboid_index)) {
                rec->glow_color = 0x80A02020;
                moby_set_state(self, 2, -1);
                if (vars->linked_moby_2 != -1)
                    moby_switch(&g_moby_pool_start_l12[vars->linked_moby_2], 1);
            }
        } else if (second_tracked_object_is_open()) {
            if (IsPointInCuboid(g_second_tracked_object + 0x10, vars->cuboid_index)) {
                rec->glow_color = 0x80A02020;
                moby_set_state(self, 2, -1);
                if (vars->linked_moby_2 != -1)
                    moby_switch(&g_moby_pool_start_l12[vars->linked_moby_2], 1);
            }
        }
        break;
    }
}

extern s32 g_explosion_piece_effect __attribute__((sda));
/* These are also unknown-sized component/range blocks, not scalar tuning words. */
extern f32 g_explosion_piece_table_c[] SDATA(D_L12_001B2280);
extern f32 g_explosion_piece_table_b[] SDATA(D_L12_001B2288);
extern f32 g_explosion_piece_offsets[] SDATA(D_L12_001B22B0);

/* Counts down a short timer, then blows up with an explosion and sound and drops a smaller piece of debris. */
void timed_explosion_debris_update(Moby *self)
{
    s32 *vars = self->pvars;
    s32 life;
    Moby *obj;
    u16 flags;
    f32 vec[4];

    int state = self->state;

    switch (state) {
    case 0:
        *(s16 *)((u8 *)vars + 0x34) = math_random_int_range(20, 50);
        moby_set_state(self, 1, -1);
        break;
    case 1:
        life = *(s16 *)((u8 *)vars + 0x34);
        if (life < 0 || cam_moby_update(self)) {
            matrix_mul_vec3(vec, (u8 *)vars + 0x20, self->rot_rows);
            obj = 0;
            FastVecAdd(vec, self->position, vec);
            SpawnExplosion(vec, 1.0f, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, state, state, 0, 0, 20.0f);
            snd_play_from_class_bank(2, 0, self, 0x12B1);
            flags = self->parts_left;
            if (flags & 1)
                obj = CreateMoby(MOBY_CLASS_BURST_PART);
            else if (flags & 2)
                obj = CreateMoby(MOBY_CLASS_BURST_PART_2);
            else if (flags & 4)
                obj = CreateMoby(MOBY_CLASS_BURST_PART_3);
            if (obj != 0) {
                qcopy(obj->position, vec);
                obj->scale = obj->pclass->scale *
                                       (self->scale / self->pclass->scale);
                mem_copy_aligned(obj->rot_rows, self->rot_rows, 0x18);
                part_explode_object_into_pieces(obj, g_explosion_piece_offsets, g_explosion_piece_table_b, g_explosion_piece_table_c, 0xFF, -1,
                                  g_explosion_piece_effect, 0xF, 0xFF, 0xFF, 0);
                DeleteMoby(obj);
            }
            DeleteMoby(self);
        } else {
            *(s16 *)((u8 *)vars + 0x34) = life - 1;
        }
        break;
    }
}
