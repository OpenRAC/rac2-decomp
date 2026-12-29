#include "common.h"
#include "pvars/spider_bot.h"
#include "structs/ui_pal.h"
#include "structs/camera.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/pad.h"
#include "enums/game_mode.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/camera.h"
#include "game/audio.h"

extern int hero_set_move_state_l00_pal(int, int);
extern char g_gravity_direction_l00[] __attribute__((section(".sdata")));
extern int g_spider_bot_timer MACRO_ADDR;
extern char *g_spider_bot_effect_slot[] MACRO_ADDR;
extern char *g_spider_bot_effect_slot_gp SDATA(D_L00_001B2B4C);
extern int g_tracked_moby_flag;
extern int g_surface_probe_skip_l00;
extern float g_spider_bot_timer_rate __attribute__((sda)), g_vehicle_probe_lift_l00 __attribute__((sda)), g_vehicle_probe_radius_l00 __attribute__((sda));
extern int g_hud_timer_a_state_l00 __attribute__((sda)), g_spider_bot_state_value __attribute__((sda));
extern int g_current_game_mode_l00 __attribute__((sda));
extern UiState *g_ui_l00[] MACRO_ADDR;
extern char *g_turret_target_moby_l00[] MACRO_ADDR;
extern CameraSystem g_camera_l00;
extern char g_coll_hit_normal_l00[], g_collision_hit_l00[];
extern float g_wobbling_ball_angles[][2];
extern void moby_forward_position_call(char *, char *, int);
extern void moby_get_facing_direction(char *, char *);
extern int CollLine(char *, char *, int, char *, int);
extern void level_store_value_pair_pal(int, void (*)(void));
extern void hud_draw_timer_any(void), lancer_call_setup_any(void), helper_set_active_flag_any(void);
extern void part_steer_effect_direction(char *, char *, int);
extern void vec_transform_or_copy(char *, char *), shop_trigger_current_state_effect(char *, char *);
extern void vec_add_object_direction_scaled(char *, char *, float);
extern void anim_start_blended_pal(char *, int, int, int);
extern void pad_clamp_stick_to_vars_pal(char *), moby_steer_heading_to_target(char *), moby_move_with_friction_pal(char *), moby_find_nearby_same_kind_any(char *);
extern void snd_play_on_threshold_cross(void);
extern int fast_dec_word_timer(char *), CollideSweptSphere(char *), weapon_get_group(int);
extern void *part_spawn_blast_effect_moby_pal(char *, char *, char *, float);
extern void DamageNearbyMobys_pal(char *), effect_slot_free(int), DeleteMoby(char *);
extern void gfx_register_final_draw_callback(void (*)(char *), char *), ring_update_if_below_threshold(char *);
extern void mat_get_euler_angles(char *, char *);
extern int moby_transform_point_and_rotation_by_parent(char *, char *, char *, char *, char *, char *);
extern void euler_rotation_basis(char *, char *), part_queue_ground_shadow(char *, float);

/* Updates the spider bot: it is thrown, flies and bounces, walks on the ground it hits, and removes itself when its timer runs out (PAL: 50 Hz timings). */
void spider_bot_update_l00_pal(Moby *object)
{
    char oldpos[16], ahead[16], behind[16];
    SpiderBotVars *data = object->pvars;
    int i, result;
    float (*randoms)[2];
    if ((unsigned char)(char)object->state >= SPIDER_BOT_LANDS) {
        moby_forward_position_call(object, g_gravity_direction_l00, 1);
    } else {
        char *p = (char *)object->position;
        moby_get_facing_direction(p, g_gravity_direction_l00);
    }
    FastVecScale(g_gravity_direction_l00, g_gravity_direction_l00, -1.0f);
    FastVecScale(ahead, object->rot_rows[2], g_vehicle_probe_lift_l00);
    FastVecAdd(ahead, object->position, ahead);
    FastVecScale(behind, object->rot_rows[2], -1.0f);
    FastVecAdd(behind, object->position, behind);
    if (CollLine(ahead, behind, 2, object, 0)) {
        if (GetCollHitMaterial() == 2) {
            FastVecScale(g_gravity_direction_l00, g_coll_hit_normal_l00, 0.0009765625f);
            vec_scale_to_length(g_gravity_direction_l00, g_gravity_direction_l00, -1.0f);
            *(int *)(g_gravity_direction_l00 + 0x14) = 1;
        } else g_tracked_moby_flag = 0;
        if (GetCollHitMaterial() == 6)
            g_surface_probe_skip_l00 = 1;
        else g_surface_probe_skip_l00 = 0;
    } else {
        g_tracked_moby_flag = 0;
        *(int *)(g_gravity_direction_l00 + 0x18) = 0;
    }
    ForceClaimNotice(6, 0, 1);
    /* Each case is its own block: the address-taken locals leave their stack slots when the
     * switch ends, and the attachment block below reuses that space. */
    switch ((unsigned char)(char)object->state) {
    case 0: {
        object->state = SPIDER_BOT_IS_THROWN;
        data->step_length = 0;
        object->scale = 0.00025f;
        g_spider_bot_timer = 1500;
        object->collision = 0;
        randoms = g_wobbling_ball_angles;
        i = 97;
        do {
            i--;
            (*randoms)[0] = math_random_angle();
            (*randoms)[1] = math_random_signed_float_range(720.0f, 2160.0f) * 0.0003490659f;
            randoms++;
        } while (i >= 0);
        if (g_ui_l00[0]) level_store_value_pair_pal(0, hud_draw_timer_any);
    }
        /* fall through */
    case 1: {
        if (g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE || g_current_game_mode_l00 == GAME_MODE_CUTSCENE || g_hero.state.current == HERO_STATE_STAND_STILL || g_hero.state.current == HERO_STATE_AT_TARGET_POSE || g_hero.state.current == HERO_STATE_BRAKE_AT_TARGET_POSITION ||
            g_hero.state.current == HERO_STATE_LEDGE_HANG_ENTRY || g_hero.state.current == HERO_STATE_LEDGE_HANG || g_hero.state.current == HERO_STATE_BOUNCE_JUMP || g_hero.state.current == HERO_STATE_GRIND) {
            lancer_call_setup_any();
            object->state = SPIDER_BOT_IS_STOPPED;
            helper_set_active_flag_any();
            data->spider_bot_state = 0;
            break;
        }
        object->scale += 0.01f;
        if (object->scale > 0.01811f)
            object->scale = 0.01811f;
        qcopy(oldpos, object->position);
        FastVecAdd(object->position, object->position, data);
        part_steer_effect_direction(g_spider_bot_effect_slot[0], data, 0);
        vec_transform_or_copy(object->position, object->position);
        shop_trigger_current_state_effect(data, data);
        vec_add_object_direction_scaled(object->position, data, 0.0044f);
        if (CollLine(oldpos, object->position, 2, object, 0)) {
            char *hitinfo = g_collision_hit_l00;
            Moby *hit = *(char **)(hitinfo + 0x18);
            if (hit && (hit == g_hero.moby || hit->oclass == MOBY_CLASS_SPIDERBOT_GLOVE)) break;
            qcopy(object->position, hitinfo + 0x20);
            vec_clear_128(data);
            ForceClaimNotice(6, 0, 1);
            hero_set_move_state_l00_pal(28, 1);
            cam_switch_to_camera_27(object->position, object->rot, object);
            object->state = SPIDER_BOT_LANDS;
            anim_start_blended_pal(object, 1, 0, 10);
            object->anim_speed = 0;
            return;
        }
        break;
    }
    case 2: {
        object->state = SPIDER_BOT_WALKS;
        PlayMobySound(2, 0, object);
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode_l00 == GAME_MODE_CUTSCENE) {
            lancer_call_setup_any();
            object->state = SPIDER_BOT_STARTS_TO_EXPLODE;
            data->spider_bot_state = 0;
        }
        break;
    }
    case 3: {
        pad_clamp_stick_to_vars_pal(object);
        moby_steer_heading_to_target(object);
        moby_move_with_friction_pal(object);
        moby_find_nearby_same_kind_any(object);
        snd_play_on_threshold_cross();
        if (fast_dec_word_timer((char *)&g_spider_bot_timer)) {
            object->state = SPIDER_BOT_STARTS_TO_EXPLODE;
            data->spider_bot_state = 8;
        }
        if (g_pad_state.pressed & PAD_CIRCLE) {
            object->state = SPIDER_BOT_STARTS_TO_EXPLODE;
            data->spider_bot_state = 8;
        }
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode_l00 == GAME_MODE_CUTSCENE) {
            lancer_call_setup_any();
            object->state = SPIDER_BOT_STARTS_TO_EXPLODE;
            data->spider_bot_state = 0;
        }
        break;
    }
    case 4: {
        struct {
            char start[16], end[16], velocity[16];
            char *owner;
            int flags, mode;
            float radius, friction, elasticity;
            int field48, field4c, enabled, surface, field58;
        } collision;
        qcopy(oldpos, object->position);
        FastVecAdd(object->position, object->position, data);
        vec_add_object_direction_scaled(object->position, data, 0.0088f);
        vec_transform_or_copy(object->position, object->position);
        shop_trigger_current_state_effect(data, data);
        qcopy(collision.start, oldpos);
        qcopy(collision.end, object->position);
        qcopy(collision.velocity, data);
        collision.radius = 0.2f;
        collision.friction = 0.85f;
        collision.elasticity = 0.75f;
        collision.enabled = 1;
        collision.owner = object;
        collision.flags = 0;
        collision.mode = 0;
        collision.field48 = 0;
        collision.field4c = 0;
        collision.field58 = 0;
        result = CollideSweptSphere((char *)&collision);
        qcopy(object->position, collision.end);
        qcopy(data, collision.velocity);
        if (result == 2) {
            if (weapon_get_group(collision.surface) || collision.surface == 12) {
                object->state = SPIDER_BOT_STARTS_TO_EXPLODE;
                data->spider_bot_state = 8;
            } else {
                object->state = result;
                vec_clear_128(data);
            }
        } else if (FastVecLength(data) > 0.4f) {
            object->state = SPIDER_BOT_STARTS_TO_EXPLODE;
            data->spider_bot_state = 8;
        }
        break;
    }
    case 9: {
        object->state = SPIDER_BOT_EXPLODES;
        helper_set_active_flag_any();
    }
        /* fall through */
    case 5: {
        char direction[16];
        if (fast_dec_word_timer(&data->spider_bot_state)) {
            vec_scale_to_length(direction, object->rot_rows, 1.0f);
            part_spawn_blast_effect_moby_pal(object, object->position, direction, object->position[2]);
            PlayMobySound(1, 0, object);
            object->state = SPIDER_BOT_HAS_EXPLODED;
            object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode_l00 == GAME_MODE_CUTSCENE) {
                lancer_call_setup_any();
                data->spider_bot_state = 0;
            } else data->spider_bot_state = PAL_FRAMES(g_spider_bot_state_value);
            data->body_radius = 0;
        }
        break;
    }
    case 6: {
        DamageNearbyMobys_pal(object);
        data->body_radius += g_spider_bot_timer_rate * (0.020000001f);
        if (fast_dec_word_timer(&data->spider_bot_state) && !data->is_silent) object->state = SPIDER_BOT_IS_REMOVED;
        break;
    }
    case 7: {
        if (fast_dec_word_timer(&data->spider_bot_state)) object->state = SPIDER_BOT_IS_REMOVED;
        break;
    }
    case 8: {
        if (g_hero.state.current == HERO_STATE_VISIBOMB) hero_set_move_state_l00_pal(0, 1);
        if (g_camera_l00.current->id == 27) lancer_call_setup_any();
        g_hud_timer_a_state_l00 = 0;
        level_store_value_pair_pal(0, 0);
        effect_slot_free((int)g_spider_bot_effect_slot_gp);
        DeleteMoby(object);
        return;
    }
    }
    gfx_register_final_draw_callback(ring_update_if_below_threshold, object);
    if ((unsigned char)(char)object->state >= SPIDER_BOT_LANDS && g_turret_target_moby_l00[0]) {
        char angles[16], adjusted[16], matrix[64];
        copy_matrix_rotation(matrix, object->rot_rows);
        mat_get_euler_angles(matrix, angles);
        moby_transform_point_and_rotation_by_parent(object, g_turret_target_moby_l00[0], object->position, angles, object->position, adjusted);
        euler_rotation_basis(object->rot_rows, adjusted);
    }
    part_queue_ground_shadow(object, g_vehicle_probe_radius_l00);
}
