#include "common.h"
#include "pvars/snivelak_activation.h"
#include "pvars/snivelak.h"
#include "pvars/snivelak_aiming_and_debris.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void moby_set_state(void *, s32, s32);

extern void euler_rotation_basis(void *, void *);

extern void multiply_matrix3x3(void *, void *, void *);

extern void transform_vector(void *, void *, void *);

extern s32 g_snivelak_attach_rotation __attribute__((sda));

extern s32 g_snivelak_attach_offset __attribute__((sda));

extern s32 g_snivelak_voice_cue_count __attribute__((sda));

extern char g_hero_l16_moby[] __attribute__((nosda));

extern float g_snivelak_hover_height_offset __attribute__((sda));

extern float g_snivelak_hover_limit __attribute__((nosda));

extern void anim_start_blended(void *, s32, s32, void *);

extern u32 g_current_map_index[1];

extern float g_snivelak_angle_limit __attribute__((sda));

extern float g_snivelak_angle_rate __attribute__((sda));

extern char g_camera_l16_position[];

extern void moby_set_controller_speed_limits(void *, float, float, float, float);

extern s32 FloatToInt(float);

extern float fast_vec_dist(void *, void *);

extern void moby_update_ground_check(void *);

extern void math_update_wrapped_angle_offset(void *, void *, void *, float, float, float);

extern void gfx_update_color_fade(void *, void *);

extern void *moby_get_hit(void *, s32, s32);

extern s32 FastDecTimer(void *);

extern float moby_update_aim_target_strength(void *, void *);

extern s32 weapon_select_aim_target(void *, s32, float, float, s32, s32);

extern void DeleteMoby(void *);

extern void SetDeathBits(void *, s32, s32);

extern float math_interpolate_between_limits(s32, s32, float, float);

extern void vec_store_transformed_entry(void *, s32, void *, float, float);

extern void moby_init_child_from_parent(void *, void *);

extern void math_approach_target_with_braking(void *, float, float, float, float);

extern char *SpawnExplosion(void *, s32, s32, s32, s32, s32, s32, s32, float, float,
                          s32, s32, s32, s32);

extern char g_snivelak_voice_cues[] __attribute__((nosda));

extern char g_str_snivelak_voice_debug_a[] __attribute__((nosda));

extern char g_str_snivelak_voice_debug_b[] __attribute__((nosda));

extern void STUB_printf(void *);

extern s32 snd_resume_music_stream(void);

extern int fast_dec_word_timer(void *);

extern void snd_play_unplayed_voice_line(void *, s32, s32);

extern s32 math_random_int_range(s32, s32);

extern float math_random_angle(void);

extern void gfx_draw_beam_quads_glows_alt(void *, s32, s32, s32, float, float, float, s32, void *);

/* Raises the handle's measured flag, rebuilds the motion record from the level's
   pair of measured vectors and submits both halves of the sub-object. */
/* Sets up a child object so it starts on the parent's position and direction. */
void snivelak_attach_child_to_parent_pose(Moby *child, u8 *parent)
{
    u8 basis[0x30];

    moby_set_state(child, 1, -1);
    child->flags |= MOBY_OWN_MATRIX;
    euler_rotation_basis(basis, &g_snivelak_attach_rotation);
    multiply_matrix3x3(child->rot_rows, parent, basis);
    transform_vector(child->position, &g_snivelak_attach_offset, parent);
}

/* Raises the level's one-shot flag while the counter is low, then hands the sub-object
   its tail record. */
/* Plays voice lines and a sound when the hero reaches certain moments of the fight. */
void snivelak_play_voice_cues(Moby *moby)
{
    SnivelakVars *vars;
    u8 *hero;
    u8 *voice;

    vars = moby->pvars;
    hero = g_hero_l16_moby;
    if (*(s32 *)(hero + 0x2294) == 0x39) {
        if (*(s32 *)(hero + 0x1B8) == 0) {
            STUB_printf(g_str_snivelak_voice_debug_a);
            snd_play_unplayed_voice_line(moby, 0x1C, 0x20);
            g_snivelak_voice_cue_count++;
        }
    }
    voice = g_snivelak_voice_cues;
    if (*(s16 *)(voice + 0x72) == 3 && *(s16 *)(voice + 0x6C) < 0x1770) {
        STUB_printf(g_str_snivelak_voice_debug_b);
        snd_resume_music_stream();
    }
    fast_dec_word_timer(&vars->voice_delay);
}

/* func_L16_00413EC8 is defined in L16_00403900.c (this unit has no $gp access for it). */

/* Two timed transitions of the same handle: the first drops the swung state once the
   measured clock passes the level's threshold, the second raises it below the other. */
/* Switches the boss between a flying state and a hovering state depending on how high the hero is. */
void snivelak_switch_fly_hover_state(Moby *moby)
{
    SnivelakVars *vars;
    u8 *hero;

    vars = moby->pvars;
    if (vars->has_started != 0) {
        if (vars->initial_height + g_snivelak_hover_height_offset > g_snivelak_hover_limit) {
            vars->has_started = 0;
            vars->last_state = moby->state;
            vars->last_behavior = moby->behavior;
            moby_set_state(moby, 0x10, 4);
        }
    } else {
        hero = g_hero_l16_moby;
        if (*(s32 *)(hero + 0x2294) != 0x81
            && vars->initial_height + g_snivelak_hover_height_offset < *(float *)(hero + 0xD8)) {
            vars->rise_speed = 0;
            vars->has_started = 1;
            if (moby->next_seq != 0x16)
                anim_start_blended(moby, 0x16, 0, 0x1E);
            if (*(u8 *)(((u8 *)vars->body) + 0x43) == 0xA)
                anim_start_blended(vars->body, 0, 0, 0x1E);
        }
    }
}

/* func_L16_0040DAE0 is defined in L16_00403900.c (this unit has no $gp access for it). */

/* Arms the object the level has just spawned: the entry latch, the two measured speed
   ratios, the object's own timer, then the two children and the hero sensor. */
/* Updates the Snivelak boss each frame: setup, hearing the hero, taking damage; returns 1 when it dies. */
s32 snivelak_boss_update(Moby *moby)
{
    SnivelakAimingAndDebrisVars *vars;
    u8 *hit;
    float speedA;
    float speedB;
    float zero;
    float damage;

    vars = moby->pvars;
    if (moby->state == 0) {
        if (g_current_map_index[0] == 0x10
            && (moby->uid == 0x27 || moby->uid == 0x114))
            vars->third_part_lost = 1;
        if (vars->third_part_lost != 0)
            vars->highest_z = moby->position[2] + 300.0f;
        vars->reaction.state = 8;
        vars->reaction.behavior = 3;
        vars->reaction.bounce = 0.15000001f;
        vars->path_point = 0;
        vars->reaction.radius = 0.5f;
        vars->reaction.height = 0.5f;
        if (vars->info.max_health == 0) {
            vars->info.max_health = 5;
            vars->info.health = 5.0f;
        }
        speedB = vars->speed_b;
        speedA = (speedB + speedB) * 0.00027777778f;
        speedB = speedB * 0.016666668f;
        *(s32 *)&vars->move.radius = 0;
        vars->move.flags = vars->move.flags | 0x17;
        vars->info.morph = 1;
        vars->move.arrive_distance = 0.5f;
        vars->move.clearance = 1.0f;
        vars->move.max_step_up = 0.40000001f;
        vars->move.max_step_down = 0.40000001f;
        vars->move.max_slope = 1.5707965f;
        vars->move.walk_angle = 1.5533432f;
        moby_set_controller_speed_limits(moby, speedA, speedB, 0.0017453295f, 0.20943955f);
        moby_set_state(moby, 1, 0);
        if (moby->next_seq != 0)
            anim_start_blended(moby, 0, 0, 0);
        vars->info.look_range = FloatToInt(17.0f);
        vars->info.look_height = FloatToInt(32.0f);
    }
    if (moby->in_view != 0) {
        if (fast_vec_dist(moby->position, g_camera_l16_position) < 24.0f) {
            moby_update_ground_check(moby);
            moby->shadow_range = 0x16;
        }
    }
    math_update_wrapped_angle_offset(moby, &vars->bob_phase, &vars->bob_offset, g_snivelak_angle_limit,
                  g_snivelak_angle_rate * 0.00029088825f, -1.0f);
    gfx_update_color_fade(moby, &vars->reaction.fade.timer);
    hit = moby_get_hit(moby, 0x10000, 0);
    if (FastDecTimer(&vars->info.hit_timer) == 0)
        hit = 0;
    if (hit != 0) {
        float v = *(float *)(hit + 0x2C);

        if (vars->reaction.own_class_damage != 0.0f
            && *(u8 **)(hit + 0x20) != 0
            && moby->oclass == *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA))
            *(float *)(hit + 0x2C) = v * vars->reaction.own_class_damage;
        moby->hit_slot = MOBY_NO_HIT;
    }
    damage = moby_update_aim_target_strength(moby, hit);
    moby->hit_slot = MOBY_NO_HIT;
    vars->info.health = vars->info.health - damage;
    if ((float)vars->info.max_health * 0.33000001f <= damage || vars->info.health <= 0.0f) {
        if (moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 3);
        moby_set_state(moby, 9, 3);
    }
    if (vars->info.morph == 2) {
        DeleteMoby(vars->created);
        SetDeathBits(moby, 0, 3);
        return 1;
    }
    zero = 0.0f;
    vars->sees_target = weapon_select_aim_target(moby, vars->aim_target, vars->attack_range, zero, 0, 0);
    vars->sees_target_2 = weapon_select_aim_target(moby, vars->aim_target_2, zero, zero, 0, 0);
    return 0;
}

extern void moby_bob_along_sine_wave(void *);
extern float g_snivelak_part_threshold __attribute__((nosda));
extern u8 *g_linked_node_state_ptr __attribute__((nosda));
extern float g_snivelak_camera_distance __attribute__((sda));
extern float g_snivelak_camera_height __attribute__((sda));
extern void follow_camera_set_distance(s32, float, float);
extern void follow_camera_set_height(float, float);
extern float IntToFloat(s32);
extern void hud_start_overlay(s32, s32, float);
extern s32 g_frame_l16_counter[] __attribute__((sda));
extern u8 *snivelak_spawn_rock_projectile(void *, s32);
extern s32 moby_pack_handle(void *);
extern void moby_set_light_color(void *, s32);
extern void value_set_and_smooth(void *, void *, s32, s32, float);
extern void moby_transform_joint_point(void *, s32, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern char *SpawnEA7Moby(void *, void *, void *, s32, float);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern float g_snivelak_shot_speed __attribute__((sda));
extern u8 g_snivelak_shot_origin[] __attribute__((nosda));
extern void FastVecScale(void *, void *, float);
extern float vec_length_xy(void *);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern float FastAddRotations(float, float);
extern void moby_update_eased_node(void *, void *, s32, float, float);
extern u8 g_turret_aim_vector[] __attribute__((nosda));
extern float g_turret_ease_rate_a __attribute__((sda));
extern float g_turret_ease_rate_b __attribute__((sda));

/* Updates a boss part each frame: follows the parent, makes sounds and moves the children. */
void snivelak_part_update(Moby *moby)
{
    SnivelakVars *state;
    s32 value;
    float rate;
    state = moby->pvars;
    if (state->has_started != 0)
        moby_bob_along_sine_wave(moby);
    if (moby->behavior != 0) {
        if (g_snivelak_part_threshold > 118.0f && *(s16 *)(g_linked_node_state_ptr + 0x86) == 0) {
            rate = 0.003f;
            follow_camera_set_distance(0, g_snivelak_camera_distance, rate);
            follow_camera_set_height(g_snivelak_camera_height, rate);
        }
        hud_start_overlay(11, 0, state->info.health / IntToFloat(state->info.max_health));
        if ((g_frame_l16_counter[0] & 31) == (((s32)moby >> 8) & 31))
            snivelak_spawn_rock_projectile(moby, 0);
        moby_update_ground_check(moby);
    }
    gfx_update_color_fade(moby, (u8 *)state + 0x50);
    value = moby_pack_handle(moby);
    if (state->body) moby_set_light_color(state->body, value);
    if (state->first_light) moby_set_light_color(state->first_light, value);
    if (state->second_light) moby_set_light_color(state->second_light, value);
    if (moby->state_time < 0xFFFF) ++moby->state_time;
    value_set_and_smooth(state->body, &state->body_turn, 2, 1, 4.0f);
}

/* Aims the turret part at the hero and swivels it, limited to a safe angle. */
void turret_l16_aim_at_hero(Moby *moby)
{
    float partPos[4];
    float target[4];
    SnivelakActivationVars *state;
    u8 *aimPoint;
    float value;
    float scale;
    state = moby->pvars;
    fast_dec_word_timer(&state->call_delay);
    FastDecTimer(&state->timer_23C);
    if (moby->state_time < 0xFFFF) ++moby->state_time;
    moby_transform_joint_to_world(moby, 0, partPos);
    if (moby->state != 4) {
        aimPoint = ((u8 *)state->aim.position);
        value = fast_vec_dist(partPos, aimPoint) - 1.0f;
        FastVecScale(target, g_turret_aim_vector, value + value);
        target[2] = 0.0f;
        FastVecAdd(target, target, aimPoint);
        FastVecSub(partPos, target, partPos);
        state->joint0_turn.goal[2] = fast_subtract_rotations(fast_arc_tan(partPos[0], partPos[1]), moby->rot[2]);
        moby_transform_joint_to_world(moby, 1, partPos);
        FastVecSub(partPos, target, partPos);
        value = fast_subtract_rotations(-fast_arc_tan(vec_length_xy(partPos), partPos[2]), moby->rot[1]);
        if (value > 0.523598849773407f) value = 0.523598849773407f;
        else if (value < -0.523598849773407f) value = -0.523598849773407f;
        state->joint1_turn.goal[1] = value;
        scale = 0.5f;
    } else {
        scale = 0.085f;
        state->joint0_turn.goal[2] = FastAddRotations(state->joint0_turn.rot[2], 0.523598849773407f);
    }
    moby_update_eased_node(moby, &state->joint0_turn, 0, g_turret_ease_rate_a * scale, g_turret_ease_rate_b * scale);
    moby_update_eased_node(moby, &state->joint1_turn, 1, g_turret_ease_rate_a * scale, g_turret_ease_rate_b * scale);
}
