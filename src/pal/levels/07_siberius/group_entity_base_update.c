#include "include_asm.h"

#include "common.h"
#include "pvars/siberius_group_entity.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int FloatToInt(float);
extern void moby_set_state(char *, int, int);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(char *);
extern int PlayMobySound(int, int, char *);
extern int moby_apply_damage_to_object_pal(char *, void *, int);
extern void entity_set_group_alert_a(char *);
extern void entity_handle_death_or_respawn_pal(char *);
extern void entity_follow_platform(char *);
extern int weapon_select_aim_target(char *, int, void *, int, float, float);
extern float g_group_entity_accel_step __attribute__((sda));
extern float g_group_entity_speed_limit __attribute__((sda));
extern char g_hero_position_block[];
extern SoundVoices g_sound_state;

/* In state 0, set up the object's state block (offsets in ascending order, with +0x98 first and
   +0x30 last, as retail's store schedule requires). Then: within 24 units of D_L07_001B9200 while
   +0x31 is set, call func_002A93B0; restart the sound when its slot no longer belongs to the
   object; run func_L07_003E5AC8 and func_PAL_L07_003E9FD0 on a func_PAL_002B1A50 count of two or more or
   when +0x2E is 2; and follow the platform at +0x260 unless the state byte is 8. */
void group_entity_base_update_pal(Moby *moby)
{
    SiberiusGroupEntityVars *vars = moby->pvars;
    VoicePoolRow *slot;
    float accel, speed_limit;

    if (moby->state == 0) {
        vars->info.look_range = FloatToInt(15.0f);
        vars->info.look_height = FloatToInt(2.4f);
        vars->reaction.state = 7;
        vars->info.morph = 1;
        vars->reaction.ignores_small = 1;
        accel = g_group_entity_accel_step;
        speed_limit = g_group_entity_speed_limit;
        accel *= 0.00040000002f;
        speed_limit *= 0.020000001f;
        vars->reaction.behavior = 3;
        vars->reaction.radius = 0.5f;
        *(s32 *)&vars->reaction.height = 0;
        vars->reaction.bounce = 0.15f;
        vars->reaction.small_hit = 1.0f;
        vars->reaction.big_hit = 1.0f;
        vars->move.radius = 0.45f;
        *(s32 *)&vars->move.clearance = 0;
        vars->move.accel = accel;
        vars->move.braking = accel;
        vars->move.max_speed = speed_limit;
        vars->move.flags |= 0x15;
        *(s32 *)&vars->info.aim_height = 0;
        qcopy(vars->goal_offset, moby->position);
        if (vars->was_hit)
            moby_set_state(moby, 1, 0);
        else {
            moby->collision = 0;
            moby->flags = (moby->flags | 0x41) & 0xEFFF;
            moby_set_state(moby, 8, 4);
        }
    }
    if (moby->in_view && fast_vec_dist(moby->position, g_hero_position_block) < 24.0f) {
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
} Vars;
extern f32 g_group_entity_accel_step __attribute__((sda));
extern f32 g_group_entity_speed_limit __attribute__((sda));
extern f32 g_tracked_height_offset __attribute__((sda));
extern void FastVecAdd(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern float coll_probe_ground_height_below(void *, int, float);
extern void math_approach_target_with_braking(void *, float, float, float, float);
extern int moby_turn_toward_target_and_step_pal(void *, float *, float);

/* Follow the camera height between the moby's home and the hero, never under the floor. */
float entity_move_to_tracked_height_pal(Moby *moby, float *target_pos, float turn_rate)
{
    f32 pos[4] __attribute__((aligned(16)));
    Vars *vars = moby->pvars;
    f32 lo, hi, height, ground_height;

    if (vars->target != 0) {
        matrix_mul_vec3(pos, vars->home, moby->rot_rows[0]);
        FastVecAdd(pos, pos, vars->target + 0x10);
    } else {
        qcopy(pos, vars->home);
    }
    lo = pos[2] - 2.0f;
    hi = lo + 5.0f;
    height = g_hero.ground_point[2] + g_tracked_height_offset;
    if (hi < height) height = hi;
    else if (height < lo) height = lo;
    ground_height = coll_probe_ground_height_below(moby->position, 0, 0.5f) + g_tracked_height_offset;
    if (height < ground_height) height = ground_height;
    math_approach_target_with_braking(vars->cam, height - moby->position[2], g_group_entity_accel_step * 0.00040000002f, g_group_entity_accel_step * 0.00040000002f,
                  g_group_entity_speed_limit * 0.020000001f);
    moby_turn_toward_target_and_step_pal(moby, target_pos, turn_rate);
    return vars->f1EC;
}
