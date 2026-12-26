#include "common.h"
#include "pvars/snivelak_aiming_and_debris.h"
#include "structs/moby.h"

extern void moby_set_state(void *, s32, s32);
extern s32 g_snivelak_attach_rotation __attribute__((sda));
extern s32 g_snivelak_attach_offset __attribute__((sda));
extern s32 g_snivelak_voice_cue_count __attribute__((sda));
extern void anim_start_blended_pal(void *, s32, s32, void *);
extern u32 g_current_map_index[1];
extern float g_snivelak_angle_limit __attribute__((sda));
extern float g_snivelak_angle_rate __attribute__((sda));
extern char g_camera_l16_position[];
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern s32 FloatToInt(float);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern void math_update_wrapped_angle_offset(void *, void *, void *, float, float, float);
extern void gfx_update_color_fade_pal(void *, void *);
extern void *moby_get_hit(void *, s32, s32);
extern s32 FastDecTimer(void *);
extern float moby_update_aim_target_strength_pal(void *, void *);
extern s32 weapon_select_aim_target(void *, s32, float, float, s32, s32);
extern void DeleteMoby(void *);
extern void SetDeathBits_pal(void *, s32, s32);
extern s32 math_random_int_range(s32, s32);
extern u8 *g_linked_node_state_ptr __attribute__((nosda));
extern s32 g_frame_l16_counter[] __attribute__((sda));
extern s32 moby_pack_handle(void *);
extern u8 g_snivelak_shot_origin[] __attribute__((nosda));
extern u8 g_turret_aim_vector[] __attribute__((nosda));

/* func_L16_0040DAE0 is defined in L16_00403900.c (this unit has no $gp access for it). */

/* Arms the object the level has just spawned: the entry latch, the two measured speed
   ratios, the object's own timer, then the two children and the hero sensor. */
s32 snivelak_boss_update_pal(Moby *moby)
{
    SnivelakAimingAndDebrisVars *vars;
    u8 *effect_slot;
    float speed_rate_a;
    float speed_rate_b;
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
        speed_rate_b = vars->speed_b;
        speed_rate_a = (speed_rate_b + speed_rate_b) * 0.00040000002f;
        speed_rate_b = speed_rate_b * 0.020000001f;
        *(s32 *)&vars->move.radius = 0;
        vars->move.flags = vars->move.flags | 0x17;
        vars->info.morph = 1;
        vars->move.arrive_distance = 0.5f;
        vars->move.clearance = 1.0f;
        vars->move.max_step_up = 0.40000001f;
        vars->move.max_step_down = 0.40000001f;
        vars->move.max_slope = 1.5707965f;
        vars->move.walk_angle = 1.5533432f;
        moby_set_controller_speed_limits(moby, speed_rate_a, speed_rate_b, 0.0025132746f, 0.25132746f);
        moby_set_state(moby, 1, 0);
        if (moby->next_seq != 0)
            anim_start_blended_pal(moby, 0, 0, 0);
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
                  g_snivelak_angle_rate * 0.0003490659f, -1.0f);
    gfx_update_color_fade_pal(moby, &vars->reaction.fade.timer);
    effect_slot = moby_get_hit(moby, 0x10000, 0);
    if (FastDecTimer(&vars->info.hit_timer) == 0)
        effect_slot = 0;
    if (effect_slot != 0) {
        float effect_strength = *(float *)(effect_slot + 0x2C);

        if (vars->reaction.own_class_damage != 0.0f
            && *(u8 **)(effect_slot + 0x20) != 0
            && moby->oclass == *(s16 *)(*(u8 **)(effect_slot + 0x20) + 0xAA))
            *(float *)(effect_slot + 0x2C) = effect_strength * vars->reaction.own_class_damage;
        moby->hit_slot = MOBY_NO_HIT;
    }
    damage = moby_update_aim_target_strength_pal(moby, effect_slot);
    moby->hit_slot = MOBY_NO_HIT;
    vars->info.health = vars->info.health - damage;
    if ((float)vars->info.max_health * 0.33000001f <= damage || vars->info.health <= 0.0f) {
        if (moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 2);
        moby_set_state(moby, 9, 3);
    }
    if (vars->info.morph == 2) {
        DeleteMoby(vars->created);
        SetDeathBits_pal(moby, 0, 3);
        return 1;
    }
    zero = 0.0f;
    vars->sees_target = weapon_select_aim_target(moby, vars->aim_target, vars->attack_range, zero, 0, 0);
    vars->sees_target_2 = weapon_select_aim_target(moby, vars->aim_target_2, zero, zero, 0, 0);
    return 0;
}
