#include "common.h"
#include "structs/cuboid.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/collision.h"
/* energy_gate_update_pal, the PAL copy of energy_gate_update: the same C, where scale math_random_int_range(30, 60). */
/* The incomplete SDA array keeps the particle vector address together;
 * -frac2-hazard-labels retains the visibility join on its required hazard nop.
 */
#include "pvars/maktar_nebula_energy_gate.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern Moby *g_moby_pool_start_l02;
extern Cuboid *g_cuboids_l02;
extern CameraSystem g_camera_l02;
extern u8 g_moby_group_flags[];
extern s32 g_current_map_index __attribute__((sda));
extern CollisionHit g_collision_hit_l02;
extern Vec4 g_zero_vector_l02 __attribute__((sda));
extern void *part_spawn_hero_relative(void *, void *, u32, s32, s32, s32, float);
extern void energy_gate_draw_effect(u8 *);

/* Track the four linked actors and fade the controller's visible effect. */
void energy_gate_update_pal(Moby *object)
{
    Vec4 scratch[2];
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
        state->angle = math_random_angle();
        state->phase = 0;
        state->unk_24 = 0.5f;
        {
        float visible = vec_distance_xy((unsigned char *)g_camera_l02.pos, object->position) > 66.0f ? 0.0f : 1.0f;
        state->visible = visible;
        }
        i = 3;
        phase = &state->beam_4;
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
                if (!moby_is_state_two(&g_moby_pool_start_l02[*ids])) {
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
        ApproachValue(&state->visible, 0.0f, PAL_SPEED(PER_SEC(1)));
        if (state->visible <= 0.0f) {
            s32 i;
            ids = (s32 *)state;
            i = 3;
            do { DeleteMoby(&g_moby_pool_start_l02[*ids++]); } while (--i >= 0);
            moby_set_group_enabled(state->group_id, 1);
            moby_mark_table_entry_flagged(object->mission);
            {
                Cuboid *record = &g_cuboids_l02[state->cuboid];
                level_capture_checkpoint_state((unsigned char *)record->position, record->rotation);
            }
            DeleteMoby(object);
            return;
        }
        break;
    }
    if (state->visible != 0.0f) {
        if (g_hero.moby_ahead == object || g_hero.coll_hit_moby == object) {
            scratch[0].q = *(VecQuad *)g_hero.motion.body_center;
            scratch[0].f[0] = object->position[0];
            if (CollLine(g_hero.motion.body_center, scratch[0].f, 2, g_hero.moby, 0)) {
                s32 lifetime;
                s32 shade;
                scratch[1].q = *(VecQuad *)((u8 *)&g_collision_hit_l02 + 0x20);
                scratch[1].f[2] += math_random_float_range(-0.5f, 0.5f);
                lifetime = (u8)(PAL_FRAMES(math_random_int_range(30, 60)));
                shade = (u8)math_random_int_below(255);
                part_spawn_hero_relative(scratch[1].f, &g_zero_vector_l02, 0x60106070, lifetime, shade, 0, 1.0f);
            }
        }
        scale_vector(scratch[0].f, object, 0.0009765625f);
        if (fast_bsphere_check(scratch[0].f, 80.0f) != -1) {
            state->angle = FastAddRotations(state->angle, 0.048869226f);
            state->open_progress += PAL_SPEED(PER_SEC_SQ(75));
            if (state->open_progress > 1.0f)
                state->open_progress -= 1.0f;
            {
            s32 i;
            phase = &state->phase;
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
        if (vec_distance_xy(object->position, g_camera_l02.pos) > 68.0f)
            ApproachValue(&state->visible, 0.0f, PAL_SPEED(PER_SEC_SQ(30)));
        else
            ApproachValue(&state->visible, 1.0f, PAL_SPEED(PER_SEC_SQ(30)));
    } else if (state->visible < 1.0f && vec_distance_xy(object->position, g_camera_l02.pos) < 64.0f)
        ApproachValue(&state->visible, 1.0f, PAL_SPEED(PER_SEC_SQ(30)));

    {
    s32 *out = (s32 *)scratch;
    s32 i;
    ids = (s32 *)state;
    i = 3;
    do {
    *out = !moby_is_state_two(&g_moby_pool_start_l02[*ids++]);
    out++;
    } while (--i >= 0);
    }
    if (state->beam_2 != 0.0f && ((s32 *)scratch)[0] == 0 && ((s32 *)scratch)[1] == 0)
        state->beam_2 = 0.0f;
    if (state->beam_3 != 0.0f && ((s32 *)scratch)[2] == 0 && ((s32 *)scratch)[3] == 0)
        state->beam_3 = 0.0f;
    if (state->beam_1 != 0.0f && ((s32 *)scratch)[0] == 0)
        state->beam_1 = 0.0f;
    if (state->beam_4 != 0.0f && ((s32 *)scratch)[3] == 0)
        state->beam_4 = 0.0f;
}
