/* dynamo_update_us2, the USA v2.00 copy of dynamo_update: the same C, where rename stub_empty_8 becomes func_US2_0026F750; rename stub_empty_10 becomes stub_empty_11. */
#include "common.h"
#include "structs/camera.h"
#include "structs/pad.h"
#include "structs/usage_stat.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "globals/pool_effect_slots.h"

/* The launch record QueueMobyImpact takes. */

/* The launcher's state. */
typedef struct { char pad0[0x18]; char *target; } DynamoState;

extern PoolEffectSlots g_pool_effect_slots[3];
extern UsageStat g_statistics_table[];
extern char g_dynamo_joint_position[] __attribute__((sda));
extern char g_emitter_origin[] __attribute__((sda));
extern CameraSystem g_camera;
extern int g_dynamo_launch_mode __attribute__((sda));
extern u32 g_frame_counter;
extern u32 g_current_map_index;
extern u8 g_dynamo_weapon_index __attribute__((nosda));

extern void hud_add_moby_marker(float, float, float, void *, u32, void *, int, int, int);

/* Update of the lock-on launcher: 0 clears the effect slots, 1 aims at the nearest target and
   waits for the fire button, 2 launches at it and starts three effects, 3 and 4 time the
   cool-down. */
void dynamo_update_us2(Moby *moby)
{
    float to_target[4];
    float muzzle_position[4];
    float marker_position[4];
    HitInfo hit;
    DynamoState *vars = moby->pvars;
    float distance;
    int i;

    *(VecQuad *)to_target = 0;
    if (moby->state == 0) {
        for (i = 2; i >= 0; i--)
            g_pool_effect_slots[i].owner = 0;
        moby->state = 1;
    }
    moby_transform_joint_to_world(moby, 1, g_dynamo_joint_position);
    moby_transform_joint_to_world(moby, 0, g_emitter_origin);
    if (g_hero.state.current == HERO_STATE_LOOK)
        stub_empty_8(0x1D, 1);
    moby_transform_joint_to_world(moby, 0, muzzle_position);

    switch (moby->state) {
    case 0:
        moby->state = 1;
        vars->target = 0;
    case 1:
        if (g_hero.item_use_locked != 0)
            break;
        vars->target = FindNearestEligibleTarget(moby);
        if (vars->target != 0) {
            distance = fast_vec_dist((char *)g_camera.pos, vars->target + 0x10) * 0.02f;
            qcopy(marker_position, vars->target + 0x10);
            hud_add_moby_marker(math_fabs(0.9f - distance * 0.65f), 0.0f, 90.0f, moby, 0xFF0FFF0F, marker_position, 0x26,
                          -1, 4);
            FastVecSub(to_target, vars->target + 0x10, muzzle_position);
        }
        if (!(g_pad_state.pressed & g_hero.items[0].button_mask))
            break;
        if (vars->target == 0)
            break;
        if (g_hero.grounded_frames != 0)
            g_dynamo_launch_mode = 12;
        else
            g_dynamo_launch_mode = 4;
        moby->state = 2;
        stub_empty_10();
        break;
    case 2: {
        WeaponRow *level;

        if (!fast_dec_word_timer(&g_dynamo_launch_mode))
            break;
        g_hero.anim_speed = 0;
        if (g_statistics_table[36].count < 0xFFFF)
            g_statistics_table[36].count++;
        if (g_frame_counter > g_statistics_table[36].last_time)
            g_statistics_table[36].last_time = g_frame_counter;
        level = (WeaponRow *)&g_weapon_table[g_dynamo_weapon_index].is_weapon;
        hit.flags = 0x10000;
        g_statistics_table[36].level_mask = g_statistics_table[36].level_mask | (1 << g_current_map_index) | 0x80000000;
        hit.damage = level->damage;
        hit.has_push = 1;
        hit.source = moby;
        qcopy(&hit, to_target);
        vec_set_length_xy(&hit, &hit, 1.0f);
        hit.strength = 2;
        hit.push.f[2] = 1.0f;
        hit.push.f[3] = HIT_PUSH_MARK;
        hit.source_class = (u16)moby->oclass;
        hit.kind = 3;
        QueueMobyImpact(vars->target, &hit);
        moby->state = 3;
        if (g_hero.grounded_frames) {
            g_dynamo_launch_mode = 15;
            AllocEffectSlot(moby, vars->target, 7);
            AllocEffectSlot(moby, vars->target, 7);
            AllocEffectSlot(moby, vars->target, 7);
        } else {
            g_dynamo_launch_mode = 3;
            AllocEffectSlot(moby, vars->target, 3);
            AllocEffectSlot(moby, vars->target, 3);
            AllocEffectSlot(moby, vars->target, 3);
        }
        vars->target = 0;
        break;
    }
    case 3: {

        if (!fast_dec_word_timer(&g_dynamo_launch_mode))
            break;
        g_hero.anim_speed = 1.0f;
        g_dynamo_launch_mode = 7;
        moby->state = 4;
        break;
    }
    case 4:
        if (fast_dec_word_timer(&g_dynamo_launch_mode))
            moby->state = 1;
        break;
    }
    UpdateEffectSlots(moby);
    gfx_register_overlay_draw_callback(lock_on_draw_sprites, moby);
}
