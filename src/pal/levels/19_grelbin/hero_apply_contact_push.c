#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "enums/hero_state.h"
#include "enums/game_mode.h"
#include "structs/impact.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/math.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "pvars/hero_timer.h"

extern Impact g_impact_queue_l19[];
extern s32 g_current_game_mode_l19 __attribute__((sda));
extern s32 g_target_lock_disabled_l19 __attribute__((sda));
extern u8 g_bolt_multiplier __attribute__((sda));
extern u8 g_contact_hit_flag __attribute__((sda));
extern float fade_reduce_value_pal(float);
extern s32 hero_set_move_state_l19_pal(s32, s32);
extern void AdjustPlayerHealth_pal(s32);

/* Applies a contact push to the hero from the moby it touches: checks it may push, then knocks the hero back or hurts it (PAL: 50 Hz speeds). */
s32 hero_apply_contact_push_l19_pal(s32 apply_push) {
    VecQuad vec;
    Impact *contact;
    Moby *hero_moby;
    Moby *source_moby;
    s32 strong_push;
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
    if (g_current_game_mode_l19 != GAME_MODE_PLAY) {
        return 0;
    }
    g_hero.damage_source_moby = 0;
    hero_moby = g_hero.moby;
    if (hero_moby->hit_slot == 0xFF) {
        return 0;
    }
    contact = &g_impact_queue_l19[hero_moby->hit_slot];
    if (contact->target != hero_moby) {
        return 0;
    }
    if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT) {
        if (g_target_lock_disabled_l19 != 0 || g_hero.state.current == HERO_STATE_STAND_STILL) {
            return 0;
        }
    } else if ((contact->flags & 9) == 0) {
        return 0;
    }
    if (contact->damage != 0.0f) {
        g_contact_hit_flag = 0;
        g_bolt_multiplier = 1;
    }
    if (fade_get_value() != 0.0f && g_hero.vehicle_mode == HERO_AS_RATCHET) {
        contact->damage = fade_reduce_value_pal(contact->damage);
        if (contact->damage == 0.0f) {
            return 0;
        }
    }
    g_hero.damage_source_moby = contact->source;
    if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT && g_target_lock_disabled_l19 == 0 && g_hero.state.current != HERO_STATE_STAND_STILL) {
        HeroTimerVars *hero_vars = g_hero.moby->pvars;
        hero_vars->time_left -= 0x96;
        if (hero_vars->time_left < 0) {
            hero_vars->time_left = 0;
        }
    }
    if (apply_push == 0) {
        return 1;
    }
    strong_push = 0;
    hero_clear_tracked_slots();
    if (contact->has_push & 1) {
        qcopy(&vec, contact->push);
        if (contact->push[3] == HIT_PUSH_MARK) {
            strong_push = 1;
        }
    } else if (contact->source != 0) {
        FastVecSub(&vec, (VecQuad *)g_hero.motion.pos, contact->source->position);
    } else {
        hero_build_relative_point(&vec, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        source_moby = g_hero.damage_source_moby;
        if (source_moby != 0 && (source_moby->oclass == MOBY_CLASS_ELECTRIC_ARC_LIGHT || source_moby->oclass == MOBY_CLASS_FLEET_TURRET_SHOT)) {
            hero_set_move_state_l19_pal(HERO_STATE_ELECTRIC_DEATH, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode != 0)
            && !(contact->flags & 8)) {
            Impact *hit_record = moby_get_hit(g_hero.moby, 1, 0);

            if (hit_record != 0) {
                AdjustPlayerHealth_pal(FloatToInt(hit_record->damage));
            }
            if (g_hero.health.hp == 0) {
                hero_set_move_state_l19_pal(HERO_STATE_HURT, 1);
            }
            g_hero.invulnerable_frames = 0x40;
            if (g_hero.glow_quads_timer == 0) {
                g_hero.glow_quads_timer = 0xF;
            }
            hero_play_sound(0x14, 0);
            return 0;
        }
        if (g_hero.state.control_mode == HERO_MODE_WATER_SURFACE) {
            hero_set_move_state_l19_pal(HERO_STATE_WATER_SURFACE_HURT, 1);
        } else if (g_hero.state.control_mode == HERO_MODE_SWIM) {
            hero_set_move_state_l19_pal(HERO_STATE_SWIM_HURT, 1);
        } else if (contact->flags & 8) {
            hero_set_move_state_l19_pal(HERO_STATE_SURFACE_HURT, 1);
        } else {
            hero_set_move_state_l19_pal(HERO_STATE_HURT, 1);
        }
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(&vec);
        } else {
            hero_flatten_push_vector(&vec, strong_push, g_hero.on_magnet_ground ? 0.0f : PAL_SPEED(PER_SEC(3.3f)), 0.034f);
            if (strong_push != 0 && contact->kind == 4) {
                cam_scale_view_space_height(&vec, &vec, 2.0f);
            }
        }
        break;
    case HERO_AS_RECEIVER_BOT:
        hero_set_move_state_l19_pal(HERO_STATE_RECEIVER_BOT_HURT, 1);
        hero_flatten_push_vector(&vec, strong_push, PAL_SPEED(PER_SEC(5)), 0.060000002f);
        break;
    }
    FastVecAdd((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, &vec);
    FastVecAdd((VecQuad *)g_hero.motion.displacement, (VecQuad *)g_hero.motion.displacement, &vec);
    return 1;
}

/* hero_update_speed_targets_l19_pal, the PAL copy of hero_update_speed_targets_l19: the same C, where the
   ramp step 0.02f becomes 0.024f and the last call's 0.02f, 0.3f and 0.06666667f become
   0.028800001f, 0.43200004f and 0.080000006f. */
void hero_update_speed_targets_l19_pal(void) {
    int phase;
    int movement;
    float distance;

    if (g_hero.vehicle_mode == HERO_AS_RATCHET || g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT) {
        g_hero.capsule_top_target = 0.8f;
        g_hero.capsule_bottom_target = 0.7f;
        g_hero.capsule_radius_target = 0.45f;
    }

    phase = g_hero.state.control_mode;
    if (phase == HERO_MODE_JUMP) {
        if (g_hero.takeoff_frame < g_hero.state_timer) {
            if (g_hero.past_jump_apex == 0) {
                g_hero.capsule_bottom_target = g_hero.jump_capsule_bottom;
            }
        }
    } else {
        movement = g_hero.state.current;
        if (movement == HERO_STATE_FALL) {
            g_hero.capsule_bottom_target = 0.5f;
        } else if (movement == HERO_STATE_CROUCH) {
            g_hero.capsule_top_target = PER_SEC(21);
        } else if ((u32)(phase - 0x11) < 2) {
            g_hero.capsule_top_target = 0;
            g_hero.capsule_bottom_target = 0;
        } else if (movement == HERO_STATE_FREEZE_IN_WATER) {
            g_hero.capsule_radius_target = 0.8f;
        }
    }

    if (g_hero.wall_hit == 0 || g_hero.state.prev_control_mode == HERO_MODE_WATER_SURFACE) goto slow;
    if (g_hero.state.prev2_control_mode == HERO_MODE_WATER_SURFACE)
        goto slow;
    if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
        if (g_hero.capsule_bottom < 0.53f)
            goto slow;
    }
    if (g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.in_water != 0) goto slow;

    distance = vec_distance_xy(g_hero.wall_contact_point, g_hero.motion.pos);
    if (distance > g_hero.capsule_radius * 0.5f)
        goto slow;
    return;

slow:
    {
        /* The channel block sits 0x250 into the runtime block; the block pointer
           is taken first and the runtime block is reached back from it. */
        u8 *p = &g_hero.capsule_top;
        float step = PAL_SPEED(0.02f);
        ApproachValue((float *)p, g_hero.capsule_top_target, step);
        ApproachValue((float *)(p + 4), g_hero.capsule_bottom_target, step);
        math_spring_float_to_goal(
            (float *)(p + 0x14),
            (float *)(p + 0x18),
            g_hero.capsule_radius_target,
            PAL_ACCEL(0.02f),
            PAL_ACCEL(0.3f),
            PAL_SPEED(PER_SEC(4)));
    }
}
