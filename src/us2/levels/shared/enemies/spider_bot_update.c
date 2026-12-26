#include "include_asm.h"

#include "common.h"
#include "structs/ui_us2.h"
#include "pvars/spider_bot.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern char g_gravity_direction[] __attribute__((section(".sdata")));
extern int g_hud_timer_a MACRO_ADDR;
extern char *g_effect_direction_ptrs[] MACRO_ADDR;
extern char *D_001B27CC_gp SDATA(D_001B27CC);
extern int g_ground_align_override;
extern int g_surface_probe_skip;
extern float g_thrown_object_speed __attribute__((sda)), g_vehicle_probe_lift __attribute__((sda)), g_vehicle_probe_radius __attribute__((sda));
extern int g_hud_timer_a_state __attribute__((sda)), g_thrown_object_timer_init __attribute__((sda));
extern int g_current_game_mode __attribute__((sda));
extern UiState *g_ui[] MACRO_ADDR;
extern int g_pad_held_flags[];
extern char *g_turret_target_moby[] MACRO_ADDR;
extern char *g_camera_state_ptr[];
extern char g_coll_hit_normal[], g_collision_hit[];
extern float g_random_angle_pairs[][2];
extern void moby_forward_position_call(char *, char *, int);
extern void moby_get_facing_direction(char *, char *);
extern void FastVecScale(char *, char *, float);
extern void FastVecAdd(char *, char *, char *);
extern void vec_scale_to_length(char *, char *, float);
extern int CollLine(char *, char *, int, char *, int);
extern int GetCollHitMaterial(void);
extern int ForceClaimNotice(int, int, int);
extern float math_random_angle(void), math_random_signed_float_range(float, float);
extern void level_store_value_pair_us2(int, void (*)(void));
extern void moby_call_setup_b(void), helper_set_active_flag(void);
extern int hud_draw_timer(void);
extern void part_steer_effect_direction(char *, char *, int);
extern void vec_transform_or_copy(char *, char *), shop_trigger_current_state_effect(char *, char *);
extern void vec_add_object_direction_scaled(char *, char *, float);
extern void vec_clear_128(char *);
extern s32 hero_l00_set_move_state_us2(int, int);
extern void cam_switch_to_camera_27(char *, char *, char *);
extern void anim_start_blended(char *, int, int, int);
extern int PlayMobySound(int, int, char *);
extern void pad_clamp_stick_to_vars_us2(char *), moby_steer_heading_to_target(char *), moby_move_with_friction(char *), moby_find_nearby_same_kind(char *);
extern void snd_play_on_threshold_cross(void);
extern int fast_dec_word_timer(char *), CollideSweptSphere(char *), weapon_get_group(int);
extern float FastVecLength(char *);
extern char *part_spawn_blast_effect_moby(char *, char *, char *, float);
extern void DamageNearbyMobys(char *), table_clear_entry_flag(int), DeleteMoby(char *);
extern void gfx_register_final_draw_callback(void (*)(char *), char *), ring_update_if_below_threshold(char *);
extern void copy_matrix_rotation(char *, char *);
extern void mat_get_euler_angles(char *, char *);
extern int moby_transform_point_and_rotation_by_parent(char *, char *, char *, char *, char *, char *);
extern void euler_rotation_basis(char *, char *), part_queue_ground_shadow(char *, float);
extern void ref_US2_L00_003DEAF8_00(void), helper_set_active_flag(void);
extern int hud_draw_timer(void);

/* Updates the Spider Bot: it flies forward until it hits a surface, then rolls, explodes or expires, and aligns itself to the surface (US2 copy of spider_bot_update). */
void spider_bot_update_us2(Moby *spider_bot)
{
    char old_position[16], ahead_point[16], behind_point[16];
    SpiderBotVars *vars = spider_bot->pvars;
    Hero *player;
    int i, result;
    float (*randoms)[2];
    if ((unsigned char)(char)spider_bot->state >= 2) {
        moby_forward_position_call(spider_bot, g_gravity_direction, 1);
    } else {
        char *facing_point = (char *)spider_bot->position;
        moby_get_facing_direction(facing_point, g_gravity_direction);
    }
    FastVecScale(g_gravity_direction, g_gravity_direction, -1.0f);
    FastVecScale(ahead_point, spider_bot->rot_rows[2], g_vehicle_probe_lift);
    FastVecAdd(ahead_point, spider_bot->position, ahead_point);
    FastVecScale(behind_point, spider_bot->rot_rows[2], -1.0f);
    FastVecAdd(behind_point, spider_bot->position, behind_point);
    if (CollLine(ahead_point, behind_point, 2, spider_bot, 0)) {
        if (GetCollHitMaterial() == 2) {
            FastVecScale(g_gravity_direction, g_coll_hit_normal, 0.0009765625f);
            vec_scale_to_length(g_gravity_direction, g_gravity_direction, -1.0f);
            *(int *)(g_gravity_direction + 0x14) = 1;
        } else g_ground_align_override = 0;
        if (GetCollHitMaterial() == 6)
            g_surface_probe_skip = 1;
        else g_surface_probe_skip = 0;
    } else {
        g_ground_align_override = 0;
        *(int *)(g_gravity_direction + 0x18) = 0;
    }
    ForceClaimNotice(6, 0, 1);
    /* Each case is its own block: the address-taken locals leave their stack slots when the
     * switch ends, and the attachment block below reuses that space. */
    switch ((unsigned char)(char)spider_bot->state) {
    case 0: {
        spider_bot->state = 1;
        *(int *)&vars->step_length = 0;
        spider_bot->scale = 0.00025f;
        g_hud_timer_a = 1800;
        spider_bot->collision = 0;
        randoms = g_random_angle_pairs;
        i = 97;
        do {
            i--;
            (*randoms)[0] = math_random_angle();
            (*randoms)[1] = math_random_signed_float_range(720.0f, 2160.0f) * 0.0002908882452175021f;
            randoms++;
        } while (i >= 0);
        if (g_ui[0]) level_store_value_pair_us2(0, hud_draw_timer);
    }
        /* fall through */
    case 1: {
        player = &g_hero;
        if (player->state.current == HERO_STATE_APPROACH_TARGET_POSE || g_current_game_mode == 2 || player->state.current == HERO_STATE_STAND_STILL || player->state.current == HERO_STATE_AT_TARGET_POSE || player->state.current == HERO_STATE_BRAKE_AT_TARGET_POSITION ||
            player->state.current == HERO_STATE_LEDGE_HANG_ENTRY || player->state.current == HERO_STATE_LEDGE_HANG || player->state.current == HERO_STATE_BOUNCE_JUMP || player->state.current == HERO_STATE_GRIND) {
            ref_US2_L00_003DEAF8_00();
            spider_bot->state = 7;
            helper_set_active_flag();
            vars->spider_bot_state = 0;
            break;
        }
        spider_bot->scale += 0.01f;
        if (spider_bot->scale > 0.0181099995970726f)
            spider_bot->scale = 0.0181099995970726f;
        qcopy(old_position, spider_bot->position);
        FastVecAdd(spider_bot->position, spider_bot->position, vars);
        part_steer_effect_direction(g_effect_direction_ptrs[0], vars, 0);
        vec_transform_or_copy(spider_bot->position, spider_bot->position);
        shop_trigger_current_state_effect(vars, vars);
        vec_add_object_direction_scaled(spider_bot->position, vars, 0.003055555745959282f);
        if (CollLine(old_position, spider_bot->position, 2, spider_bot, 0)) {
            char *hit_info = g_collision_hit;
            char *hit = *(char **)(hit_info + 0x18);
            if (hit && (hit == player->moby || *(short *)(hit + 0xAA) == 0x907)) break;
            qcopy(spider_bot->position, hit_info + 0x20);
            vec_clear_128(vars);
            ForceClaimNotice(6, 0, 1);
            hero_l00_set_move_state_us2(HERO_STATE_VISIBOMB, 1);
            cam_switch_to_camera_27(spider_bot->position, spider_bot->rot, spider_bot);
            spider_bot->state = 2;
            anim_start_blended(spider_bot, 1, 0, 10);
            *(int *)&spider_bot->anim_speed = 0;
            return;
        }
        break;
    }
    case 2: {
        spider_bot->state = 3;
        PlayMobySound(2, 0, spider_bot);
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode == 2) {
            ref_US2_L00_003DEAF8_00();
            spider_bot->state = 9;
            vars->spider_bot_state = 0;
        }
        break;
    }
    case 3: {
        pad_clamp_stick_to_vars_us2(spider_bot);
        moby_steer_heading_to_target(spider_bot);
        moby_move_with_friction(spider_bot);
        moby_find_nearby_same_kind(spider_bot);
        snd_play_on_threshold_cross();
        if (fast_dec_word_timer((char *)&g_hud_timer_a)) {
            spider_bot->state = 9;
            vars->spider_bot_state = 10;
        }
        if (g_pad_held_flags[0] & 0x20) {
            spider_bot->state = 9;
            vars->spider_bot_state = 10;
        }
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode == 2) {
            ref_US2_L00_003DEAF8_00();
            spider_bot->state = 9;
            vars->spider_bot_state = 0;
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
        qcopy(old_position, spider_bot->position);
        FastVecAdd(spider_bot->position, spider_bot->position, vars);
        vec_add_object_direction_scaled(spider_bot->position, vars, 0.006111111491918564f);
        vec_transform_or_copy(spider_bot->position, spider_bot->position);
        shop_trigger_current_state_effect(vars, vars);
        qcopy(collision.start, old_position);
        qcopy(collision.end, spider_bot->position);
        qcopy(collision.velocity, vars);
        collision.radius = 0.2f;
        collision.friction = 0.85f;
        collision.elasticity = 0.75f;
        collision.enabled = 1;
        collision.owner = spider_bot;
        collision.flags = 0;
        collision.mode = 0;
        collision.field48 = 0;
        collision.field4c = 0;
        collision.field58 = 0;
        result = CollideSweptSphere((char *)&collision);
        qcopy(spider_bot->position, collision.end);
        qcopy(vars, collision.velocity);
        if (result == 2) {
            if (weapon_get_group(collision.surface) || collision.surface == 12) {
                spider_bot->state = 9;
                vars->spider_bot_state = 10;
            } else {
                spider_bot->state = result;
                vec_clear_128(vars);
            }
        } else if (FastVecLength(vars) > 0.4f) {
            spider_bot->state = 9;
            vars->spider_bot_state = 10;
        }
        break;
    }
    case 9: {
        spider_bot->state = 5;
        helper_set_active_flag();
    }
        /* fall through */
    case 5: {
        char direction[16];
        if (fast_dec_word_timer(&vars->spider_bot_state)) {
            vec_scale_to_length(direction, spider_bot->rot_rows, 1.0f);
            part_spawn_blast_effect_moby(spider_bot, spider_bot->position, direction, spider_bot->position[2]);
            PlayMobySound(1, 0, spider_bot);
            spider_bot->state = 6;
            spider_bot->flags |= 0x41;
            if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode == 2) {
                ref_US2_L00_003DEAF8_00();
                vars->spider_bot_state = 0;
            } else vars->spider_bot_state = g_thrown_object_timer_init;
            *(int *)&vars->body_radius = 0;
        }
        break;
    }
    case 6: {
        DamageNearbyMobys(spider_bot);
        vars->body_radius += g_thrown_object_speed * (1.0f / 60.0f);
        if (fast_dec_word_timer(&vars->spider_bot_state) && !vars->is_silent) spider_bot->state = 8;
        break;
    }
    case 7: {
        if (fast_dec_word_timer(&vars->spider_bot_state)) spider_bot->state = 8;
        break;
    }
    case 8: {
        if (g_hero.state.current == HERO_STATE_VISIBOMB) hero_l00_set_move_state_us2(HERO_STATE_IDLE, 1);
        if (*(short *)(g_camera_state_ptr[0] + 0x86) == 27) ref_US2_L00_003DEAF8_00();
        g_hud_timer_a_state = 0;
        level_store_value_pair_us2(0, 0);
        table_clear_entry_flag((int)D_001B27CC_gp);
        DeleteMoby(spider_bot);
        return;
    }
    }
    gfx_register_final_draw_callback(ring_update_if_below_threshold, spider_bot);
    if ((unsigned char)(char)spider_bot->state >= 2 && g_turret_target_moby[0]) {
        char angles[16], adjusted[16], matrix[64];
        copy_matrix_rotation(matrix, spider_bot->rot_rows);
        mat_get_euler_angles(matrix, angles);
        moby_transform_point_and_rotation_by_parent(spider_bot, g_turret_target_moby[0], spider_bot->position, angles, spider_bot->position, adjusted);
        euler_rotation_basis(spider_bot->rot_rows, adjusted);
    }
    part_queue_ground_shadow(spider_bot, g_vehicle_probe_radius);
}
