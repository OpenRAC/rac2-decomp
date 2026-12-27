#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/math.h"
#include "vector_math.h"

#include "pvars/siberius_group_entity.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int moby_apply_damage_to_object_pal(char *, void *, int);
extern void entity_set_group_alert_a(char *);
extern void entity_handle_death_or_respawn_pal(char *);
extern void entity_follow_platform(char *);
extern int weapon_select_aim_target(char *, int, void *, int, float, float);
extern float g_group_entity_accel_step __attribute__((sda));
extern float g_group_entity_speed_limit __attribute__((sda));
extern CameraSystem g_camera_l07;

/* In state 0, set up the object's state block (offsets in ascending order, with +0x98 first and
   +0x30 last, as retail's store schedule requires). Then: within 24 units of g_camera_eye_l07 while
   +0x31 is set, call moby_update_ground_check; restart the sound when its slot no longer belongs to the
   object; run entity_set_group_alert_a and entity_handle_death_or_respawn_pal on a moby_apply_damage_to_object_pal count of two or more or
   when +0x2E is 2; and follow the platform at +0x260 unless the state byte is 8. */
void group_entity_base_update_pal(Moby *moby)
{
    SiberiusGroupEntityVars *vars = moby->pvars;
    VoicePoolRow *slot;
    float accel_step, speed_limit;

    if (moby->state == 0) {
        vars->info.look_range = FloatToInt(15.0f);
        vars->info.look_height = FloatToInt(2.4f);
        vars->reaction.state = 7;
        vars->info.morph = 1;
        vars->reaction.ignores_small = 1;
        accel_step = g_group_entity_accel_step;
        speed_limit = g_group_entity_speed_limit;
        accel_step *= PAL_ACCEL(PER_SEC_SQ(1));
        speed_limit *= PAL_SPEED(PER_SEC(1));
        vars->reaction.behavior = 3;
        vars->reaction.radius = 0.5f;
        vars->reaction.height = 0;
        vars->reaction.bounce = 0.15f;
        vars->reaction.small_hit = 1.0f;
        vars->reaction.big_hit = 1.0f;
        vars->move.radius = 0.45f;
        vars->move.clearance = 0;
        vars->move.accel = accel_step;
        vars->move.braking = accel_step;
        vars->move.max_speed = speed_limit;
        vars->move.flags |= 0x15;
        vars->info.aim_height = 0;
        qcopy(vars->goal_offset, moby->position);
        if (vars->was_hit)
            moby_set_state(moby, 1, 0);
        else {
            moby->collision = 0;
            moby->flags = (moby->flags | 0x41) & 0xEFFF;
            moby_set_state(moby, 8, 4);
        }
    }
    if (moby->in_view && fast_vec_dist(moby->position, g_camera_l07.pos) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 22;
    }
    if (moby->behavior != 4) {
        slot = VOICE_ROW(vars->slot);
        if ((char *)slot->voice.moby != moby || !slot->voice.state)
            vars->slot = PlayMobySound(1, 4, moby);
    }
    if (moby_apply_damage_to_object_pal(moby, &vars->reaction.fade.timer, 0) >= 2 || vars->info.morph == 2) {
        entity_set_group_alert_a(moby);
        entity_handle_death_or_respawn_pal(moby);
    }
    weapon_select_aim_target(moby, vars->aim_target, 0, 0, 0.0f, 0.0f);
    if ((s32)vars->platform && moby->state != 8)
        entity_follow_platform(moby);
}

typedef struct {
    u8 pad000[0x1C8];
    f32 cam[9];
    f32 f1EC;
    u8 pad1F0[0x220 - 0x1F0];
    f32 home[4];
    u8 pad230[0x260 - 0x230];
    u8 *target;
} EntityMoveTrackedVars;
extern f32 g_group_entity_accel_step __attribute__((sda));
extern f32 g_group_entity_speed_limit __attribute__((sda));
extern f32 g_tracked_height_offset __attribute__((sda));
extern int moby_turn_toward_target_and_step_pal(void *, float *, float);

/* Follow the camera height between the moby's home and the hero, never under the floor. */
float entity_move_to_tracked_height_pal(Moby *moby, float *goal_pos, float turn_rate)
{
    f32 home_pos[4] __attribute__((aligned(16)));
    EntityMoveTrackedVars *vars = moby->pvars;
    f32 lo, hi, h, floor;

    if (vars->target != 0) {
        matrix_mul_vec3(home_pos, vars->home, moby->rot_rows[0]);
        FastVecAdd(home_pos, home_pos, vars->target + 0x10);
    } else {
        qcopy(home_pos, vars->home);
    }
    lo = home_pos[2] - 2.0f;
    hi = lo + 5.0f;
    h = g_hero.ground_point[2] + g_tracked_height_offset;
    if (hi < h) h = hi;
    else if (h < lo) h = lo;
    floor = coll_probe_ground_height_below(moby->position, 0, 0.5f) + g_tracked_height_offset;
    if (h < floor) h = floor;
    math_approach_target_with_braking(vars->cam, h - moby->position[2], g_group_entity_accel_step * PAL_ACCEL(PER_SEC_SQ(1)), g_group_entity_accel_step * PAL_ACCEL(PER_SEC_SQ(1)),
                  g_group_entity_speed_limit * PAL_SPEED(PER_SEC(1)));
    moby_turn_toward_target_and_step_pal(moby, goal_pos, turn_rate);
    return vars->f1EC;
}
