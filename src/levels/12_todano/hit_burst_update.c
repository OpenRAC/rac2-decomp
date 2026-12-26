#include "common.h"
#include "pvars/burst4372.h"
#include "pvars/zone_color_pulse.h"
#include "structs/moby.h"
#include "structs/vector.h"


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

extern void moby_set_state(void *, int, int);
extern void *moby_get_hit(void *, int, int);
extern s32 PlayMobySound(s32, s32, s32);
extern void DeleteMoby(void *);
extern void part_explode_object_into_pieces(void *, void *, void *, void *, int, int, int, int, int, unsigned char, int);
extern void vec_local_offset_to_world(void *, void *, float, float, float);
extern char *SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);

/* Waits until the hero hits it, then shows a flash, a burst of sparks and a sound before removing itself. */
void hit_l12_burst_update(Moby *self)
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
            PlayMobySound(0, 0, (s32)self);
        }
        self->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces(self, g_burst_piece_params_c, g_burst_piece_params_b, g_burst_piece_params_a, 0xFFFF, 0,
                          g_burst_piece_effect_id, 0, 1, 0xFF, 0);
        part_explode_object_into_pieces(self, g_burst_piece_params_d, g_burst_piece_params_b, g_burst_piece_params_a, 0xFFFF, 0,
                          g_burst_piece_effect_id, 1, 0x1FE, 0xFF, 0);
        vec_local_offset_to_world(self, pos, g_burst_offset_x, g_burst_offset_y, g_burst_offset_z);
        SpawnExplosion(pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, self->scale * 20.0f, 20.0f,
                      1, 0, 1, 0);
        DeleteMoby(self);
        break;
    }
}

extern u8 *g_moby_list_start MACRO_ADDR;
extern s32 g_frame_l12_counter __attribute__((sda));
extern u8 *g_tracked_object_ptr __attribute__((nosda));
extern u8 *g_second_tracked_object __attribute__((nosda));
extern float IntToFloat(int);
extern int PulseColor(int, int, float);
extern int IsPointInCuboid(void *, int);
extern void moby_set_flag_bit(u8 *, s32);
extern int second_tracked_object_is_open(void);

/* Pulses the colour of a linked moby. When the hero walks into its zone, it turns the linked moby off and wakes up a third one. */
void zone_color_pulse_update(Moby *self)
{
    ZoneColorPulseVars *vars = self->pvars;
    u8 *rec;
    u8 *obj;
    f32 phase, period;

    switch (self->state) {
    case 0:
        moby_set_state(self, 1, -1);
        break;
    case 1:
        rec = g_moby_list_start + (vars->linked_moby << 8);
        if (rec[0x31] != 0) {
            phase = IntToFloat(g_frame_l12_counter % 60);
            period = IntToFloat(60);
            phase *= 6.2831855f;
            phase /= period;
            *(s32 *)(rec + 0x78) = PulseColor(0x802020A0, 0x80202050, phase - 3.1415927f);
        }
        if (vars->cuboid_index == -1)
            break;
        obj = g_tracked_object_ptr;
        if (obj != 0) {
            if (IsPointInCuboid(obj + 0x10, vars->cuboid_index)) {
                *(s32 *)(rec + 0x78) = 0x80A02020;
                moby_set_state(self, 2, -1);
                if (vars->linked_moby_2 != -1)
                    moby_set_flag_bit(g_moby_list_start + (vars->linked_moby_2 << 8), 1);
            }
        } else if (second_tracked_object_is_open()) {
            if (IsPointInCuboid(g_second_tracked_object + 0x10, vars->cuboid_index)) {
                *(s32 *)(rec + 0x78) = 0x80A02020;
                moby_set_state(self, 2, -1);
                if (vars->linked_moby_2 != -1)
                    moby_set_flag_bit(g_moby_list_start + (vars->linked_moby_2 << 8), 1);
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
extern int math_random_int_range(int, int);
extern int cam_moby_update(unsigned char *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern int snd_play_from_class_bank(int, int, void *, int);
extern void mem_copy_aligned(void *, void *, int);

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
            SpawnExplosion(vec, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1.0f, 20.0f, state, state, 0, 0);
            snd_play_from_class_bank(2, 0, self, 0x12B1);
            flags = self->parts_left;
            if (flags & 1)
                obj = CreateMoby(0x12E0);
            else if (flags & 2)
                obj = CreateMoby(0x12E1);
            else if (flags & 4)
                obj = CreateMoby(0x12E2);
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
