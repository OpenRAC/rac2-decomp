#include "include_asm.h"

#include "common.h"
#include "pvars/snivelak_activation.h"
#include "structs/moby.h"

extern s32 func_313EA0(s32);
extern void moby_set_state(void *, s32, s32);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern float fast_vec_dist(void *, void *);
extern u8 *g_beam_definition_table[] __attribute__((sda));
extern u8 g_snivelak_boss_state;
extern s32 fast_dec_word_timer(void *);
extern u8 *g_path_l16_table[];
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern s32 FloatToInt(float);
extern void moby_update_ground_check(void *);
extern s32 moby_apply_damage_to_object_pal(void *, void *, s32);
extern void group_wake_members(u8 *);
extern s32 weapon_select_aim_target(void *, s32, float, float, s32, s32);
extern float g_camera_l16_position[];
extern u8 *g_moby_instance_table[] __attribute__((sda));
extern s32 g_group_id_limit[] __attribute__((sda));
extern void *moby_get_hit(void *, s32, s32);
extern s32 coll_test_point(void *, s32, void *, float);

/* Object update: on the first frame (+0x20 still zero) sets the state's defaults and
   rates; then, with +0x31 set and the object within 32 units of D_L16_001B9B00, runs
   func_002A93B0 and sets +0x6F to 30; marks the group when func_PAL_002B1A50 reports, and
   runs func_002B3BA8 on the state's two slots, keeping the object's +0x18 across them. */
void small_enemy_part_update_pal(Moby *moby)
{
    SnivelakActivationVars *state;

    state = moby->pvars;
    if (moby->state == 0) {
        *(s32 *)&state->move.clearance = 0;
        *(s32 *)&state->move.gravity = 0;
        state->reaction.state = 5;
        state->reaction.behavior = 3;
        state->reaction.bounce = 0.15f;
        state->move.radius = 1.868f;
        state->reaction.radius = 0.5f;
        state->reaction.height = 0.5f;
        state->move.max_step_up = 0.5f;
        state->move.max_step_down = 0.5f;
        state->move.max_slope = 3.141593f;
        state->move.walk_angle = 0.52359885f;
        moby_set_controller_speed_limits(moby, 0.0032000002f, 0.080000006f, 0.00062831864f, 0.04188791f);
        state->move.flags |= 2;
        if (state->info.max_health == 0) {
            state->info.max_health = 1;
            state->info.health = 1.0f;
        }
        moby_set_state(moby, 1, 0);
        if (moby->next_seq)
            anim_start_blended_pal(moby, 0, 0, 0);
        state->info.look_range = FloatToInt(18.0f);
        state->info.look_height = FloatToInt(16.0f);
        state->base_z = moby->position[2];
    }
    if (moby->in_view && fast_vec_dist(moby->position, g_camera_l16_position) < 32.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 30;
    }
    if (moby_apply_damage_to_object_pal(moby, &state->reaction.fade.timer, 0))
        group_wake_members(moby);
    state->sees_target = weapon_select_aim_target(moby, state->aim_target, state->attack_range, 0.0f, 0, 0);
    state->sees_target_2 = weapon_select_aim_target(moby, state->aim_target_2, 0.0f, 0.0f, 0, 0);
    moby->position[2] = state->base_z;
}
