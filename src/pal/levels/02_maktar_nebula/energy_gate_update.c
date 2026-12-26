#include "names.h"
/* func_PAL_L02_004163B8, the PAL copy of func_L02_00411750: the same C, where scale func_002A7820(30, 60). */
/* The incomplete SDA array keeps the particle vector address together;
 * -frac2-hazard-labels retains the visibility join on its required hazard nop.
 */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MaktarNebulaEnergyGateVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 group_id;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ f32 visible;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
} MaktarNebulaEnergyGateVars;

typedef int TI128 __attribute__((mode(TI)));
typedef union { TI128 quad; float f[4]; s32 i[4]; } ControllerScratch;
extern u8 *g_moby_l02_pool;
extern u8 *g_matrix_l02_record_table;
extern u8 g_camera_l02_position[];
extern u8 g_moby_group_flags[];
extern s32 g_current_map_index __attribute__((sda));
extern TI128 g_scratch_vec;
extern float g_zero_l02_vector[] __attribute__((sda));
extern void moby_set_group_enabled(s32, s32);
extern float math_random_angle(void);
extern float vec_distance_xy(void *, void *);
extern void moby_set_state(u8 *, u8, s32);
extern s32 moby_is_state_two(u8 *);
extern float ApproachValue(float *, float, float);
extern void DeleteMoby(void *);
extern void moby_mark_table_entry_flagged(u32);
extern void level_capture_checkpoint_state(void *, void *);
extern s32 CollLine(void *, void *, s32, void *, s32);
extern float math_random_float_range(float, float);
extern s32 math_random_int_range(s32, s32);
extern s32 math_random_int_below(s32);
extern void *part_spawn_hero_relative(void *, void *, u32, s32, s32, s32, float);
extern void scale_vector(float *, u8 *, float);
extern s32 fast_bsphere_check(float *, float);
extern float FastAddRotations(float, float);
extern void gfx_add_draw_callback_first(void *, void *);
extern void energy_gate_draw_effect(u8 *);

/* Track the four linked actors and fade the controller's visible effect. */
void energy_gate_update_pal(Moby *object)
{
    ControllerScratch scratch[2];
    MaktarNebulaEnergyGateVars *state = object->pvars;
    s32 *ids;
    float *phase;

    switch (object->state) {
    case 0:
        {
        s32 i;
        if (g_moby_group_flags[object->mission + (g_current_map_index << 4)] & 0x80) {
            moby_set_group_enabled(state->group_id, 1);
            DeleteMoby(object);
            return;
        }
        state->visible = 1.0f;
        state->unk_2C = math_random_angle();
        state->unk_20 = 0;
        state->unk_24 = 0.5f;
        {
        float visible = vec_distance_xy(g_camera_l02_position, object->position) > 66.0f ? 0.0f : 1.0f;
        state->visible = visible;
        }
        i = 3;
        phase = &state->unk_3C;
        do { *phase-- = 1.0f; } while (--i >= 0);
        object->update_dist = 0x65;
        moby_set_state(object, 1, -1);
        object->in_view = 0;
        object->flags |= MOBY_HIDDEN;
        break;
        }
    case 1:
        {
            s32 ready = 1;
            s32 i;
            for (i = 0, ids = (s32 *)state; i < 4; i++) {
                if (!moby_is_state_two(g_moby_l02_pool + (*ids << 8))) {
                    ready = 0;
                    break;
                }
                ids++;
            }
            if (ready)
                moby_set_state(object, 2, -1);
        }
        break;
    case 2:
        ApproachValue(&state->visible, 0.0f, 0.020000001f);
        if (state->visible <= 0.0f) {
            s32 i;
            ids = (s32 *)state;
            i = 3;
            do { DeleteMoby(g_moby_l02_pool + (*ids++ << 8)); } while (--i >= 0);
            moby_set_group_enabled(state->group_id, 1);
            moby_mark_table_entry_flagged(object->mission);
            {
                u8 *record = g_matrix_l02_record_table + (state->unk_14 << 7);
                level_capture_checkpoint_state(record + 0x30, record + 0x70);
            }
            DeleteMoby(object);
            return;
        }
        break;
    }
    if (state->visible != 0.0f) {
        if (g_hero.moby_ahead == object || g_hero.coll_hit_moby == object) {
            scratch[0].quad = *(TI128 *)g_hero.motion.body_center;
            scratch[0].f[0] = object->position[0];
            if (CollLine(g_hero.motion.body_center, scratch[0].f, 2, g_hero.moby, 0)) {
                s32 lifetime;
                s32 shade;
                scratch[1].quad = g_scratch_vec;
                scratch[1].f[2] += math_random_float_range(-0.5f, 0.5f);
                lifetime = (u8)(((int)(math_random_int_range(30, 60)) * 5 + 2) / 6);
                shade = (u8)math_random_int_below(255);
                part_spawn_hero_relative(scratch[1].f, g_zero_l02_vector, 0x60106070, lifetime, shade, 0, 1.0f);
            }
        }
        scale_vector(scratch[0].f, object, 0.0009765625f);
        if (fast_bsphere_check(scratch[0].f, 80.0f) != -1) {
            state->unk_2C = FastAddRotations(state->unk_2C, 0.048869226f);
            state->unk_28 += 0.025000002f;
            if (state->unk_28 > 1.0f)
                state->unk_28 -= 1.0f;
            {
            s32 i;
            phase = &state->unk_20;
            i = 1;
            do {
                *phase += 0.013320001f;
                if (*phase > 1.0f)
                    *phase -= 1.0f;
                phase++;
            } while (--i >= 0);
            }
            gfx_add_draw_callback_first(energy_gate_draw_effect, object);
        }
        if (vec_distance_xy(object->position, g_camera_l02_position) > 68.0f)
            ApproachValue(&state->visible, 0.0f, 0.010000001f);
        else
            ApproachValue(&state->visible, 1.0f, 0.010000001f);
    } else if (state->visible < 1.0f && vec_distance_xy(object->position, g_camera_l02_position) < 64.0f)
        ApproachValue(&state->visible, 1.0f, 0.010000001f);

    {
    s32 *out = (s32 *)scratch;
    s32 i;
    ids = (s32 *)state;
    i = 3;
    do {
    *out = !moby_is_state_two(g_moby_l02_pool + (*ids++ << 8));
    out++;
    } while (--i >= 0);
    }
    if (state->unk_34 != 0.0f && ((s32 *)scratch)[0] == 0 && ((s32 *)scratch)[1] == 0)
        state->unk_34 = 0.0f;
    if (state->unk_38 != 0.0f && ((s32 *)scratch)[2] == 0 && ((s32 *)scratch)[3] == 0)
        state->unk_38 = 0.0f;
    if (state->unk_30 != 0.0f && ((s32 *)scratch)[0] == 0)
        state->unk_30 = 0.0f;
    if (state->unk_3C != 0.0f && ((s32 *)scratch)[3] == 0)
        state->unk_3C = 0.0f;
}
