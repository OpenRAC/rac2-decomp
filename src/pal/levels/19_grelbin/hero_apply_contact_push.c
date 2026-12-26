#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
typedef struct {
    u8 pad0[0x10];
    float unk_10;
    float unk_14;
    float unk_18;
    float unk_1c;
    u8 *unk_20;
    s32 unk_24;
    u8 unk_28;
    u8 pad29[3];
    float unk_2c;
    s32 unk_30;
    u8 pad34[4];
    u8 *unk_38;
    u8 pad3C[4];
} Entry;
extern Entry g_contact_l19_push_table[];
extern s32 g_hero_l19_mode __attribute__((sda));
extern s32 g_hero_l19_busy_flag __attribute__((sda));
extern u8 g_bolt_multiplier __attribute__((sda));
extern u8 g_contact_hit_flag __attribute__((sda));
extern float fade_get_value(void);
extern float fade_reduce_value_pal(float);
extern s32 FloatToInt(float);
extern void hero_clear_tracked_slots(void);
extern void FastVecSub(void *, void *, void *);
extern void hero_build_relative_point(void *, s32, float, float, float);
extern s32 hero_l19_set_move_state_pal(s32, s32);
extern u8 *moby_get_hit(u8 *, s32, s32);
extern void AdjustPlayerHealth_pal(s32);
extern int hero_play_sound(s32, s32);
extern void hero_flatten_push_vector(void *, s32, float, float);
extern void cam_scale_view_space_height(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float vec_distance_xy(void *, void *);
extern float ApproachValue(float *, float, float);
extern float math_spring_float_to_goal(float *, float *, float, float, float, float);

/* Applies a contact push to the hero from the moby it touches: checks it may push, then knocks the hero back or hurts it (PAL: 50 Hz speeds). */
s32 hero_l19_apply_contact_push_pal(s32 apply) {
    VecQuad vec;
    Entry *entry;
    Moby *moby;
    Moby *other;
    s32 flag;
    s32 bits;

    if (g_hero.state.control_mode == HERO_MODE_DYING || g_hero.state.control_mode == HERO_MODE_HURT) {
        return 0;
    }
    if (g_hero.state.current == HERO_STATE_RIDE) {
        return 0;
    }
    if (g_hero.invulnerable_frames != 0) {
        return 0;
    }
    if (g_hero_l19_mode != 0) {
        return 0;
    }
    g_hero.damage_source_moby = 0;
    moby = g_hero.moby;
    if (moby->hit_slot == MOBY_NO_HIT) {
        return 0;
    }
    entry = &g_contact_l19_push_table[moby->hit_slot];
    if (entry->unk_38 != moby) {
        return 0;
    }
    if (g_hero.vehicle_mode == 4) {
        if (g_hero_l19_busy_flag != 0 || g_hero.state.current == HERO_STATE_STAND_STILL) {
            return 0;
        }
    } else if ((entry->unk_24 & 9) == 0) {
        return 0;
    }
    if (entry->unk_2c != 0.0f) {
        g_contact_hit_flag = 0;
        g_bolt_multiplier = 1;
    }
    if (fade_get_value() != 0.0f && g_hero.vehicle_mode == HERO_AS_RATCHET) {
        entry->unk_2c = fade_reduce_value_pal(entry->unk_2c);
        if (entry->unk_2c == 0.0f) {
            return 0;
        }
    }
    g_hero.damage_source_moby = entry->unk_20;
    if (g_hero.vehicle_mode == 4 && g_hero_l19_busy_flag == 0 && g_hero.state.current != HERO_STATE_STAND_STILL) {
        u8 *vars = g_hero.moby->pvars;
        *(s16 *)(vars + 0x3BC) -= 0x96;
        if (*(s16 *)(vars + 0x3BC) < 0) {
            *(s16 *)(vars + 0x3BC) = 0;
        }
    }
    if (apply == 0) {
        return 1;
    }
    flag = 0;
    hero_clear_tracked_slots();
    if (entry->unk_30 & 1) {
        qcopy(&vec, &entry->unk_10);
        if (entry->unk_1c == HIT_PUSH_MARK) {
            flag = 1;
        }
    } else if (entry->unk_20 != 0) {
        FastVecSub(&vec, (VecQuad *)g_hero.motion.pos, entry->unk_20 + 0x10);
    } else {
        hero_build_relative_point(&vec, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        other = g_hero.damage_source_moby;
        if (other != 0 && (other->oclass == 0x4EB || other->oclass == 0x558)) {
            hero_l19_set_move_state_pal(HERO_STATE_ELECTRIC_DEATH, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode != 0)
            && !(entry->unk_24 & 8)) {
            u8 *effect_slot = moby_get_hit(g_hero.moby, 1, 0);

            if (effect_slot != 0) {
                AdjustPlayerHealth_pal(FloatToInt(*(float *)(effect_slot + 0x2C)));
            }
            if (g_hero.health.hp == 0) {
                hero_l19_set_move_state_pal(HERO_STATE_HURT, 1);
            }
            g_hero.invulnerable_frames = 0x40;
            if (g_hero.glow_quads_timer == 0) {
                g_hero.glow_quads_timer = 0xF;
            }
            hero_play_sound(0x14, 0);
            return 0;
        }
        if (g_hero.state.control_mode == HERO_MODE_WATER_SURFACE) {
            hero_l19_set_move_state_pal(HERO_STATE_WATER_SURFACE_HURT, 1);
        } else if (g_hero.state.control_mode == HERO_MODE_SWIM) {
            hero_l19_set_move_state_pal(HERO_STATE_SWIM_HURT, 1);
        } else if (entry->unk_24 & 8) {
            hero_l19_set_move_state_pal(HERO_STATE_SURFACE_HURT, 1);
        } else {
            hero_l19_set_move_state_pal(HERO_STATE_HURT, 1);
        }
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(&vec);
        } else {
            hero_flatten_push_vector(&vec, flag, g_hero.on_magnet_ground ? 0.0f : 0.06600001f, 0.034f);
            if (flag != 0 && entry->unk_28 == 4) {
                cam_scale_view_space_height(&vec, &vec, 2.0f);
            }
        }
        break;
    case 4:
        hero_l19_set_move_state_pal(0x90, 1);
        hero_flatten_push_vector(&vec, flag, 0.10000001f, 0.060000002f);
        break;
    }
    FastVecAdd((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, &vec);
    FastVecAdd((VecQuad *)g_hero.motion.displacement, (VecQuad *)g_hero.motion.displacement, &vec);
    return 1;
}


/* func_PAL_L19_002B6160, the PAL copy of func_L19_002B6278: the same C, where the
   ramp step 0.02f becomes 0.024f and the last call's 0.02f, 0.3f and 0.06666667f become
   0.028800001f, 0.43200004f and 0.080000006f. */
void hero_l19_update_speed_targets_pal(void) {
    int mode;
    int state;
    float distance;

    if (g_hero.vehicle_mode == HERO_AS_RATCHET || g_hero.vehicle_mode == 4) {
        g_hero.capsule_top_target = 0.8f;
        g_hero.capsule_bottom_target = 0.7f;
        g_hero.capsule_radius_target = 0.45f;
    }

    mode = g_hero.state.control_mode;
    if (mode == HERO_MODE_JUMP) {
        if (g_hero.takeoff_frame < g_hero.state_timer) {
            if (g_hero.past_jump_apex == 0) {
                g_hero.capsule_bottom_target = g_hero.jump_capsule_bottom;
            }
        }
    } else {
        state = g_hero.state.current;
        if (state == 6) {
            g_hero.capsule_bottom_target = 0.5f;
        } else if (state == 4) {
            g_hero.capsule_top_target = 0.35000002384185791f;
        } else if ((u32)(mode - 0x11) < 2) {
            g_hero.capsule_top_target = 0;
            g_hero.capsule_bottom_target = 0;
        } else if (state == 0x7C) {
            g_hero.capsule_radius_target = 0.8f;
        }
    }

    if (g_hero.wall_hit == 0)
        goto slow;
    if (g_hero.state.prev_control_mode == HERO_MODE_WATER_SURFACE)
        goto slow;
    if (g_hero.state.prev2_control_mode == HERO_MODE_WATER_SURFACE)
        goto slow;
    if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
        if (g_hero.capsule_bottom < 0.53f)
            goto slow;
    }
    if (g_hero.state.control_mode == HERO_MODE_SWIM)
        goto slow;
    if (g_hero.in_water != 0)
        goto slow;

    distance = vec_distance_xy(g_hero.wall_contact_point, g_hero.motion.pos);
    if (distance > g_hero.capsule_radius * 0.5f)
        goto slow;
    return;

slow:
    {
        /* The channel block sits 0x250 into the runtime block; the block pointer
           is taken first and the runtime block is reached back from it. */
        u8 *channels = &g_hero.capsule_top;
        float step = 0.024f;
        ApproachValue((float *)channels, g_hero.capsule_top_target, step);
        ApproachValue((float *)(channels + 4), g_hero.capsule_bottom_target, step);
        math_spring_float_to_goal(
            (float *)(channels + 0x14),
            (float *)(channels + 0x18),
            g_hero.capsule_radius_target,
            0.028800001f,
            0.43200004f,
            0.080000006f);
    }
}
