#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/ui.h"
#include "game/render.h"
#include "game/hero.h"
#include "game/camera.h"
#include "game/collision.h"

#include "structs/ui_us2.h"
#include "pvars/spider_bot.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern char g_gravity_direction[] __attribute__((section(".sdata")));
extern int g_hud_timer_a MACRO_ADDR;
extern char *g_effect_direction_ptrs[] MACRO_ADDR;
extern char *g_effect_direction_ptrs_gp SDATA(D_001B27CC);
extern int g_ground_align_override;
extern int g_surface_probe_skip;
extern float g_thrown_object_speed __attribute__((sda)), g_vehicle_probe_lift __attribute__((sda)), g_vehicle_probe_radius __attribute__((sda));
extern int g_hud_timer_a_state __attribute__((sda)), g_thrown_object_timer_init __attribute__((sda));
extern int g_current_game_mode __attribute__((sda));
extern UiState *g_ui[] MACRO_ADDR;
extern Moby *g_turret_target_moby[] MACRO_ADDR;
extern CameraSystem g_camera;
extern char g_coll_hit_normal[], g_collision_hit[];
extern float g_random_angle_pairs[][2];
extern void level_store_value_pair_us2(int, void (*)(void));
extern int hud_draw_timer(void);
extern s32 hero_set_move_state_l00_us2(int, int);
extern void pad_clamp_stick_to_vars_us2(char *), moby_steer_heading_to_target(char *), moby_move_with_friction(char *), moby_find_nearby_same_kind(char *);
extern void gfx_register_final_draw_callback(void (*)(char *), char *), ring_update_if_below_threshold(char *);
extern void ref_US2_L00_003DEAF8_00(void), helper_set_active_flag(void);
extern int hud_draw_timer(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
} SpiderBotUpdateGGravityDirection;

/* Updates the Spider Bot: it flies forward until it hits a surface, then rolls, explodes or expires, and aligns itself to the surface (US2 copy of spider_bot_update). */
void spider_bot_update_us2(Moby *object)
{
    char oldpos[16], ahead[16], behind[16];
    SpiderBotVars *data = object->pvars;
    int i, result;
    float (*randoms)[2];
    if ((unsigned char)(char)object->state >= SPIDER_BOT_LANDS) {
        moby_forward_position_call(object, g_gravity_direction, 1);
    } else {
        char *facing_point = (char *)object->position;
        moby_get_facing_direction(facing_point, g_gravity_direction);
    }
    FastVecScale(g_gravity_direction, g_gravity_direction, -1.0f);
    FastVecScale(ahead, object->rot_rows[2], g_vehicle_probe_lift);
    FastVecAdd(ahead, object->position, ahead);
    FastVecScale(behind, object->rot_rows[2], -1.0f);
    FastVecAdd(behind, object->position, behind);
    if (CollLine(ahead, behind, 2, object, 0)) {
        if (GetCollHitMaterial() == 2) {
            FastVecScale(g_gravity_direction, g_coll_hit_normal, 0.0009765625f);
            vec_scale_to_length(g_gravity_direction, g_gravity_direction, -1.0f);
            ((SpiderBotUpdateGGravityDirection *)g_gravity_direction)->unk_14 = 1;
        } else g_ground_align_override = 0;
        if (GetCollHitMaterial() == 6)
            g_surface_probe_skip = 1;
        else g_surface_probe_skip = 0;
    } else {
        g_ground_align_override = 0;
        ((SpiderBotUpdateGGravityDirection *)g_gravity_direction)->unk_18 = 0;
    }
    ForceClaimNotice(6, 0, 1);
    /* Each case is its own block: the address-taken locals leave their stack slots when the
     * switch ends, and the attachment block below reuses that space. */
    switch ((unsigned char)(char)object->state) {
    case 0: {
        object->state = SPIDER_BOT_IS_THROWN;
        data->step_length = 0;
        object->scale = 0.00025f;
        g_hud_timer_a = 1800;
        object->collision = 0;
        randoms = g_random_angle_pairs;
        i = 97;
        do {
            i--;
            (*randoms)[0] = math_random_angle();
            (*randoms)[1] = math_random_signed_float_range(720.0f, 2160.0f) * DEG_PER_SEC(1);
            randoms++;
        } while (i >= 0);
        if (g_ui[0]) level_store_value_pair_us2(0, hud_draw_timer);
    }
        /* fall through */
    case 1: {
        if (g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE || g_current_game_mode == GAME_MODE_CUTSCENE || g_hero.state.current == HERO_STATE_STAND_STILL || g_hero.state.current == HERO_STATE_AT_TARGET_POSE || g_hero.state.current == HERO_STATE_BRAKE_AT_TARGET_POSITION ||
            g_hero.state.current == HERO_STATE_LEDGE_HANG_ENTRY || g_hero.state.current == HERO_STATE_LEDGE_HANG || g_hero.state.current == HERO_STATE_BOUNCE_JUMP || g_hero.state.current == HERO_STATE_GRIND) {
            ref_US2_L00_003DEAF8_00();
            object->state = SPIDER_BOT_IS_STOPPED;
            helper_set_active_flag();
            data->spider_bot_state = 0;
            break;
        }
        object->scale += 0.01f;
        if (object->scale > 0.01811f)
            object->scale = 0.01811f;
        qcopy(oldpos, object->position);
        FastVecAdd(object->position, object->position, data);
        part_steer_effect_direction(g_effect_direction_ptrs[0], data, 0);
        vec_transform_or_copy(object->position, object->position);
        shop_trigger_current_state_effect(data, data);
        vec_add_object_direction_scaled(object->position, data, PER_SEC_SQ(11));
        if (CollLine(oldpos, object->position, 2, object, 0)) {
            char *hitinfo = g_collision_hit;
            Moby *hit = *(char **)(hitinfo + 0x18);
            if (hit && (hit == g_hero.moby || hit->oclass == MOBY_CLASS_SPIDERBOT_GLOVE)) break;
            qcopy(object->position, hitinfo + 0x20);
            vec_clear_128(data);
            ForceClaimNotice(6, 0, 1);
            hero_set_move_state_l00_us2(HERO_STATE_VISIBOMB, 1);
            cam_switch_to_camera_27(object->position, object->rot, object);
            object->state = SPIDER_BOT_LANDS;
            anim_start_blended(object, 1, 0, 10);
            object->anim_speed = 0;
            return;
        }
        break;
    }
    case 2: {
        object->state = SPIDER_BOT_WALKS;
        PlayMobySound(2, 0, object);
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode == GAME_MODE_CUTSCENE) {
            ref_US2_L00_003DEAF8_00();
            object->state = SPIDER_BOT_STARTS_TO_EXPLODE;
            data->spider_bot_state = 0;
        }
        break;
    }
    case 3: {
        pad_clamp_stick_to_vars_us2(object);
        moby_steer_heading_to_target(object);
        moby_move_with_friction(object);
        moby_find_nearby_same_kind(object);
        snd_play_on_threshold_cross();
        if (fast_dec_word_timer(&g_hud_timer_a)) {
            object->state = SPIDER_BOT_STARTS_TO_EXPLODE;
            data->spider_bot_state = 10;
        }
        if (g_pad_state.pressed & PAD_CIRCLE) {
            object->state = SPIDER_BOT_STARTS_TO_EXPLODE;
            data->spider_bot_state = 10;
        }
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode == GAME_MODE_CUTSCENE) {
            ref_US2_L00_003DEAF8_00();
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
        vec_add_object_direction_scaled(object->position, data, PER_SEC_SQ(22));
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
        result = CollideSweptSphere(&collision);
        qcopy(object->position, collision.end);
        qcopy(data, collision.velocity);
        if (result == 2) {
            if (weapon_get_group(collision.surface) || collision.surface == 12) {
                object->state = SPIDER_BOT_STARTS_TO_EXPLODE;
                data->spider_bot_state = 10;
            } else {
                object->state = result;
                vec_clear_128(data);
            }
        } else if (FastVecLength(data) > 0.4f) {
            object->state = SPIDER_BOT_STARTS_TO_EXPLODE;
            data->spider_bot_state = 10;
        }
        break;
    }
    case 9: {
        object->state = SPIDER_BOT_EXPLODES;
        helper_set_active_flag();
    }
        /* fall through */
    case 5: {
        char direction[16];
        if (fast_dec_word_timer(&data->spider_bot_state)) {
            vec_scale_to_length(direction, object->rot_rows, 1.0f);
            part_spawn_blast_effect_moby(object, object->position, direction, object->position[2]);
            PlayMobySound(1, 0, object);
            object->state = SPIDER_BOT_HAS_EXPLODED;
            object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode == GAME_MODE_CUTSCENE) {
                ref_US2_L00_003DEAF8_00();
                data->spider_bot_state = 0;
            } else data->spider_bot_state = g_thrown_object_timer_init;
            data->body_radius = 0;
        }
        break;
    }
    case 6: {
        DamageNearbyMobys(object);
        data->body_radius += g_thrown_object_speed * (1.0f / 60.0f);
        if (fast_dec_word_timer(&data->spider_bot_state) && !data->is_silent) object->state = SPIDER_BOT_IS_REMOVED;
        break;
    }
    case 7: {
        if (fast_dec_word_timer(&data->spider_bot_state)) object->state = SPIDER_BOT_IS_REMOVED;
        break;
    }
    case 8: {
        if (g_hero.state.current == HERO_STATE_VISIBOMB) hero_set_move_state_l00_us2(HERO_STATE_IDLE, 1);
        if (g_camera.current->id == 27) ref_US2_L00_003DEAF8_00();
        g_hud_timer_a_state = 0;
        level_store_value_pair_us2(0, 0);
        effect_slot_free((int)g_effect_direction_ptrs_gp);
        DeleteMoby(object);
        return;
    }
    }
    gfx_register_final_draw_callback(ring_update_if_below_threshold, object);
    if ((unsigned char)(char)object->state >= SPIDER_BOT_LANDS && g_turret_target_moby[0]) {
        char angles[16], adjusted[16], matrix[64];
        copy_matrix_rotation(matrix, object->rot_rows);
        mat_get_euler_angles(matrix, angles);
        moby_transform_point_and_rotation_by_parent(object, g_turret_target_moby[0], object->position, angles, object->position, adjusted);
        euler_rotation_basis(object->rot_rows, adjusted);
    }
    part_queue_ground_shadow(object, g_vehicle_probe_radius);
}
