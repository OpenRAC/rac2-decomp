#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"

#include "pvars/snivelak_activation.h"
#include "structs/moby.h"
#include "globals/camera_position_data.h"

extern void anim_start_blended_pal(void *, s32, s32, s32);
extern u8 *g_beam_definition_table[] __attribute__((sda));
extern u8 g_snivelak_boss_state;
extern u8 *g_path_l16_table[];
extern s32 moby_apply_damage_to_object_pal(void *, void *, s32);
extern void group_wake_members(u8 *);
extern s32 weapon_select_aim_target(void *, s32, float, float, s32, s32);
extern CameraPositionData g_camera_l16_position;
extern u8 *g_moby_instance_table[] __attribute__((sda));
extern s32 g_group_id_limit[] __attribute__((sda));

/* Object update: on the first frame (+0x20 still zero) sets the state's defaults and
   rates; then, with +0x31 set and the object within 32 units of g_camera_l16_position, runs
   moby_update_ground_check and sets +0x6F to 30; marks the group when moby_apply_damage_to_object_pal reports, and
   runs weapon_select_aim_target on the state's two slots, keeping the object's +0x18 across them. */
void small_enemy_part_update_pal(Moby *moby)
{
    SnivelakActivationVars *state;

    state = moby->pvars;
    if (moby->state == 0) {
        state->move.clearance = 0;
        state->move.gravity = 0;
        state->reaction.state = 5;
        state->reaction.behavior = 3;
        state->reaction.bounce = 0.15f;
        state->move.radius = 1.868f;
        state->reaction.radius = 0.5f;
        state->reaction.height = 0.5f;
        state->move.max_step_up = 0.5f;
        state->move.max_step_down = 0.5f;
        state->move.max_slope = DEG(180);
        state->move.walk_angle = DEG(30);
        moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC_SQ(90)), 0.04188791f);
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
    if (moby->in_view && fast_vec_dist(moby->position, g_camera_l16_position.position) < 32.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 30;
    }
    if (moby_apply_damage_to_object_pal(moby, &state->reaction.fade.timer, 0))
        group_wake_members(moby);
    state->sees_target = weapon_select_aim_target(moby, state->aim_target, state->attack_range, 0.0f, 0, 0);
    state->sees_target_2 = weapon_select_aim_target(moby, state->aim_target_2, 0.0f, 0.0f, 0, 0);
    moby->position[2] = state->base_z;
}
