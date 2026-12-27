/* warp_ring_update_us2, the v2.00 copy of warp_ring_update in level 13 and the twin of warp_ring_update_l30_us2: the
 * same C, where mode 0 also resets g_level_l13_once_flag from g_arena_state_flag, and the locked sound can come from g_saved_map_index.
 * Each sound keeps its own call: jump2 cross-jumps them, and a selected value before one call becomes a movn. */
#include "common.h"
#include "units.h"
#include "structs/pad.h"
#include "structs/hero.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "globals/object_table_base.h"

typedef struct { float acceleration, deceleration, speed; } MotionSettings_L13;
typedef struct {
    int primary, secondary, flagA, flagB;   /* 0x00 */
    char pad10[0x10];
    float f20, f24;                         /* 0x20 */
    int i28, i2C;                           /* 0x28 */
    char pad30[4];
    float timer;                            /* 0x34 */
    int enabled, busy, locked;              /* 0x38 */
} RingState_L13;
extern int g_current_map_index;
extern unsigned char g_moby_group_flags[];
extern int g_notice_owner_l13;
extern ObjectTableBase *g_moby_pool_start_l13;
extern MotionSettings_L13 g_warp_ring_motion_settings __attribute__((sda));
extern int g_arena_state_flag;
extern int g_saved_map_index __attribute__((sda));
extern int g_level_l13_once_flag __attribute__((sda));
extern void l13_claim_notice_by_kind_us2(ObjectTableBase *);
extern int coll_sweep_from_object(void *, void *, int, int, int, int, float, float, float);
extern void DrawMobyRadiusRing(void *);

/* Updates a warp ring: when the hero targets it and presses the button, it carries the hero to the paired ring (or shows why it is locked) and animates the ring's glow. (USA v2.00) */
void warp_ring_update_us2(ObjectTableBase *object)
{
    float position[4] __attribute__((aligned(16)));
    RingState_L13 *state = object->state;
    ObjectTableBase *destination;
    RingState_L13 *target_state;
    int code;

    if (state->enabled == 0)
        return;
    switch (object->mode) {
    case 0:
        object->mode = 1;
        g_level_l13_once_flag = 0;
        if (g_arena_state_flag == 1) {
            g_level_l13_once_flag = 1;
            g_arena_state_flag = 0;
        }
        return;
    case 1:
        if (state->flagA >= 0 && !(g_moby_group_flags[state->flagA + g_current_map_index * 16] & 0x80))
            return;
        if (state->primary == -1 && state->locked == 0 && state->busy == 0)
            return;
        if (g_hero.ground_moby != object || g_hero.air_frames != 0)
            return;
        l13_claim_notice_by_kind_us2(object);
        if (!(g_pad_state.pressed & PAD_TRIANGLE))
            return;
        if (g_notice_owner_l13 == 11) {
            PlayMobySound(0, 0, object);
            object->mode = 2;
            state->i28 = 0;
            state->i2C = 0;
            hero_start_target_state(object->position, 0, object->unk_0F8);
            coll_sweep_from_object(object, object->position, 0x10000, 0, 1, 0, 1.5f, 20.0f, 1.0f);
        }
        return;
    case 2:
        code = hero_get_target_state_kind();
        if (code == 2) {
            state->timer = 1.95f;
            object->mode = 3;
        } else if (code == 0) {
            object->mode = 4;
        }
        return;
    case 3:
        if (state->timer == 0.0f) {
            if (state->busy == 0 && state->locked == 0) {
                destination = &g_moby_pool_start_l13[state->primary];
                if (state->secondary != -1 && (g_moby_group_flags[state->flagB + g_current_map_index * 16] & 0x80))
                    destination = &g_moby_pool_start_l13[state->secondary];
                target_state = destination->state;
                qcopy(position, destination->position);
                position[2] += 0.2f;
                hero_reset_position_and_direction(position, destination->unk_0F0, 0, 1);
                g_hero.hide_hero = 1;
                destination->mode = 4;
                target_state->timer = 0.0f;
                target_state->i28 = 0;
                target_state->i2C = 0;
                target_state->f20 = 1.0f;
                target_state->f24 = 1.0f;
                PlayMobySound(1, 0, destination);
                object->mode = 1;
                state->timer = 1.95f;
                state->f24 = 0;
                state->i28 = 0;
                state->i2C = 0;
                state->f20 = 0;
            } else {
                if (state->locked) {
                    if (g_level_l13_once_flag)
                        data_set_small_value_and_refresh(g_saved_map_index, 1);
                    else
                        data_set_small_value_and_refresh(13, 1);
                } else {
                    data_set_small_value_and_refresh(21, 1);
                }
            }
            return;
        }
        gfx_add_draw_callback_first(DrawMobyRadiusRing, object);
        ApproachValue(&state->timer, 0.0f, PER_SEC(4));
        return;
    case 4:
        if (state->timer < 1.95f) {
            gfx_add_draw_callback_first(DrawMobyRadiusRing, object);
            ApproachValue(&state->timer, 1.95f, PER_SEC(4));
            return;
        }
        if (state->f24 > 0.0f) {
            math_step_value_toward_target(&state->f24, (float *)&state->i28, 0.0f,
                g_warp_ring_motion_settings.acceleration * PER_SEC_SQ(1),
                g_warp_ring_motion_settings.deceleration * PER_SEC_SQ(1),
                g_warp_ring_motion_settings.speed * PER_SEC(1));
            return;
        }
        if (state->f20 > 0.0f) {
            math_step_value_toward_target(&state->f20, (float *)&state->i2C, 0.0f,
                g_warp_ring_motion_settings.acceleration * PER_SEC_SQ(1),
                g_warp_ring_motion_settings.deceleration * PER_SEC_SQ(1),
                g_warp_ring_motion_settings.speed * PER_SEC(1));
            return;
        }
        object->mode = 1;
    }
}
