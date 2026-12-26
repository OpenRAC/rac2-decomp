#include "common.h"
#include "pvars/siberius_group_entity.h"
#include "structs/voice.h"
#include "structs/moby.h"

extern int FloatToInt(float);
extern void moby_set_state(char *, int, int);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(char *);
extern int PlayMobySound(int, int, char *);
extern int moby_apply_damage_to_object(char *, void *, int);
extern void entity_set_group_alert_a(char *);
extern void entity_handle_death_or_respawn(char *);
extern void entity_follow_platform(char *);
/* Returns int (src/game/weapons/weapon_select_aim_target.c); the call's result register shapes the allocation after it. */
extern int weapon_select_aim_target(char *, int, void *, int, float, float);

/* Two tuning values: the first scaled by 1/3600, the second by 1/60. */
extern float g_group_entity_accel_step __attribute__((sda));
extern float g_group_entity_speed_limit __attribute__((sda));
extern char g_hero_position_block[];
/* The sound slots, 0x70 bytes each. */
extern SoundVoices g_sound_state;

/* In state 0, set up the object's state block (offsets in ascending order, with +0x98 first and
   +0x30 last, as retail's store schedule requires). Then: within 24 units of D_L07_001B9200 while
   +0x31 is set, call func_002A93B0; restart the sound when its slot no longer belongs to the
   object; run func_L07_003E5AC8 and func_L07_003E5D80 on a func_002B0ED8 count of two or more or
   when +0x2E is 2; and follow the platform at +0x260 unless the state byte is 8. */
/* Sets up the group entity on its first frame, then keeps its sound, alert checks and platform
   following going. */
void group_entity_base_update(Moby *moby)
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
        accel_step *= 0.00027777778f;
        speed_limit *= 0.016666667f;
        vars->reaction.behavior = 3;
        vars->reaction.radius = 0.5f;
        *(s32 *)&vars->reaction.height = 0;
        vars->reaction.bounce = 0.15f;
        vars->reaction.small_hit = 1.0f;
        vars->reaction.big_hit = 1.0f;
        vars->move.radius = 0.45f;
        *(s32 *)&vars->move.clearance = 0;
        vars->move.accel = accel_step;
        vars->move.braking = accel_step;
        vars->move.max_speed = speed_limit;
        vars->move.flags |= 0x15;
        *(s32 *)&vars->info.aim_height = 0;
        qcopy(vars->goal_offset, moby->position);
        if (vars->was_hit)
            moby_set_state(moby, 1, 0);
        else {
            moby->collision = 0;
            moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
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
    if (moby_apply_damage_to_object(moby, &vars->reaction.fade.timer, 0) >= 2 || vars->info.morph == 2) {
        entity_set_group_alert_a(moby);
        entity_handle_death_or_respawn(moby);
    }
    weapon_select_aim_target(moby, vars->aim_target, 0, 0, 0.0f, 0.0f);
    if ((s32)vars->platform && moby->state != 8)
        entity_follow_platform(moby);
}
