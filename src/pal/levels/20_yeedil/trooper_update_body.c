#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"

#include "pvars/yeedil_trooper.h"
#include "structs/moby.h"
extern int g_level_frame_count_l20 __attribute__((sda));
extern int trooper_spawn_parts_pal(char *, int);
extern void SpawnHealthThresholdEffects_pal(char *);
extern void trooper_count_closer_mates(char *);
extern float math_approach_target_with_direction_mode(char *, char *, float, float, float, float, int);

/* Updates the trooper every frame: its body parts, its aim at the player, and its age counter. */
void trooper_update_body_pal(char *moby_in) {
    Moby *moby = moby_in;
    YeedilTrooperVars *vars;
    f32 turn_rate;
    f32 angle_delta;
    u32 unused;
    u16 age;

    vars = moby->pvars;
    trooper_spawn_parts_pal(moby, 0);
    SpawnHealthThresholdEffects_pal(moby);
    if ((g_level_frame_count_l20 & 7) == (((s32)moby >> 8) & 7)) {
        trooper_count_closer_mates(moby);
    }
    turn_rate = PAL_ACCEL(DEG_PER_SEC_SQ(2000));
    angle_delta = fast_subtract_rotations(vars->gun_yaw, moby->rot[2]);
    {
        f32 turn_step_b = turn_rate;
        math_approach_target_with_direction_mode(&vars->gun_turn, &vars->gun_turn_velocity, angle_delta, turn_rate, turn_step_b, 0.69813186f, 0);
    }
    vars->gun_yaw = moby->rot[2];
    age = moby->state_time;
    if ((u32)age <= 0xFFFE) {
        moby->state_time = age + 1;
    }
}
